/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Prints the arguments of D3D8 calls (see d3d_decoder.h).
 */
#ifndef APIDUMPPRINTER_D3D8_DECODER_H
#define APIDUMPPRINTER_D3D8_DECODER_H

#include "d3d8_decoder_traits.h"
#include "d3d_decoder.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        class D3D8Decoder : public D3DDecoder<D3D8DecoderTraits>
        {
        private:
            bool format_version_struct(const ValueKind&            in_kind,
                                       const std::vector<uint8_t>& in_chunk_u8_vec,
                                       std::string*                out_text_ptr) const override;
        };
    }
}

#endif /* APIDUMPPRINTER_D3D8_DECODER_H */
