/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "live_object_list.h"
#include <algorithm>
#include <utility>

Replay::ReplayEngineDLL::LiveObjectList::LiveObjectList()
    :m_n_added(0)
{
    /* Stub */
}

void Replay::ReplayEngineDLL::LiveObjectList::add(void* in_object_ptr)
{
    auto entry_iterator = m_entry_map.find(in_object_ptr);

    if (entry_iterator == m_entry_map.end() )
    {
        const Entry new_entry = {m_n_added, 0}; /* n_references */

        entry_iterator = m_entry_map.emplace(in_object_ptr,
                                             new_entry).first;

        ++m_n_added;
    }

    ++entry_iterator->second.n_references;
}

void Replay::ReplayEngineDLL::LiveObjectList::clear()
{
    m_entry_map.clear();
}

uint32_t Replay::ReplayEngineDLL::LiveObjectList::get_n_references(void* in_object_ptr) const
{
    const auto entry_iterator = m_entry_map.find(in_object_ptr);

    return (entry_iterator != m_entry_map.end() ) ? entry_iterator->second.n_references
                                                  : 0;
}

std::vector<void*> Replay::ReplayEngineDLL::LiveObjectList::get_newest_first_vec() const
{
    std::vector<std::pair<uint64_t, void*> > ordered_vec;
    std::vector<void*>                       result_vec;

    ordered_vec.reserve(m_entry_map.size() );
    result_vec.reserve (m_entry_map.size() );

    for (const auto& entry_pair : m_entry_map)
    {
        ordered_vec.push_back({entry_pair.second.n_added_before,
                               entry_pair.first});
    }

    const auto is_address_greater_func = [](const std::pair<uint64_t, void*>& in_a,
                                            const std::pair<uint64_t, void*>& in_b)
    {
        return (in_a.first > in_b.first);
    };

    std::sort(ordered_vec.begin(),
              ordered_vec.end  (),
              is_address_greater_func);

    for (const auto& ordered_pair : ordered_vec)
    {
        result_vec.push_back(ordered_pair.second);
    }

    return result_vec;
}

void Replay::ReplayEngineDLL::LiveObjectList::release(void* in_object_ptr)
{
    const auto entry_iterator = m_entry_map.find(in_object_ptr);

    if (entry_iterator != m_entry_map.end() )
    {
        --entry_iterator->second.n_references;

        if (entry_iterator->second.n_references == 0)
        {
            m_entry_map.erase(entry_iterator);
        }
    }
}

void Replay::ReplayEngineDLL::LiveObjectList::remove(void* in_object_ptr)
{
    m_entry_map.erase(in_object_ptr);
}
