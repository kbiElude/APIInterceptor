/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_I_CALL_INTERCEPTOR_H
#define REPLAYENGINEDLL_I_CALL_INTERCEPTOR_H

#include "capture/api_dump_loader/api_dump_loader.h"
#include "capture/api_dump_loader/types.h"
#include <vector>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* Sees the calls of the workload around their replay (every call, or those of the APIs get_api_groups() names): the hook for analysis and for tools built on the replayer.
         * Called from the replay thread. The call is valid for the duration of the function only.
         */
        class ICallInterceptor
        {
        public:
            virtual ~ICallInterceptor() = default;

            /* The APIs whose calls the interceptor wants to see; none named: all of them. Asked when it is added. */
            virtual std::vector<Capture::APIDumpLoader::APIGroup> get_api_groups() const
            {
                return std::vector<Capture::APIDumpLoader::APIGroup>();
            }

            /* Whether the interceptor has a use for the calls between glBegin and glEnd that only give a vertex, or a color, a normal or a texture coordinate of one. If no
             * interceptor of OpenGL has, a frame executor may make them in runs, which are then seen by none (see IFrameHost::are_vertex_calls_needed()).
             */
            virtual bool needs_vertex_calls() const
            {
                return true;
            }

            /* Called after the call was replayed, or skipped. */
            virtual void on_call_replayed(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                   const uint32_t&                     in_n_frame,
                                                   const bool&                         in_was_executed) = 0;

            /* Returns false to skip the call. The call is skipped if any interceptor says so. */
            virtual bool should_execute_call(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                      const uint32_t&                     in_n_frame) = 0;
        };
    }
}

#endif /* REPLAYENGINEDLL_I_CALL_INTERCEPTOR_H */
