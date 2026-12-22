/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "common/data_chunk_store.h"
#include "common/fatal_error.h"
#include "common/macros.h"
#include <string.h>

APIInterceptor::DataChunkStore::ChunkUniquePtr* APIInterceptor::DataChunkStore::find_chunk_ptr(const DataChunkID& in_data_chunk_id)
{
    ChunkUniquePtr* result_ptr = nullptr;

    if (in_data_chunk_id >= m_chunks.first_page_id)
    {
        const size_t offset = in_data_chunk_id - m_chunks.first_page_id;
        const size_t n_page = offset / N_PLACES_PER_PAGE;

        if (n_page                                  <  m_chunks.page_ptr_deque.size() &&
            m_chunks.page_ptr_deque.at(n_page)      != nullptr)
        {
            ChunkUniquePtr& chunk_ptr = m_chunks.page_ptr_deque.at(n_page)->chunk_ptr_array.at(offset % N_PLACES_PER_PAGE);

            if (chunk_ptr != nullptr)
            {
                result_ptr = &chunk_ptr;
            }
        }
    }

    return result_ptr;
}

bool APIInterceptor::DataChunkStore::get(const DataChunkID& in_data_chunk_id,
                                         const void**       out_data_ptr_ptr,
                                         uint32_t*          out_n_bytes_ptr)
{
    bool result = false;

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        const auto slot_ptr = find_chunk_ptr(in_data_chunk_id);

        if (slot_ptr != nullptr)
        {
            *out_data_ptr_ptr = (*slot_ptr)->data    ();
            *out_n_bytes_ptr  = static_cast<uint32_t>((*slot_ptr)->size() );

            result = true;
        }
    }

    return result;
}

uint32_t APIInterceptor::DataChunkStore::get_n_chunks()
{
    std::lock_guard<std::mutex> lock(m_chunks.mutex);

    return m_chunks.next_id;
}

uint64_t APIInterceptor::DataChunkStore::get_chunk_overhead_n_bytes()
{
    /* A vector (3 pointers) and the pointer to it, the heap's header for each of the two blocks, and the place in a page. */
    constexpr uint64_t CHUNK_OVERHEAD_N_BYTES = 96;

    return CHUNK_OVERHEAD_N_BYTES;
}

uint64_t APIInterceptor::DataChunkStore::get_n_held_bytes() const
{
    return m_n_held_bytes.load();
}

uint32_t APIInterceptor::DataChunkStore::get_n_held_chunks()
{
    uint32_t result = 0;

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        for (const auto& page_ptr : m_chunks.page_ptr_deque)
        {
            if (page_ptr != nullptr)
            {
                result += page_ptr->n_held;
            }
        }
    }

    return result;
}

uint64_t APIInterceptor::DataChunkStore::get_n_places()
{
    uint64_t result = 0;

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        for (const auto& page_ptr : m_chunks.page_ptr_deque)
        {
            if (page_ptr != nullptr)
            {
                result += N_PLACES_PER_PAGE;
            }
        }
    }

    return result;
}

uint32_t APIInterceptor::DataChunkStore::get_n_places_per_page()
{
    return N_PLACES_PER_PAGE;
}

APIInterceptor::DataChunkStore* APIInterceptor::DataChunkStore::get_ptr()
{
    /* Never destroyed: hooks can still run during shutdown. */
    static DataChunkStore* instance_ptr = new DataChunkStore();

    return instance_ptr;
}

void APIInterceptor::DataChunkStore::make_room(const uint64_t& in_n_data_bytes)
{
    const uint64_t capacity = m_capacity_n_bytes.load();
    const uint64_t n_bytes  = in_n_data_bytes + get_chunk_overhead_n_bytes();

    /* The usual case: it fits, and no lock is taken. */
    if (capacity                           == 0 ||
        m_n_held_bytes.load() + n_bytes    <= capacity)
    {
        goto end;
    }

    {
        std::lock_guard<std::mutex> drain_lock(m_drain_mutex);

        /* Another thread may have drained while this one waited for its turn, and the threads whose chunks fit do not wait: they can fill the store again
         * before the chunk of this one has its room. A store that is over its capacity makes them all wait, so this comes to an end.
         */
        while (m_drain_func                    &&
               m_n_held_bytes.load() + n_bytes >  capacity)
        {
            const uint64_t n_registered_bytes_before = m_n_registered_bytes.load();

            m_drain_func();

            /* What the drain left is what is held and was not registered since it started. The held bytes are read first: a chunk that comes in between
             * then counts as new, never as left.
             */
            const uint64_t n_held_bytes = m_n_held_bytes.load      ();
            const uint64_t n_new_bytes  = m_n_registered_bytes.load() - n_registered_bytes_before;
            const uint64_t n_left_bytes = (n_held_bytes > n_new_bytes) ? n_held_bytes - n_new_bytes
                                                                       : 0;

            AI_ASSERT_ALWAYS(n_left_bytes           == 0       ||
                             n_left_bytes + n_bytes <= capacity,
                             "The store of data chunks is full, and what drains it has not freed enough: whatever holds the chunks does not take them. "
                             "Raise the capacity or make the consumer take the chunks before it is full.");

            /* A chunk that is larger than the whole store never fits: it is taken once the store was emptied for it. */
            if (n_bytes      >  capacity &&
                n_left_bytes == 0)
            {
                break;
            }
        }
    }

end:
    return;
}

