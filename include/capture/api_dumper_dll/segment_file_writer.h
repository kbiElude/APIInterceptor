/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Appends segments to a workload file, one zstd frame each, with one compressor for all of them. A segment that cannot be written is taken out of the
 * file and written again with fewer compressor threads, which need less memory: a 32-bit program that is captured can be short of address space.
 */
#if !defined(APIDUMPERDLL_SEGMENT_FILE_WRITER_H)
#define APIDUMPERDLL_SEGMENT_FILE_WRITER_H

#include "types.h"
#include "zstd_file_writer.h"
#include <functional>
#include <memory>
#include <stdint.h>
#include <stdio.h>

namespace Capture
{
    namespace APIDumperDLL
    {
        class SegmentFileWriter;

        typedef std::unique_ptr<SegmentFileWriter> SegmentFileWriterUniquePtr;

        class SegmentFileWriter
        {
        public:
            /* Writes all that a segment holds, and returns false once a write fails. It is run again from the start if the segment is written again. */
            typedef std::function<bool(ZstdFileWriter*)> WriteContentsFunc;

            /* The file is appended to, and stays open. in_max_n_workers is how many threads the compressor may add to the calling one. */
            static SegmentFileWriterUniquePtr create(FILE*      in_file_handle,
                                                     const int& in_compression_level,
                                                     const int& in_max_n_workers);

            /* Appends a segment and flushes the file. Returns false if that cannot be done even without compressor threads: the file then ends where the
             * segment before ended. The compressor is made here, with the first segment, and its threads belong to it until this object is gone: do
             * not call from DllMain().
             *
             * Sets the attempts, the compressor threads, the bytes in the file and the time of flushing; adds the end of the frame to the time of compressing.
             */
            bool write(const WriteContentsFunc& in_write_contents_func,
                       SegmentWriteTiming*      inout_timing_ptr);

        private:
            SegmentFileWriter(FILE*      in_file_handle,
                              const int& in_compression_level,
                              const int& in_max_n_workers);

            /* Takes everything from in_n_file_bytes on out of the file. */
            void cut_file(const int64_t& in_n_file_bytes);

            bool try_to_write(const WriteContentsFunc& in_write_contents_func,
                              SegmentWriteTiming*      inout_timing_ptr);

            int                     m_compression_level;
            FILE*                   m_file_handle;
            int                     m_n_workers;  /* goes down when a segment had to be written again, and stays there */
            ZstdFileWriterUniquePtr m_writer_ptr; /* null: made for the next segment */
        };
    }
}

#endif /* APIDUMPERDLL_SEGMENT_FILE_WRITER_H */
