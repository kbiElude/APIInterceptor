/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_I_FRAME_HOST_H
#define REPLAYENGINEDLL_I_FRAME_HOST_H

#include "capture/api_dump_loader/api_dump_loader.h"
#include "capture/api_dump_loader/api_info.h"
#include "i_call_executor.h"
#include "i_chunk_source.h"
#include <stdint.h>
#include <string>
#include <vector>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* What the engine gives a frame executor to work with. */
        class IFrameHost
        {
        public:
            virtual ~IFrameHost() = default;

            /* Whether an interceptor needs to see each of the calls between glBegin and glEnd that only give a vertex or an attribute of one (see
             * ICallInterceptor::needs_vertex_calls()). If not, the frame executor may make them itself, and says how many it made with on_calls_executed().
             */
            virtual bool are_vertex_calls_needed() const = 0;

            /* Hands the call to the interceptors and to the executor of its API. Returns false once the replay has failed. */
            virtual bool execute_call(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                      const IChunkSource&                          in_chunk_source) = 0;

            /* Stops the replay with the error. */
            virtual void fail(const std::string& in_message) = 0;

            /* The executor of the API, or one which does nothing, if the API has none. */
            virtual ICallExecutor* get_call_executor_ptr(const Capture::APIDumpLoader::APIGroup& in_group) const = 0;

            /* Every executor once. */
            virtual const std::vector<ICallExecutor*>& get_call_executor_ptr_vec() const = 0;

            /* The chunks of the calls which read_next_call() gives. */
            virtual const IChunkSource& get_chunk_source() const = 0;

            /* Of the frames which have been presented. */
            virtual uint32_t get_n_frames_presented() const = 0;

            /* The segment of the workload which the last call was read from. */
            virtual const Capture::APIDumpLoader::Workload& get_segment() const = 0;

            /* Counts calls that the frame executor made without execute_call(). */
            virtual void on_calls_executed(const uint32_t& in_n_calls) = 0;

            /* False once there is no call left. The call and its chunks stay valid until the next call of this function. */
            virtual bool read_next_call(const Capture::APIDumpLoader::DumpedAPICall** out_call_ptr_ptr) = 0;
        };
    }
}

#endif /* REPLAYENGINEDLL_I_FRAME_HOST_H */
