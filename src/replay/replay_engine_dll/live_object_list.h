/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_LIVE_OBJECT_LIST_H
#define REPLAYENGINEDLL_LIVE_OBJECT_LIST_H

#include <map>
#include <stdint.h>
#include <vector>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* The objects which the replay has made and not released, in the order they were first added, and how many references to each it holds. */
        class LiveObjectList
        {
        public:
            LiveObjectList();

            /* One more reference to the object. An object which is on the list already keeps its place. */
            void add(void* in_object_ptr);

            void clear();

            /* 0 for an object which is not on the list. */
            uint32_t get_n_references(void* in_object_ptr) const;

            /* The newest first: what depends on an object (the device is the first object) is released before it. */
            std::vector<void*> get_newest_first_vec() const;

            /* One reference less; the object leaves the list with the last one. */
            void release(void* in_object_ptr);

            /* The object leaves the list, whatever references there are. */
            void remove(void* in_object_ptr);

        private:
            struct Entry
            {
                uint64_t n_added_before; /* the number of objects added before the object */
                uint32_t n_references;
            };

            std::map<void*, Entry> m_entry_map;
            uint64_t               m_n_added;
        };
    }
}

#endif /* REPLAYENGINEDLL_LIVE_OBJECT_LIST_H */
