/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the tools which read a workload need to know about the API functions: which API a function belongs to, whether it ends a frame, and whether
 * it destroys an object.
 */
#ifndef APIDUMPLOADER_API_INFO_H
#define APIDUMPLOADER_API_INFO_H

#include "capture/api_dump_loader/types.h"
#include "common/types.h"
#include <vector>

namespace Capture
{
    namespace APIDumpLoader
    {
        struct DumpedAPICall;

        APIGroup    get_api_group     (const APIInterceptor::APIFunction& in_function);
        const char* get_api_group_name(const APIGroup&                    in_group);

        /* Every group but Unknown, in the order of the enum. */
        const std::vector<APIGroup>& get_api_groups();

        /* True for calls which end a frame (a present, a flip, a blit to the screen: see common/frame_boundary.h). */
        bool is_frame_boundary(const DumpedAPICall& in_call);

        /* For a call of a Release() method: true if it says that no reference is left, i.e. the object is gone. */
        bool is_last_release(const DumpedAPICall& in_call);

        bool parse_api_group_name(const char* in_name_ptr,
                                  APIGroup*   out_group_ptr);
    }
}

#endif /* APIDUMPLOADER_API_INFO_H */