void APIInterceptor::DataChunkStore::on_chunk_gone(const DataChunkID& in_data_chunk_id)
{
    const size_t   n_page       = (in_data_chunk_id - m_chunks.first_page_id) / N_PLACES_PER_PAGE;
    PageUniquePtr& page_ptr     = m_chunks.page_ptr_deque.at(n_page);
    const uint32_t page_end_id  = m_chunks.first_page_id + static_cast<uint32_t>(n_page + 1) * N_PLACES_PER_PAGE;

    page_ptr->n_held--;

    if (page_ptr->n_held == 0                &&
        page_end_id      <= m_chunks.next_id)
    {
        page_ptr.reset();
    }

    while (m_chunks.page_ptr_deque.empty() == false   &&
           m_chunks.page_ptr_deque.front() == nullptr)
    {
        m_chunks.page_ptr_deque.pop_front();

        m_chunks.first_page_id += N_PLACES_PER_PAGE;
    }
}

APIInterceptor::DataChunkID APIInterceptor::DataChunkStore::register_chunk(const void*     in_data_ptr,
                                                                           const uint32_t& in_n_bytes)
{
    const bool     is_small      = (in_n_bytes <= ChunkPool::get_small_chunk_max_n_bytes() );
    const uint64_t n_store_bytes = static_cast<uint64_t>(in_n_bytes) + get_chunk_overhead_n_bytes();
    ChunkUniquePtr new_chunk_ptr;
    DataChunkID    result        = 0;

    /* Before the chunk is copied, so that what is freed is freed before the copy needs the memory. */
    make_room(in_n_bytes);

    /* A large chunk is made outside the lock: the copy of it can take a while. */
    if (is_small == false)
    {
        new_chunk_ptr.reset(new std::vector<uint8_t>() );

        new_chunk_ptr->assign(static_cast<const uint8_t*>(in_data_ptr),
                              static_cast<const uint8_t*>(in_data_ptr) + in_n_bytes);
    }

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        /* A small one is a vector that was kept, filled here: a few bytes are less than a second trip for the lock. */
        if (is_small)
        {
            new_chunk_ptr = m_chunks.pool.acquire();

            if (in_n_bytes != 0)
            {
                new_chunk_ptr->assign(static_cast<const uint8_t*>(in_data_ptr),
                                      static_cast<const uint8_t*>(in_data_ptr) + in_n_bytes);
            }
        }

        result = m_chunks.next_id;

        const uint32_t offset = result - m_chunks.first_page_id;
        const size_t   n_page = offset / N_PLACES_PER_PAGE;

        if (n_page == m_chunks.page_ptr_deque.size() )
        {
            m_chunks.page_ptr_deque.emplace_back(new Page() );
        }

        Page& page = *m_chunks.page_ptr_deque.at(n_page);

        page.chunk_ptr_array.at(offset % N_PLACES_PER_PAGE) = std::move(new_chunk_ptr);

        page.n_held++;
        m_chunks.next_id++;

        /* In this order, for make_room(): what is held was registered. */
        m_n_registered_bytes += n_store_bytes;
        m_n_held_bytes       += n_store_bytes;
    }

    return result;
}

void APIInterceptor::DataChunkStore::release(const DataChunkID& in_data_chunk_id)
{
    std::lock_guard<std::mutex> lock(m_chunks.mutex);

    const auto slot_ptr = find_chunk_ptr(in_data_chunk_id);

    if (slot_ptr != nullptr)
    {
        m_n_held_bytes -= (*slot_ptr)->size() + get_chunk_overhead_n_bytes();

        m_chunks.pool.recycle(slot_ptr);

        on_chunk_gone(in_data_chunk_id);
    }
}

