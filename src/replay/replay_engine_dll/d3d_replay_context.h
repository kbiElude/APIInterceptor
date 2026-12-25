/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D_REPLAY_CONTEXT_H
#define REPLAYENGINEDLL_D3D_REPLAY_CONTEXT_H

#include "call_context.h"
#include "common/api_function_argument.h"
#include "i_d3d_replay_api.h"
#include "live_object_list.h"
#include <string>
#include <Windows.h>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* What the replay of one Direct3D call needs to know: the call, the objects replayed so far, and where the data that
         * the dumper stored apart from the arguments is (ID3DReplayApi tells).
         */
        class D3DReplayContext : public CallContext
        {
        public:
            D3DReplayContext(ObjectRemapper*      in_remapper_ptr,
                             const ID3DReplayApi* in_api_ptr);

            /* The application has got one more reference to a live object, or given one back. What is left goes in release_all_objects(). */
            void add_reference    (void* in_live_object_ptr);
            void release_reference(void* in_live_object_ptr);

            /* Starts the call: the expectations of the previous one are gone. */
            void begin_call(const Capture::APIDumpLoader::DumpedAPICall* in_call_ptr,
                            const IChunkSource*                          in_chunk_source_ptr,
                            const size_t&                                in_n_head_arguments);

            /* An argument asks for an object, which the application got: if the call fails, so does the replay. */
            void expect_creation();

            /* The object has been destroyed (its last reference is gone). */
            void forget_object(const uint64_t& in_dumped_value);

            const ID3DReplayApi& get_api     () const;
            std::string          get_api_name() const;

            /* The device that the replay has created; nullptr if there is none. */
            void* get_device_ptr() const;

            const uint8_t* get_extra_data_ptr  (const size_t&                              in_n_argument,
                                                size_t*                                    out_n_bytes_ptr) const;
            bool           get_live_handle     (const ObjectKind&                          in_kind,
                                                const APIInterceptor::APIFunctionArgument& in_argument,
                                                uint64_t*                                  out_live_value_ptr) const;
            bool           get_live_object     (const APIInterceptor::APIFunctionArgument& in_argument,
                                                void**                                     out_live_object_ptr,
                                                std::string*                               out_error_ptr) const;
            bool           is_creation_expected() const;

            /* A handle (a shader, a state block) which the method takes: the live one, or the value itself if the replay
             * has not got it (a vertex shader argument can hold an FVF code, too).
             */
            uint32_t map_handle_argument(const size_t&   in_n_argument,
                                         const uint32_t& in_dumped_value) const;

            /* The call has created the object (or handed out a new reference to it). */
            void register_handle(const size_t&   in_n_argument,
                                 const uint32_t& in_live_value);

            void register_object(const uint64_t& in_dumped_value,
                                 void*           in_live_object_ptr);

            /* Gives back the references that are left, those to the latest objects first. */
            void release_all_objects();

            /* The object that the output argument stands for, after the call has created it, is the device. */
            void set_device_from_argument(const size_t& in_n_argument);

            /* The window of the replay that stands for the one of the dump, which the program draws into: it is shown if need be (see
             * Win32CallExecutor::on_window_drawn_into() ). nullptr if there is none.
             */
            HWND take_drawing_window(const HWND& in_dumped_window) const;

        private:
            const D3DHandleBinding* get_handle_binding_ptr(const size_t& in_n_argument,
                                                           const bool&   in_is_output) const;


            const ID3DReplayApi* m_api_ptr;
            void*                m_device_ptr;
            bool                 m_is_creation_expected;
            LiveObjectList       m_live_objects;
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D_REPLAY_CONTEXT_H */
