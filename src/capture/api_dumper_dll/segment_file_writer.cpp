/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "capture/api_dumper_dll/segment_file_writer.h"

#include "capture/api_dumper_dll/stopwatch.h"
#include <io.h>

Capture::APIDumperDLL::SegmentFileWriter::SegmentFileWriter(FILE*      in_file_handle,
                                                            const int& in_compression_level,
                                                            const int& in_max_n_workers)
    :m_compression_level(in_compression_level),
     m_file_handle      (in_file_handle),
     m_n_workers        (in_max_n_workers)
{
    /* Stub */
}

Capture::APIDumperDLL::SegmentFileWriterUniquePtr Capture::APIDumperDLL::SegmentFileWriter::create(FILE*      in_file_handle,
                                                                                                   const int& in_compression_level,
                                                                                                   const int& in_max_n_workers)
{
    return SegmentFileWriterUniquePtr(new SegmentFileWriter(in_file_handle,
                                                            in_compression_level,
                                                            in_max_n_workers) );
}

void Capture::APIDumperDLL::SegmentFileWriter::cut_file(const int64_t& in_n_file_bytes)
{
    const int file_descriptor = ::_fileno(m_file_handle);

    ::clearerr (m_file_handle);
    ::_fseeki64(m_file_handle,
                in_n_file_bytes,
                SEEK_SET);
    ::_chsize_s(file_descriptor,
                in_n_file_bytes);
}

bool Capture::APIDumperDLL::SegmentFileWriter::try_to_write(const WriteContentsFunc& in_write_contents_func,
                                                            SegmentWriteTiming*      inout_timing_ptr)
{
    bool result = false;

    if (m_writer_ptr == nullptr)
    {
        m_writer_ptr = ZstdFileWriter::create(m_file_handle,
                                              m_compression_level,
                                              m_n_workers);
    }

    if (m_writer_ptr == nullptr)
    {
        goto end;
    }

    if (in_write_contents_func(m_writer_ptr.get() ) == false)
    {
        goto end;
    }

    {
        const Stopwatch stopwatch;

        result = m_writer_ptr->finish();

        inout_timing_ptr->n_microseconds_compressing += stopwatch.get_n_elapsed_microseconds();
    }

    if (result)
    {
        const Stopwatch stopwatch;

        result = (::fflush(m_file_handle) == 0);

        inout_timing_ptr->n_microseconds_flushing = stopwatch.get_n_elapsed_microseconds();
    }

end:
    return result;
}

bool Capture::APIDumperDLL::SegmentFileWriter::write(const WriteContentsFunc& in_write_contents_func,
                                                     SegmentWriteTiming*      inout_timing_ptr)
{
    const int64_t n_file_bytes_before = ::_ftelli64(m_file_handle);
    bool          can_try             = (n_file_bytes_before >= 0);
    bool          result              = false;

    while (can_try)
    {
        inout_timing_ptr->n_attempts++;
        inout_timing_ptr->n_compressor_threads = static_cast<uint32_t>(m_n_workers);

        result = try_to_write(in_write_contents_func,
                              inout_timing_ptr);

        if (result)
        {
            inout_timing_ptr->n_file_bytes = static_cast<uint64_t>(::_ftelli64(m_file_handle) - n_file_bytes_before);

            can_try = false;
        }
        else
        {
            /* The memory of the compressor is released before the next one asks for its own. */
            m_writer_ptr.reset();

            cut_file(n_file_bytes_before);

            can_try     = (m_n_workers > 0);
            m_n_workers = m_n_workers / 2;
        }
    }

    return result;
}
