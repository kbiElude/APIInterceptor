/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The enums and the data types of the dumper.
 */
#ifndef APIDUMPERDLL_TYPES_H
#define APIDUMPERDLL_TYPES_H

#include <stdint.h>

namespace Capture
{
    namespace APIDumperDLL
    {
        /* The formats a back buffer is read in. A reader maps the formats of its API to these, and fails for any other. */
        enum class PixelSourceFormat
        {
            A1R5G5B5,
            A8R8G8B8,
            R5G6B5,
            X1R5G5B5,
            X8R8G8B8
        };

        /* What handing a segment over to the writer cost the program, and what is in the segment. */
        struct SegmentCutTiming
        {
            bool     is_last                         = false;
            bool     is_mid_frame                    = false;
            uint64_t n_api_calls                     = 0;
            uint64_t n_bytes                         = 0; /* held by the segment                                     */
            uint64_t n_microseconds_quiescing        = 0; /* until the other threads left their calls                */
            uint64_t n_microseconds_waiting_for_room = 0; /* for the writer to be so far on that the segment fits   */
            uint32_t n_segments_in_flight            = 0; /* waiting for the writer or being written, this one included */
            uint64_t segment_index                   = 0;
        };

        /* What writing a segment took the writer. serializing + compressing + flushing is total, give or take; freeing comes after it. */
        struct SegmentWriteTiming
        {
            uint64_t n_api_calls                = 0;
            uint32_t n_attempts                 = 0; /* above 1: it had to be written again with fewer threads       */
            uint32_t n_compressor_threads       = 0; /* added to the thread of the writer                            */
            uint64_t n_file_bytes               = 0; /* the segment takes in the file                                */
            uint64_t n_microseconds_compressing = 0; /* in the compressor, which also writes what it makes to the file */
            uint64_t n_microseconds_flushing    = 0;
            uint64_t n_microseconds_freeing     = 0; /* releasing the calls and the data of the segment once it is written */
            uint64_t n_microseconds_serializing = 0; /* putting the calls into bytes                                 */
            uint64_t n_microseconds_total       = 0;
            uint64_t segment_index              = 0;
        };
    }
}

#endif /* APIDUMPERDLL_TYPES_H */
