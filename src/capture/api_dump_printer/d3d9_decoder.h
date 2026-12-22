/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Prints the arguments of D3D9 calls (see d3d_decoder.h).
 */
#ifndef APIDUMPPRINTER_D3D9_DECODER_H
#define APIDUMPPRINTER_D3D9_DECODER_H

#include "d3d9_decoder_traits.h"
#include "d3d_decoder.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        class D3D9Decoder : public D3DDecoder<D3D9DecoderTraits>
        {
        private:
            bool format_version_struct(const ValueKind&            in_kind,
                                       const std::vector<uint8_t>& in_chunk_u8_vec,
                                       std::string*                out_text_ptr) const override;

            /* The end element is left out. Returns false if the chunk has an unexpected size. */
            static bool format_vertex_elements(const std::vector<uint8_t>& in_chunk_u8_vec,
                                               std::string*                out_text_ptr);
        };
    }
}

#endif /* APIDUMPPRINTER_D3D9_DECODER_H */
