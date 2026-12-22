/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Reads the values which a data chunk of a workload holds.
 */
#ifndef APIDUMPPRINTER_CHUNK_READER_H
#define APIDUMPPRINTER_CHUNK_READER_H

#include <cstdint>
#include <string.h>
#include <vector>

namespace Capture
{
    namespace APIDumpPrinter
    {
        class ChunkReader
        {
        public:
            /* The chunk has to outlive the reader. */
            explicit ChunkReader(const std::vector<uint8_t>& in_chunk_u8_vec);

            /* Returns false, and leaves the structure as it is, if the chunk is not of its size. */
            template<typename S>
            bool read_struct(S* out_value_ptr) const;

            /* The caller makes sure that the chunk has the bytes. */
            uint32_t read_u32(const size_t& in_offset) const;

        private:
            const std::vector<uint8_t>& m_chunk_u8_vec;
        };
    }
}

template<typename S>
bool Capture::APIDumpPrinter::ChunkReader::read_struct(S* out_value_ptr) const
{
    const bool is_size_ok = (m_chunk_u8_vec.size() == sizeof(S) );

    if (is_size_ok)
    {
        ::memcpy(out_value_ptr,
                 m_chunk_u8_vec.data(),
                 sizeof(S) );
    }

    return is_size_ok;
}

#endif /* APIDUMPPRINTER_CHUNK_READER_H */
