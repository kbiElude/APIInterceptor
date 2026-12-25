/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D_CALL_EXECUTOR_H
#define REPLAYENGINEDLL_D3D_CALL_EXECUTOR_H

#include "d3d_lock_replayer.h"
#include "d3d_replay_context.h"
#include "i_call_executor.h"
#include "i_d3d_replay_api.h"
#include "object_remapper.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <Windows.h>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* Replays the calls of Direct3D 8 or 9 on the DLL of the system: what is the same in both. The objects are created by the replay, and
         * the dump's pointers to them are mapped to the live ones. Only a replay of the same pointer size as the dumped process can do it.
         *
         * The executor of a version adds its methods, and does with its own ones what is asked of a device: images, and state blocks.
         */
        class D3DCallExecutor : public ICallExecutor
        {
        public:
            /* The description of the version has to outlive the executor. */
            D3DCallExecutor(ObjectRemapper*      in_remapper_ptr,
                            const ID3DReplayApi* in_api_ptr);

            bool            execute            (const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                const IChunkSource&                          in_chunk_source,
                                                std::string*                                 out_error_ptr)         override;
            D3DApiObjectUse get_api_object_use (const APIInterceptor::APIFunction&           in_function)     const override;
            CallSupport     get_call_support   (const APIInterceptor::APIFunction&           in_function)     const override;
            ExecutionClass  get_execution_class(const Capture::APIDumpLoader::DumpedAPICall& in_call)         const override;

            /* A frame that resets the device does (the objects of the device have to be gone before), and so does one that creates an object at the address of another
             * that it has destroyed (what the address stands for changes in the frame).
             */
            bool needs_recorded_order(const std::vector<Capture::APIDumpLoader::DumpedAPICall>& in_call_vec) const override;

            void on_frame_presented()                                                override;
            bool read_back_buffer  (std::vector<uint8_t>*       out_pixel_u8_vec_ptr,
                                    FrameImage*                 out_image_ptr)       override;
            void reset             ()                                                override;
            bool write_back_buffer (const std::vector<uint8_t>& in_pixel_u8_vec)     override;

        protected:
            typedef bool (*InvokeFuncPtr)(D3DReplayContext* in_context_ptr,
                                          std::string*      out_error_ptr);

            /* A method that the replay does (see D3DReplay::Invoker), or AddRef() and Release(), which it does its own way. */
            void                    add_method (const APIInterceptor::APIFunction& in_function,
                                                const char*                        in_interface_name_ptr,
                                                const char*                        in_method_name_ptr,
                                                const InvokeFuncPtr&               in_invoke_func_ptr,
                                                const size_t&                      in_n_head_arguments);
            const D3DReplayContext& get_context()                                                             const;

            /* Releases what the replay itself has made on the device. A version adds its own objects. */
            virtual void release_device_objects();

            /* The methods which are not replayed, by their names in all versions: their arguments hold data that the dumper does not store (the data
             * of a private data call, what a query writes through a pointer to memory of an unknown size, the DC of a surface).
             */
            static bool is_ignored_method(const char* in_method_name_ptr);

        private:
            /* The replay of a method, and how many arguments the method itself has (the dumper adds some). */
            struct MethodInvoker
            {
                D3DApiObjectUse api_object_use;
                InvokeFuncPtr   invoke_func_ptr;
                size_t          n_head_arguments;
            };

            /* The back buffer copied into an image surface that is locked; what write_back_buffer() puts in it goes back. */
            struct BackBufferImage
            {
                void*                                       back_buffer_ptr = nullptr;
                void*                                       image_ptr       = nullptr;
                bool                                        is_locked       = false;
                Interception::Hooks::Common::D3DLOCKED_RECT locked_rect     = {};
                D3DResourceSize                             size;
            };

            /* Copies an image surface to a surface of the device of the same size and format, and the other way. */
            virtual bool copy_image_to_surface(void* in_device_ptr,
                                               void* in_image_ptr,
                                               void* in_surface_ptr) = 0;
            virtual bool copy_surface_to_image(void* in_device_ptr,
                                               void* in_surface_ptr,
                                               void* in_image_ptr)   = 0;

            /* A surface in the memory of the system, which can be locked; nullptr if it cannot be made. */
            virtual void* create_image_ptr(void*                  in_device_ptr,
                                           const D3DResourceSize& in_size) = 0;

            /* The first back buffer, which the caller releases; nullptr if there is none. */
            virtual void* get_back_buffer_ptr(void* in_device_ptr) = 0;

            /* When a method is executed which neither locks anything nor releases an object. */
            virtual ExecutionClass get_method_execution_class(const APIInterceptor::APIFunction& in_function) const = 0;

            bool add_reference           (const Capture::APIDumpLoader::DumpedAPICall& in_call);
            void close_back_buffer_image (BackBufferImage*                             inout_image_ptr);
            bool create_api              (const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                          std::string*                                 out_error_ptr);
            bool open_back_buffer_image  (const bool&                                  in_copies_from_back_buffer,
                                          const DWORD&                                 in_lock_flags,
                                          BackBufferImage*                             out_image_ptr);
            bool release                 (const Capture::APIDumpLoader::DumpedAPICall& in_call);
            void release_scratch_surface ();

            /* True, with a warning for the first one of each object, if the call only queries an API object whose creation is not in the workload: the
             * application has not made it, a component of the system has (e.g. the video renderer of DirectShow).
             */
            bool skip_foreign_query      (const Capture::APIDumpLoader::DumpedAPICall& in_call);

            void unlock_back_buffer_image(BackBufferImage*                             inout_image_ptr);


            std::unordered_set<APIInterceptor::APIFunction>                m_add_reference_function_set;
            APIInterceptor::APIFunction                                    m_api_object_release_function;
            const ID3DReplayApi*                                           m_api_ptr;
            std::vector<uint8_t>                                           m_capture_u8_vec;
            D3DReplayContext                                               m_context;
            std::unordered_set<APIInterceptor::APIFunction>                m_create_function_set;
            std::unordered_set<uint64_t>                                   m_foreign_api_object_set; /* the API objects (as the dump has them) that were warned about */
            std::unordered_map<APIInterceptor::APIFunction, MethodInvoker> m_invoker_map;
            D3DLockReplayer                                                m_lock_replayer;
            HMODULE                                                        m_module;
            std::unordered_set<APIInterceptor::APIFunction>                m_release_function_set;
            void*                                                          m_scratch_device_ptr;
            D3DResourceSize                                                m_scratch_size;        /* of the back buffer which the scratch surface is for */
            void*                                                          m_scratch_surface_ptr; /* an image surface the size of the back buffer, kept for the next read */
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D_CALL_EXECUTOR_H */
