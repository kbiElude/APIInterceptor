/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "chunk_reader.h"

Capture::APIDumpPrinter::ChunkReader::ChunkReader(const std::vector<uint8_t>& in_chunk_u8_vec)
    :m_chunk_u8_vec(in_chunk_u8_vec)
{
    /* Stub */
}

uint32_t Capture::APIDumpPrinter::ChunkReader::read_u32(const size_t& in_offset) const
{
    uint32_t value = 0;

    ::memcpy(&value,
              m_chunk_u8_vec.data() + in_offset,
              sizeof(value) );

    return value;
}
