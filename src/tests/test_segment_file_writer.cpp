/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for SegmentFileWriter: every segment is a frame of its own that holds all of it, and one that cannot be written leaves nothing behind.
 */
#include <gtest/gtest.h>
#include <Windows.h>
#include "capture/api_dumper_dll/segment_file_writer.h"
#include <stdint.h>
#include <stdio.h>
#include <vector>

namespace
{
    constexpr int COMPRESSION_LEVEL = 3;
    constexpr int MAX_N_WORKERS     = 4;

    typedef Capture::APIDumperDLL::SegmentFileWriter::WriteContentsFunc WriteContentsFunc;

    /* Takes the address space of the process, all but a few holes, for as long as it lives. */
    class AddressSpaceFiller
    {
    public:
        AddressSpaceFiller(const size_t& in_n_holes,
                           const size_t& in_n_megabytes_per_hole)
        {
            constexpr size_t N_BYTES_PER_MEGABYTE = 1024 * 1024;

            void* region_ptr = nullptr;

            m_region_ptr_vec.reserve(4096);

            do
            {
                region_ptr = ::VirtualAlloc(nullptr,
                                            N_BYTES_PER_MEGABYTE,
                                            MEM_RESERVE,
                                            PAGE_NOACCESS);

                if (region_ptr != nullptr)
                {
                    m_region_ptr_vec.push_back(region_ptr);
                }
            }
            while (region_ptr != nullptr);

            /* A hole is made of regions that follow one another in memory. */
            size_t n_holes_made = 0;
            size_t n_region     = 0;

            while (n_holes_made                       <  in_n_holes &&
                   n_region + in_n_megabytes_per_hole <= m_region_ptr_vec.size() )
            {
                const auto   first_region_ptr = static_cast<uint8_t*>(m_region_ptr_vec.at(n_region) );
                const size_t n_last_region    = n_region + in_n_megabytes_per_hole - 1;
                const auto   last_region_ptr  = static_cast<uint8_t*>(m_region_ptr_vec.at(n_last_region) );

                if (last_region_ptr == first_region_ptr + (in_n_megabytes_per_hole - 1) * N_BYTES_PER_MEGABYTE)
                {
                    for (size_t n_hole_region = n_region;
                                n_hole_region <= n_last_region;
                              ++n_hole_region)
                    {
                        release(n_hole_region);
                    }

                    /* The region after a hole stays taken, so that two holes are never one. */
                    n_holes_made++;
                    n_region = n_last_region + 2;
                }
                else
                {
                    n_region++;
                }
            }

            m_n_holes = n_holes_made;
        }

        ~AddressSpaceFiller()
        {
            for (size_t n_region = 0;
                        n_region < m_region_ptr_vec.size();
                      ++n_region)
            {
                release(n_region);
            }
        }

        size_t get_n_holes() const
        {
            return m_n_holes;
        }

    private:
        void release(const size_t& in_n_region)
        {
            void*& region_ptr = m_region_ptr_vec.at(in_n_region);

            if (region_ptr != nullptr)
            {
                ::VirtualFree(region_ptr,
                              0, /* dwSize */
                              MEM_RELEASE);

                region_ptr = nullptr;
            }
        }

        size_t             m_n_holes = 0;
        std::vector<void*> m_region_ptr_vec;
    };

    /* Bytes that do not compress, so that they reach the file while the segment is still being written. */
    std::vector<uint8_t> make_noise(const size_t&   in_n_bytes,
                                    const uint32_t& in_seed)
    {
        std::vector<uint8_t> result_u8vec(in_n_bytes);
        uint32_t             state = in_seed;

        for (auto& current_byte : result_u8vec)
        {
            state        = state * 1664525 + 1013904223;
            current_byte = static_cast<uint8_t>(state >> 24);
        }

        return result_u8vec;
    }

    std::vector<uint8_t> read_file(FILE* in_file_handle)
    {
        std::vector<uint8_t> result_u8vec;

        ::fseek(in_file_handle, 0, SEEK_END);

        result_u8vec.resize(static_cast<size_t>(::ftell(in_file_handle) ) );

        ::fseek(in_file_handle, 0, SEEK_SET);
        ::fread(result_u8vec.data(), 1, result_u8vec.size(), in_file_handle);

        return result_u8vec;
    }

