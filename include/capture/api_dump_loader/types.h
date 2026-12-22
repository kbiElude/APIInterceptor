/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The enums and small types of the loader of workloads.
 */
#ifndef APIDUMPLOADER_TYPES_H
#define APIDUMPLOADER_TYPES_H

namespace Capture
{
    namespace APIDumpLoader
    {
        /* The results of an analysis are stored with the numbers of the groups: a new one goes last. */
        enum class APIGroup
        {
            D3D7,
            D3D8,
            GDI32,
            GL,
            USER32,
            WGL,
            D3D9,

            UNKNOWN
        };

        /* What the next frame of the file came to. */
        enum class FrameFetch
        {
            CLEAN_END,
            DAMAGED_END, /* a frame which cannot be told to be one: nothing more can be read */
            SEGMENT
        };

        /* What the calls before a segment left open at its first call. A function that follows the calls of a segment from one to the next starts from it,
         * because a segment need not start at the beginning of a frame, nor outside a display list.
         */
        struct SegmentStartState
        {
            bool is_display_list_open = false; /* between glNewList and glEndList */
        };
    }
}

#endif /* APIDUMPLOADER_TYPES_H */
