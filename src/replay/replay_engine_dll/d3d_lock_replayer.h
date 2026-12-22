/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D_LOCK_REPLAYER_H
#define REPLAYENGINEDLL_D3D_LOCK_REPLAYER_H

#include "d3d_replay_context.h"
#include "types.h"
#include <Windows.h>
#include <map>
#include <string>
#include <tuple>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* Replays the locks of surfaces, volumes and buffers. The app writes into the memory a lock gives out, and the dump
         * holds what it wrote with the call that unlocks: at that call, the data goes to the memory that the replay's own
         * lock gave out (the pitches of the two can differ), and the resource is unlocked.
         */
        class D3DLockReplayer
        {
        public:
            D3DLockReplayer(D3DReplayContext* in_context_ptr);

            /* nullptr if the function neither locks nor unlocks. */
            const D3DLockSpec* get_lock_spec_ptr(const APIInterceptor::APIFunction& in_function) const;

            /* True if the function locks, or unlocks, something. */
            bool is_lock_function  (const APIInterceptor::APIFunction&           in_function)   const;
            bool is_unlock_function(const APIInterceptor::APIFunction&           in_function)   const;
            bool lock              (const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                    std::string*                                 out_error_ptr);
            void reset             ();
            bool unlock            (const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                    std::string*                                 out_error_ptr);

        private:
            /* What the replay's own lock gave out, and how the dumped one laid the data out. */
            struct LockRecord
            {
                uint32_t depth;
                int32_t  dumped_row_pitch;
                int32_t  dumped_slice_pitch;
                DWORD    flags;
                uint8_t* live_data_ptr;
                int32_t  live_row_pitch;
                int32_t  live_slice_pitch;
                uint32_t n_buffer_bytes;
                uint32_t n_row_bytes;
                uint32_t n_rows;
            };

            /* The object, the cube map face and the level. */
            typedef std::tuple<void*, uint32_t, uint32_t> LockKey;

            bool lock_box   (const Capture::APIDumpLoader::DumpedAPICall& in_call,
                             void*                                        in_object_ptr,
                             const LockKey&                               in_key,
                             std::string*                                 out_error_ptr);
            bool lock_buffer(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                             void*                                        in_object_ptr,
                             const LockKey&                               in_key,
                             std::string*                                 out_error_ptr);
            bool lock_rect  (const Capture::APIDumpLoader::DumpedAPICall& in_call,
                             void*                                        in_object_ptr,
                             const LockKey&                               in_key,
                             std::string*                                 out_error_ptr);


            /* The int32 at an index of an argument which is a chunk holding int32 values (the lock structures); 0 if it is not. */
            static int32_t  get_dumped_int32(const D3DReplayContext& in_context,
                                             const size_t&           in_n_argument,
                                             const size_t&           in_index);
            static uint32_t get_u32_argument(const D3DReplayContext& in_context,
                                             const int&              in_n_argument);

            D3DReplayContext*             m_context_ptr;
            std::map<LockKey, LockRecord> m_lock_record_map;
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D_LOCK_REPLAYER_H */
