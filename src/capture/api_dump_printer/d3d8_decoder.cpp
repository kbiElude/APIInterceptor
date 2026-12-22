/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_decoder.h"

#include <sstream>

bool Capture::APIDumpPrinter::D3D8Decoder::format_version_struct(const ValueKind&            in_kind,
                                                                 const std::vector<uint8_t>& in_chunk_u8_vec,
                                                                 std::string*                out_text_ptr) const
{
    const ChunkReader  reader(in_chunk_u8_vec);
    std::ostringstream stream;
    bool               result = false;

    switch (in_kind)
    {
        case ValueKind::ADAPTER_IDENTIFIER:
        {
            Interception::Hooks::D3D8::D3DADAPTER_IDENTIFIER8 value;

            if (reader.read_struct(&value) )
            {
                stream << format_adapter_identifier(value,
                                                    ""); /* in_text_after_description */

                result = true;
            }

            break;
        }

        case ValueKind::CAPS:
        {
            Interception::Hooks::D3D8::D3DCAPS8 value;

            if (reader.read_struct(&value) )
            {
                stream << format_common_caps(value)
                       << " MaxPixelShaderValue=" << value.MaxPixelShaderValue << "}";

                result = true;
            }

            break;
        }

        case ValueKind::PRESENT_PARAMETERS:
        {
            std::string text;

            result = format_present_parameters(in_chunk_u8_vec,
                                               false, /* in_has_multi_sample_quality */
                                               "FullScreen_PresentationInterval",
                                              &text);

            stream << text;

            break;
        }

        case ValueKind::SURFACE_DESC:
        {
            Interception::Hooks::D3D8::D3DSURFACE_DESC value;

            if (reader.read_struct(&value) )
            {
                stream << "{" << format_resource_properties(value.Format,
                                                            value.Type,
                                                            value.Usage,
                                                            value.Pool)
                       << " Size=" << value.Size
                       << " MultiSampleType=" << format_enum(ValueKind::MULTI_SAMPLE_TYPE,
                                                             value.MultiSampleType)
                       << " Width=" << value.Width
                       << " Height=" << value.Height << "}";

                result = true;
            }

            break;
        }

        case ValueKind::VOLUME_DESC:
        {
            Interception::Hooks::D3D8::D3DVOLUME_DESC value;

            if (reader.read_struct(&value) )
            {
                stream << "{" << format_resource_properties(value.Format,
                                                            value.Type,
                                                            value.Usage,
                                                            value.Pool)
                       << " Size=" << value.Size
                       << " Width=" << value.Width
                       << " Height=" << value.Height
                       << " Depth=" << value.Depth << "}";

                result = true;
            }

            break;
        }

        default:
        {
            break;
        }
    }

    if (result)
    {
        *out_text_ptr = stream.str();
    }

    return result;
}
