/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_decoder.h"

#include "d3d9_names.h"
#include "interception/core/D3D9Utils/vertex_elements.h"
#include <sstream>
#include <string.h>

bool Capture::APIDumpPrinter::D3D9Decoder::format_version_struct(const ValueKind&            in_kind,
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
            Interception::Hooks::D3D9::D3DADAPTER_IDENTIFIER9 value;

            if (reader.read_struct(&value) )
            {
                const std::string device_name = format_name_field(value.DeviceName,
                                                                  sizeof(value.DeviceName) );

                stream << format_adapter_identifier(value,
                                                    " DeviceName=" + device_name);

                result = true;
            }

            break;
        }

        case ValueKind::CAPS:
        {
            Interception::Hooks::D3D9::D3DCAPS9 value;

            if (reader.read_struct(&value) )
            {
                stream << format_common_caps(value)
                       << " PixelShader1xMaxValue=" << value.PixelShader1xMaxValue
                       << " DevCaps2=" << ValueFormatter::format_hex(value.DevCaps2)
                       << " MaxNpatchTessellationLevel=" << value.MaxNpatchTessellationLevel
                       << " MasterAdapterOrdinal=" << value.MasterAdapterOrdinal
                       << " AdapterOrdinalInGroup=" << value.AdapterOrdinalInGroup
                       << " NumberOfAdaptersInGroup=" << value.NumberOfAdaptersInGroup
                       << " DeclTypes=" << ValueFormatter::format_hex(value.DeclTypes)
                       << " NumSimultaneousRTs=" << value.NumSimultaneousRTs
                       << " StretchRectFilterCaps=" << ValueFormatter::format_hex(value.StretchRectFilterCaps)
                       << " VS20Caps={Caps=" << ValueFormatter::format_hex(value.VS20Caps.Caps)
                                             << " DynamicFlowControlDepth=" << value.VS20Caps.DynamicFlowControlDepth
                                             << " NumTemps=" << value.VS20Caps.NumTemps
                                             << " StaticFlowControlDepth=" << value.VS20Caps.StaticFlowControlDepth << "}"
                       << " PS20Caps={Caps=" << ValueFormatter::format_hex(value.PS20Caps.Caps)
                                             << " DynamicFlowControlDepth=" << value.PS20Caps.DynamicFlowControlDepth
                                             << " NumTemps=" << value.PS20Caps.NumTemps
                                             << " StaticFlowControlDepth=" << value.PS20Caps.StaticFlowControlDepth
                                             << " NumInstructionSlots=" << value.PS20Caps.NumInstructionSlots << "}"
                       << " VertexTextureFilterCaps=" << ValueFormatter::format_hex(value.VertexTextureFilterCaps)
                       << " MaxVShaderInstructionsExecuted=" << value.MaxVShaderInstructionsExecuted
                       << " MaxPShaderInstructionsExecuted=" << value.MaxPShaderInstructionsExecuted
                       << " MaxVertexShader30InstructionSlots=" << value.MaxVertexShader30InstructionSlots
                       << " MaxPixelShader30InstructionSlots=" << value.MaxPixelShader30InstructionSlots << "}";

                result = true;
            }

            break;
        }

        case ValueKind::INT_ARRAY:
        {
            constexpr size_t MAX_N_DISPLAYED_INTS = 64; /* 16 registers of a shader */

            if (in_chunk_u8_vec.size() % sizeof(int32_t) == 0)
            {
                const size_t n_ints = in_chunk_u8_vec.size() / sizeof(int32_t);

                stream << "[";

                for (size_t n_int = 0;
                            n_int < n_ints && n_int < MAX_N_DISPLAYED_INTS;
                          ++n_int)
                {
                    stream << ((n_int == 0) ? "" : " ") << static_cast<int32_t>(reader.read_u32(n_int * sizeof(int32_t) ) );
                }

                stream << ((n_ints > MAX_N_DISPLAYED_INTS) ? " ..." : "") << "]";

                result = true;
            }

            break;
        }

        case ValueKind::PRESENT_PARAMETERS:
        {
            std::string text;

            result = format_present_parameters(in_chunk_u8_vec,
                                               true, /* in_has_multi_sample_quality */
                                               "PresentationInterval",
                                              &text);

            stream << text;

            break;
        }

        case ValueKind::SHADER_FUNCTION:
        {
            /* The first token is the version: the kind of the shader in the upper half, the major and the minor number below. */
            constexpr uint32_t PIXEL_SHADER_TYPE  = 0xffff;
            constexpr uint32_t VERTEX_SHADER_TYPE = 0xfffe;

            if (in_chunk_u8_vec.size()                    >= sizeof(uint32_t) &&
                in_chunk_u8_vec.size() % sizeof(uint32_t) == 0)
            {
                const uint32_t version_token = reader.read_u32(0);
                const uint32_t shader_type   = version_token >> 16;

                stream << "{" << ((shader_type == PIXEL_SHADER_TYPE)  ? "ps_"
                                : (shader_type == VERTEX_SHADER_TYPE) ? "vs_"
                                                                      : "?_")
                       << ((version_token >> 8) & 0xff) << "_" << (version_token & 0xff)
                       << " " << in_chunk_u8_vec.size() / sizeof(uint32_t) << " tokens}";

                result = true;
            }

            break;
        }

        case ValueKind::SURFACE_DESC:
        {
            Interception::Hooks::D3D9::D3DSURFACE_DESC value;

            if (reader.read_struct(&value) )
            {
                stream << "{" << format_resource_properties(value.Format,
                                                            value.Type,
                                                            value.Usage,
                                                            value.Pool)
                       << " MultiSampleType=" << format_enum(ValueKind::MULTI_SAMPLE_TYPE,
                                                             value.MultiSampleType)
                       << " MultiSampleQuality=" << value.MultiSampleQuality
                       << " Width=" << value.Width
                       << " Height=" << value.Height << "}";

                result = true;
            }

            break;
        }

        case ValueKind::VERTEX_ELEMENT_ARRAY:
        {
            std::string text;

            result = format_vertex_elements(in_chunk_u8_vec,
                                           &text);

            stream << text;

            break;
        }

        case ValueKind::VOLUME_DESC:
        {
            Interception::Hooks::D3D9::D3DVOLUME_DESC value;

            if (reader.read_struct(&value) )
            {
                stream << "{" << format_resource_properties(value.Format,
                                                            value.Type,
                                                            value.Usage,
                                                            value.Pool)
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

bool Capture::APIDumpPrinter::D3D9Decoder::format_vertex_elements(const std::vector<uint8_t>& in_chunk_u8_vec,
                                                                  std::string*                out_text_ptr)
{
    const auto   method_table = D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DDECLMETHOD>();
    const size_t n_elements   = in_chunk_u8_vec.size() / sizeof(Interception::Hooks::D3D9::D3DVERTEXELEMENT9);
    const bool   result       = (in_chunk_u8_vec.size() % sizeof(Interception::Hooks::D3D9::D3DVERTEXELEMENT9) == 0);
    const auto   type_table   = D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DDECLTYPE>();
    const auto   usage_table  = D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DDECLUSAGE>();

    std::ostringstream stream;

    if (result)
    {
        stream << "[";

        for (size_t n_element = 0;
                    n_element < n_elements;
                  ++n_element)
        {
            Interception::Hooks::D3D9::D3DVERTEXELEMENT9 element;

            ::memcpy(&element,
                     in_chunk_u8_vec.data() + n_element * sizeof(element),
                     sizeof(element) );

            if (element.Stream == Interception::Core::D3D9Utils::END_ELEMENT_STREAM)
            {
                break;
            }

            stream << ((n_element == 0) ? "" : " ")
                   << "{Stream=" << element.Stream
                   << " Offset=" << element.Offset
                   << " Type=" << ValueFormatter::format_enum(type_table.table_ptr,
                                                              type_table.n_entries,
                                                              element.Type)
                   << " Method=" << ValueFormatter::format_enum(method_table.table_ptr,
                                                                method_table.n_entries,
                                                                element.Method)
                   << " Usage=" << ValueFormatter::format_enum(usage_table.table_ptr,
                                                               usage_table.n_entries,
                                                               element.Usage)
                   << " UsageIndex=" << static_cast<uint32_t>(element.UsageIndex) << "}";
        }

        stream << "]";

        *out_text_ptr = stream.str();
    }

    return result;
}