void APIInterceptor::DataChunkStore::release_all()
{
    std::lock_guard<std::mutex> lock(m_chunks.mutex);

    /* From the last number to the first, so that a page which goes does not move the ones that are still to be looked at. */
    for (uint32_t n_id = m_chunks.next_id;
                  n_id > m_chunks.first_page_id;
                --n_id)
    {
        const auto slot_ptr = find_chunk_ptr(n_id - 1);

        if (slot_ptr != nullptr)
        {
            m_n_held_bytes -= (*slot_ptr)->size() + get_chunk_overhead_n_bytes();

            m_chunks.pool.recycle(slot_ptr);

            on_chunk_gone(n_id - 1);
        }
    }
}

void APIInterceptor::DataChunkStore::set_drain(const uint64_t&  in_capacity_n_bytes,
                                               const DrainFunc& in_drain_func)
{
    std::lock_guard<std::mutex> drain_lock(m_drain_mutex);

    m_drain_func = in_drain_func;

    m_capacity_n_bytes.store(in_capacity_n_bytes);
}

bool APIInterceptor::DataChunkStore::take(const DataChunkID&    in_data_chunk_id,
                                          std::vector<uint8_t>* out_data_chunk_ptr)
{
    bool result = false;

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        const auto slot_ptr = find_chunk_ptr(in_data_chunk_id);

        if (slot_ptr != nullptr)
        {
            m_n_held_bytes -= (*slot_ptr)->size() + get_chunk_overhead_n_bytes();

            /* The buffer which the caller had goes to the store, which keeps it if it is small: nothing is allocated here. */
            out_data_chunk_ptr->swap(**slot_ptr);

            m_chunks.pool.recycle(slot_ptr);

            on_chunk_gone(in_data_chunk_id);

            result = true;
        }
    }

    return result;
}

uint32_t APIInterceptor::DataChunkStore::take_chunks(const std::vector<DataChunkID>&           in_data_chunk_id_vec,
                                                     const std::vector<std::vector<uint8_t>*>& in_destination_ptr_vec,
                                                     std::vector<uint8_t>*                     out_is_taken_u8_vec_ptr)
{
    const size_t n_data_chunks = (in_data_chunk_id_vec.size() < in_destination_ptr_vec.size() ) ? in_data_chunk_id_vec.size()
                                                                                                : in_destination_ptr_vec.size();
    uint32_t     result        = 0;

    out_is_taken_u8_vec_ptr->assign(in_data_chunk_id_vec.size(),
                                    0);

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        for (size_t n_data_chunk = 0;
                    n_data_chunk < n_data_chunks;
                  ++n_data_chunk)
        {
            const auto slot_ptr = find_chunk_ptr(in_data_chunk_id_vec.at(n_data_chunk) );

            if (slot_ptr                                    != nullptr &&
                in_destination_ptr_vec.at(n_data_chunk)     != nullptr)
            {
                m_n_held_bytes -= (*slot_ptr)->size() + get_chunk_overhead_n_bytes();

                in_destination_ptr_vec.at(n_data_chunk)->swap(**slot_ptr);

                m_chunks.pool.recycle(slot_ptr);

                on_chunk_gone(in_data_chunk_id_vec.at(n_data_chunk) );

                out_is_taken_u8_vec_ptr->at(n_data_chunk) = 1;

                result++;
            }
        }
    }

    return result;
}

void APIInterceptor::DataChunkStore::take_range(const DataChunkID&                  in_first_data_chunk_id,
                                                const uint32_t&                     in_n_data_chunks,
                                                std::vector<std::vector<uint8_t> >* out_data_chunk_vec_ptr)
{
    out_data_chunk_vec_ptr->clear();
    out_data_chunk_vec_ptr->resize(in_n_data_chunks);

    {
        std::lock_guard<std::mutex> lock(m_chunks.mutex);

        for (uint32_t n_data_chunk = 0;
                      n_data_chunk < in_n_data_chunks;
                    ++n_data_chunk)
        {
            const auto slot_ptr = find_chunk_ptr(in_first_data_chunk_id + n_data_chunk);

            if (slot_ptr != nullptr)
            {
                m_n_held_bytes -= (*slot_ptr)->size() + get_chunk_overhead_n_bytes();

                out_data_chunk_vec_ptr->at(n_data_chunk) = std::move(**slot_ptr);

                m_chunks.pool.recycle(slot_ptr);

                on_chunk_gone(in_first_data_chunk_id + n_data_chunk);
            }
        }
    }
}