    /* What the frames of the file decode to, one entry each. A frame that does not decode ends the list with an empty entry. */
    std::vector<std::vector<uint8_t> > decode_frames(const std::vector<uint8_t>& in_file_u8vec,
                                                     const size_t&               in_max_n_frame_bytes)
    {
        size_t                             n_file_byte = 0;
        std::vector<std::vector<uint8_t> > result_vec;

        while (n_file_byte < in_file_u8vec.size() )
        {
            const uint8_t*       frame_ptr     = in_file_u8vec.data() + n_file_byte;
            const size_t         n_bytes_left  = in_file_u8vec.size() - n_file_byte;
            const size_t         n_frame_bytes = ::ZSTD_findFrameCompressedSize(frame_ptr,
                                                                                n_bytes_left);
            std::vector<uint8_t> frame_u8vec(in_max_n_frame_bytes);
            size_t               n_decoded     = 0;

            if (::ZSTD_isError(n_frame_bytes) )
            {
                result_vec.emplace_back();

                break;
            }

            n_decoded = ::ZSTD_decompress(frame_u8vec.data(),
                                          frame_u8vec.size(),
                                          frame_ptr,
                                          n_frame_bytes);

            frame_u8vec.resize(::ZSTD_isError(n_decoded) ? 0
                                                         : n_decoded);

            result_vec.push_back(std::move(frame_u8vec) );

            n_file_byte += n_frame_bytes;
        }

        return result_vec;
    }
}

TEST(SegmentFileWriter, EverySegmentIsAFrameOfItsOwn)
{
    constexpr size_t N_SEGMENT_BYTES = 3000000;
    constexpr size_t N_SEGMENTS      = 3;

    FILE* const                        file_handle = ::tmpfile();
    std::vector<std::vector<uint8_t> > segment_vec;

    ASSERT_NE(file_handle,
              nullptr);

    {
        const auto writer_ptr = Capture::APIDumperDLL::SegmentFileWriter::create(file_handle,
                                                                                 COMPRESSION_LEVEL,
                                                                                 MAX_N_WORKERS);

        for (uint32_t n_segment = 0;
                      n_segment < N_SEGMENTS;
                    ++n_segment)
        {
            segment_vec.push_back(make_noise(N_SEGMENT_BYTES,
                                             n_segment) );

            const auto&                               segment_u8vec = segment_vec.back();
            Capture::APIDumperDLL::SegmentWriteTiming timing;
            const WriteContentsFunc                   write_func    = [&](Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr)
            {
                return in_writer_ptr->write(segment_u8vec.data(),
                                            segment_u8vec.size() );
            };

            EXPECT_TRUE(writer_ptr->write(write_func,
                                         &timing) );
            EXPECT_EQ  (timing.n_attempts,
                        1u);
            EXPECT_EQ  (timing.n_compressor_threads,
                        static_cast<uint32_t>(MAX_N_WORKERS) );
            EXPECT_GT  (timing.n_file_bytes,
                        N_SEGMENT_BYTES / 2);
        }
    }

    EXPECT_EQ(decode_frames(read_file(file_handle),
                            N_SEGMENT_BYTES),
              segment_vec);

    ::fclose(file_handle);
}

TEST(SegmentFileWriter, ASegmentThatFailsIsWrittenAgainWithFewerThreads)
{
    constexpr size_t N_SEGMENT_BYTES = 9000000;

    FILE* const                               file_handle   = ::tmpfile();
    const auto                                first_u8vec   = make_noise(N_SEGMENT_BYTES, 1); /* in_seed */
    const auto                                second_u8vec  = make_noise(N_SEGMENT_BYTES, 2); /* in_seed */
    uint32_t                                  n_failures    = 0;
    Capture::APIDumperDLL::SegmentWriteTiming first_timing;
    Capture::APIDumperDLL::SegmentWriteTiming second_timing;

    ASSERT_NE(file_handle,
              nullptr);

    {
        const auto writer_ptr = Capture::APIDumperDLL::SegmentFileWriter::create(file_handle,
                                                                                 COMPRESSION_LEVEL,
                                                                                 MAX_N_WORKERS);

        const WriteContentsFunc write_first_func = [&](Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr)
        {
            return in_writer_ptr->write(first_u8vec.data(),
                                        first_u8vec.size() );
        };

        /* Fails once, with most of the segment written. */
        const WriteContentsFunc write_second_func = [&](Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr)
        {
            const bool is_written = in_writer_ptr->write(second_u8vec.data(),
                                                         second_u8vec.size() );

            n_failures++;

            return (is_written &&
                    n_failures > 1);
        };

        EXPECT_TRUE(writer_ptr->write(write_first_func,
                                     &first_timing) );
        EXPECT_TRUE(writer_ptr->write(write_second_func,
                                     &second_timing) );
    }

    EXPECT_EQ(second_timing.n_attempts,
              2u);
    EXPECT_EQ(second_timing.n_compressor_threads,
              static_cast<uint32_t>(MAX_N_WORKERS / 2) );

    const auto file_u8vec = read_file(file_handle);
    const auto frame_vec  = decode_frames(file_u8vec,
                                          N_SEGMENT_BYTES);

    EXPECT_EQ(file_u8vec.size(),
              first_timing.n_file_bytes + second_timing.n_file_bytes);
    ASSERT_EQ(frame_vec.size(),
              2u);
    EXPECT_EQ(frame_vec.at(0),
              first_u8vec);
    EXPECT_EQ(frame_vec.at(1),
              second_u8vec);

    ::fclose(file_handle);
}

