/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Captures the rectangles of a Present call of Direct3D 8 or 9.
 */
#ifndef HOOKS_COMMON_D3D_PRESENT_CAPTURE_H
#define HOOKS_COMMON_D3D_PRESENT_CAPTURE_H

#include "common/api_function_argument.h"
#include <Windows.h>

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            class D3DPresentCapture
            {
            public:
                /* Captures the rectangles of a Present call: the source and destination ones, and the dirty ones of the region
                 * (only the rectangles of RGNDATA are of interest). Writes 3 arguments.
                 */
                static void create_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                             const RECT*                          in_source_rect_ptr,
                                             const RECT*                          in_dest_rect_ptr,
                                             const RGNDATA*                       in_dirty_region_ptr);
            };
        }
    }
}

#endif /* HOOKS_COMMON_D3D_PRESENT_CAPTURE_H */
