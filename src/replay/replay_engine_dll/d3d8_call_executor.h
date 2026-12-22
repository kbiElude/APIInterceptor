/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D8_CALL_EXECUTOR_H
#define REPLAYENGINEDLL_D3D8_CALL_EXECUTOR_H

#include "d3d_call_executor.h"

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* Replays the D3D8 calls (see D3DCallExecutor). */
        class D3D8CallExecutor : public D3DCallExecutor
        {
        public:
            D3D8CallExecutor(ObjectRemapper* in_remapper_ptr);

            void reset        () override;
            void restore_state() override;
            void save_state   () override;

        private:
            bool           copy_image_to_surface     (void*                              in_device_ptr,
                                                      void*                              in_image_ptr,
                                                      void*                              in_surface_ptr)       override;
            bool           copy_surface_to_image     (void*                              in_device_ptr,
                                                      void*                              in_surface_ptr,
                                                      void*                              in_image_ptr)         override;
            void*          create_image_ptr          (void*                              in_device_ptr,
                                                      const D3DResourceSize&             in_size)              override;
            void*          get_back_buffer_ptr       (void*                              in_device_ptr)        override;
            ExecutionClass get_method_execution_class(const APIInterceptor::APIFunction& in_function)    const override;


            static bool copy_surface(void* in_device_ptr,
                                     void* in_source_ptr,
                                     void* in_target_ptr);

            /* The methods whose arguments hold data that the dumper does not store (the data of a private data call, what a
             * query writes through a pointer to memory of an unknown size): they are not replayed.
             */
            static bool is_ignored_method(const char* in_method_name_ptr);


            DWORD m_state_block_token;
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D8_CALL_EXECUTOR_H */
