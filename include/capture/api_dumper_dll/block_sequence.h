/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * A sequence that grows by blocks of many elements, so that millions of elements are a few hundred allocations. The std::deque of MSVC makes one allocation
 * for each element bigger than 8 bytes, which for the calls of a segment is millions of allocations to make while recording and millions to free afterwards.
 * The elements stay where they are as the sequence grows, and are freed with their block.
 *
 * Not thread safe: whoever owns the sequence guards it.
 */
#if !defined(APIDUMPERDLL_BLOCK_SEQUENCE_H)
#define APIDUMPERDLL_BLOCK_SEQUENCE_H

#include <assert.h>
#include <memory>
#include <stdint.h>
#include <utility>
#include <vector>

namespace Capture
{
    namespace APIDumperDLL
    {
        /* Element must be default constructible and copyable. */
        template <typename Element>
        class BlockSequence
        {
        private:
            /* Declared first: Block needs them. A block is a few hundred kilobytes (one element at least), which the heap serves without asking the system for memory. */
            static constexpr uint64_t BLOCK_N_BYTES        = 256 * 1024;
            static constexpr uint32_t N_ELEMENTS_PER_BLOCK = (BLOCK_N_BYTES / sizeof(Element) > 0) ? static_cast<uint32_t>(BLOCK_N_BYTES / sizeof(Element) )
                                                                                                   : 1;

            struct Block
            {
                Element element_arr[N_ELEMENTS_PER_BLOCK];
            };

            typedef std::unique_ptr<Block> BlockUniquePtr;

        public:
            BlockSequence()                                  = default;
            BlockSequence(const BlockSequence&)              = delete;
            BlockSequence(BlockSequence&& in_source);
            ~BlockSequence()                                 = default;
            BlockSequence& operator=(const BlockSequence&)   = delete;
            BlockSequence& operator=(BlockSequence&&)        = delete;

            /* The first element that the function says yes to, or nullptr. */
            template <typename PredicateFunc>
            const Element* find_first_ptr(const PredicateFunc& in_predicate_func) const;

            /* The last element that the function says yes to, or nullptr. */
            template <typename PredicateFunc>
            Element* find_last_ptr(const PredicateFunc& in_predicate_func);

            const Element& get           (const uint64_t& in_index) const;
            Element&       get           (const uint64_t& in_index);
            uint64_t       get_n_blocks  ()                         const;
            uint64_t       get_n_elements()                         const;
            bool           is_empty      ()                         const;
            void           push_back     (const Element&  in_element);
            void           swap          (BlockSequence&  in_other);

            static constexpr uint32_t get_n_elements_per_block();

        private:
            std::vector<BlockUniquePtr> m_block_ptr_vec;
            uint64_t                    m_n_elements = 0;
        };

        template <typename Element>
        BlockSequence<Element>::BlockSequence(BlockSequence&& in_source)
            :m_block_ptr_vec(std::move(in_source.m_block_ptr_vec) ),
             m_n_elements   (in_source.m_n_elements)
        {
            in_source.m_block_ptr_vec.clear();

            in_source.m_n_elements = 0;
        }

        template <typename Element>
        template <typename PredicateFunc>
        const Element* BlockSequence<Element>::find_first_ptr(const PredicateFunc& in_predicate_func) const
        {
            const Element* result_ptr = nullptr;

            for (uint64_t n_element = 0;
                          n_element < m_n_elements;
                        ++n_element)
            {
                const Element* const element_ptr = &get(n_element);

                if (in_predicate_func(*element_ptr) )
                {
                    result_ptr = element_ptr;

                    goto end;
                }
            }

end:
            return result_ptr;
        }

        template <typename Element>
        template <typename PredicateFunc>
        Element* BlockSequence<Element>::find_last_ptr(const PredicateFunc& in_predicate_func)
        {
            Element* result_ptr = nullptr;

            for (uint64_t n_element = m_n_elements;
                          n_element > 0;
                        --n_element)
            {
                Element* const element_ptr = &get(n_element - 1);

                if (in_predicate_func(*element_ptr) )
                {
                    result_ptr = element_ptr;

                    goto end;
                }
            }

end:
            return result_ptr;
        }

        template <typename Element>
        const Element& BlockSequence<Element>::get(const uint64_t& in_index) const
        {
            assert(in_index < m_n_elements);

            const size_t n_block = static_cast<size_t>(in_index / N_ELEMENTS_PER_BLOCK);

            return m_block_ptr_vec[n_block]->element_arr[in_index % N_ELEMENTS_PER_BLOCK];
        }

        template <typename Element>
        Element& BlockSequence<Element>::get(const uint64_t& in_index)
        {
            assert(in_index < m_n_elements);

            const size_t n_block = static_cast<size_t>(in_index / N_ELEMENTS_PER_BLOCK);

            return m_block_ptr_vec[n_block]->element_arr[in_index % N_ELEMENTS_PER_BLOCK];
        }

        template <typename Element>
        uint64_t BlockSequence<Element>::get_n_blocks() const
        {
            return m_block_ptr_vec.size();
        }

        template <typename Element>
        uint64_t BlockSequence<Element>::get_n_elements() const
        {
            return m_n_elements;
        }

        template <typename Element>
        constexpr uint32_t BlockSequence<Element>::get_n_elements_per_block()
        {
            return N_ELEMENTS_PER_BLOCK;
        }

        template <typename Element>
        bool BlockSequence<Element>::is_empty() const
        {
            return (m_n_elements == 0);
        }

        template <typename Element>
        void BlockSequence<Element>::push_back(const Element& in_element)
        {
            const size_t n_block = static_cast<size_t>(m_n_elements / N_ELEMENTS_PER_BLOCK);

            if (n_block == m_block_ptr_vec.size() )
            {
                /* Not value initialized: the elements are set one by one, as they are pushed. */
                BlockUniquePtr block_ptr(new Block);

                m_block_ptr_vec.push_back(std::move(block_ptr) );
            }

            m_block_ptr_vec[n_block]->element_arr[m_n_elements % N_ELEMENTS_PER_BLOCK] = in_element;

            m_n_elements++;
        }

        template <typename Element>
        void BlockSequence<Element>::swap(BlockSequence& in_other)
        {
            m_block_ptr_vec.swap(in_other.m_block_ptr_vec);

            std::swap(m_n_elements,
                      in_other.m_n_elements);
        }
    }
}

#endif /* APIDUMPERDLL_BLOCK_SEQUENCE_H */