TEST(SegmentFileWriter, ASegmentThatCannotBeWrittenLeavesTheOnesBeforeIt)
{
    constexpr size_t N_SEGMENT_BYTES = 3000000;

    FILE* const                               file_handle   = ::tmpfile();
    const auto                                segment_u8vec = make_noise(N_SEGMENT_BYTES, 1); /* in_seed */
    bool                                      is_failing    = false;
    Capture::APIDumperDLL::SegmentWriteTiming first_timing;
    Capture::APIDumperDLL::SegmentWriteTiming second_timing;

    ASSERT_NE(file_handle,
              nullptr);

    {
        const auto writer_ptr = Capture::APIDumperDLL::SegmentFileWriter::create(file_handle,
                                                                                 COMPRESSION_LEVEL,
                                                                                 MAX_N_WORKERS);

        const WriteContentsFunc write_func = [&](Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr)
        {
            const bool is_written = in_writer_ptr->write(segment_u8vec.data(),
                                                         segment_u8vec.size() );

            return (is_written &&
                    is_failing == false);
        };

        EXPECT_TRUE(writer_ptr->write(write_func,
                                     &first_timing) );

        is_failing = true;

        EXPECT_FALSE(writer_ptr->write(write_func,
                                      &second_timing) );
    }

    /* With four threads, two, one and none. */
    EXPECT_EQ(second_timing.n_attempts,
              4u);
    EXPECT_EQ(second_timing.n_compressor_threads,
              0u);

    const auto frame_vec = decode_frames(read_file(file_handle),
                                         N_SEGMENT_BYTES);

    ASSERT_EQ(frame_vec.size(),
              1u);
    EXPECT_EQ(frame_vec.at(0),
              segment_u8vec);

    ::fclose(file_handle);
}

TEST(SegmentFileWriter, ASegmentIsWrittenWholeWhenTheAddressSpaceRunsShort)
{
    if (sizeof(void*) != sizeof(uint32_t) )
    {
        GTEST_SKIP() << "Only a 32-bit process runs out of address space.";
    }

    /* The compressor needs one block of about 4 MB on its own, and one of more than 30 MB with any thread added. */
    constexpr size_t N_HOLES              = 8;
    constexpr size_t N_MEGABYTES_PER_HOLE = 8;
    constexpr size_t N_SEGMENT_BYTES      = 3000000;

    FILE* const                               file_handle   = ::tmpfile();
    const auto                                segment_u8vec = make_noise(N_SEGMENT_BYTES, 1); /* in_seed */
    bool                                      is_written    = false;
    size_t                                    n_holes       = 0;
    Capture::APIDumperDLL::SegmentWriteTiming timing;

    ASSERT_NE(file_handle,
              nullptr);

    {
        const auto writer_ptr = Capture::APIDumperDLL::SegmentFileWriter::create(file_handle,
                                                                                 COMPRESSION_LEVEL,
                                                                                 MAX_N_WORKERS);

        /* In small pieces, as the dumper does: the first one is where the compressor asks for its memory. */
        const WriteContentsFunc write_func = [&](Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr)
        {
            constexpr size_t N_HEADER_BYTES = 12;

            const bool is_header_written = in_writer_ptr->write(segment_u8vec.data(),
                                                                N_HEADER_BYTES);
            const bool is_rest_written   = in_writer_ptr->write(segment_u8vec.data() + N_HEADER_BYTES,
                                                                segment_u8vec.size() - N_HEADER_BYTES);

            /* A failure is never followed by a write that works. */
            EXPECT_TRUE(is_header_written ||
                        is_rest_written == false);

            return (is_header_written &&
                    is_rest_written);
        };

        const AddressSpaceFiller filler(N_HOLES,
                                        N_MEGABYTES_PER_HOLE);

        n_holes    = filler.get_n_holes();
        is_written = writer_ptr->write(write_func,
                                      &timing);
    }

    ASSERT_EQ  (n_holes,
                N_HOLES);
    EXPECT_TRUE(is_written);
    EXPECT_EQ  (timing.n_attempts,
                4u);
    EXPECT_EQ  (timing.n_compressor_threads,
                0u);

    const auto frame_vec = decode_frames(read_file(file_handle),
                                         N_SEGMENT_BYTES);

    ASSERT_EQ(frame_vec.size(),
              1u);
    EXPECT_EQ(frame_vec.at(0),
              segment_u8vec);

    ::fclose(file_handle);
}
