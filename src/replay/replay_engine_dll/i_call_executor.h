/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_I_CALL_EXECUTOR_H
#define REPLAYENGINEDLL_I_CALL_EXECUTOR_H

#include "replay/replay_engine_dll/types.h"
#include "i_chunk_source.h"
#include "types.h"
#include <functional>
#include <stdint.h>
#include <vector>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* Replays the calls of one API group (see Capture::APIDumpLoader::APIGroup). */
        class ICallExecutor
        {
        public:
            virtual ~ICallExecutor() = default;

            /* Returns false (and says why) if the call cannot be replayed. The chunk source provides the call's data chunks. */
            virtual bool execute(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                 const IChunkSource&                          in_chunk_source,
                                 std::string*                                 out_error_ptr) = 0;

            /* What a call of the function does with the first object of Direct3D 8 or 9. An application can have one that the workload does not say the creation of (a
             * component of the system has made it): the replay leaves out the queries on it, and fails if a device is created with it.
             */
            virtual D3DApiObjectUse get_api_object_use(const APIInterceptor::APIFunction& in_function) const
            {
                (void) in_function;

                return D3DApiObjectUse::NONE;
            }

            /* What replaying a call of the function comes to: it is made, the replay does without it, or the replay fails on it. It depends on the
             * function alone, and is what execute() does, so that a workload can be checked for what the replay cannot do without replaying it.
             */
            virtual CallSupport get_call_support(const APIInterceptor::APIFunction& in_function) const
            {
                (void) in_function;

                return CallSupport::REPLAYED;
            }

            /* When the call is executed, if its frame is executed more than once. */
            virtual ExecutionClass get_execution_class(const Capture::APIDumpLoader::DumpedAPICall& in_call) const
            {
                (void) in_call;

                return ExecutionClass::FIRST_TIME_ONLY;
            }

            /* Whether the calls of the frame, all of them, can only be made once and in the order they have. An execution class makes some calls of a frame late (what
             * destroys objects), and some frames do not work that way.
             */
            virtual bool needs_recorded_order(const std::vector<Capture::APIDumpLoader::DumpedAPICall>& in_call_vec) const
            {
                (void) in_call_vec;

                return false;
            }

            /* A frame of the workload has been replayed. */
            virtual void on_frame_presented() = 0;

            /* The replay is not running (paused, or at the end), and called now and then: a window needs its messages
             * answered all the time, or the system takes it for hung.
             */
            virtual void on_idle()
            {
                /* Stub */
            }

            /* Reads the back buffer of the device, once, into what is asked for (a null pointer is not asked for): the pixels as the
             * device has them (rows one after the other with no padding; what write_back_buffer() puts back), and the image
             * (see FrameImage, valid until the next call). Returns false if there is no back buffer or its format is not handled.
             */
            virtual bool read_back_buffer(std::vector<uint8_t>* out_pixel_u8_vec_ptr,
                                          FrameImage*           out_image_ptr)
            {
                (void) out_image_ptr;
                (void) out_pixel_u8_vec_ptr;

                return false;
            }

            /* The replay goes back to the start: forget the objects which the replayed calls created. Windows which the
             * viewer sees may stay, to be used again.
             */
            virtual void reset() = 0;

            /* Puts the state of the device back as save_state() found it. */
            virtual void restore_state()
            {
                /* Stub */
            }

            /* Remembers the state of the device, at the start of a frame that is executed more than once. */
            virtual void save_state()
            {
                /* Stub */
            }

            /* Whether the windows of the replayed application are shown. They are, unless this says otherwise (before the replay is
             * played). The application still renders to them.
             */
            virtual void set_windows_visible(const bool& in_are_visible);

            /* The replay is over: release everything. Unless the executor keeps something for reset(), that is the same. */
            virtual void shutdown();

            /* Puts pixels that read_back_buffer() gave into the back buffer. An empty array stands for the content that a new back buffer has (opaque black, where the API
             * leaves it open). Returns false if that cannot be done. */
            virtual bool write_back_buffer(const std::vector<uint8_t>& in_pixel_u8_vec)
            {
                (void) in_pixel_u8_vec;

                return false;
            }
        };
    }
}

#endif /* REPLAYENGINEDLL_I_CALL_EXECUTOR_H */
