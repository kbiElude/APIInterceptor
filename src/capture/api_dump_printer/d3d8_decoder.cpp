/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_decoder.h"

#include <sstream>
#include <string.h>

bool Capture::APIDumpPrinter::D3D8Decoder::format_version_struct(const ValueKind&            in_kind,
                                                                 const std::vector<uint8_t>& in_chunk_u8_vec,
                                                                 std::string*                out_text_ptr) const
{
    /* The dumped process may be 32- or 64-bit, so the layout of the presentation parameters, which hold a window, differs. */
    constexpr size_t POINTER_N_BYTES_32 = 4;
    constexpr size_t POINTER_N_BYTES_64 = 8;

    constexpr size_t PRESENT_PARAMETERS_HEAD_N_BYTES = 6 * sizeof(uint32_t); /* BackBufferWidth to SwapEffect */
    constexpr size_t PRESENT_PARAMETERS_TAIL_N_BYTES = 6 * sizeof(uint32_t); /* Windowed to FullScreen_PresentationInterval */
    constexpr size_t PRESENT_PARAMETERS_N_BYTES_32   = PRESENT_PARAMETERS_HEAD_N_BYTES + POINTER_N_BYTES_32 + PRESENT_PARAMETERS_TAIL_N_BYTES; /* hDeviceWindow in between */
    constexpr size_t PRESENT_PARAMETERS_N_BYTES_64   = PRESENT_PARAMETERS_HEAD_N_BYTES + POINTER_N_BYTES_64 + PRESENT_PARAMETERS_TAIL_N_BYTES;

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
                const size_t      driver_n_chars      = strnlen(value.Driver,
                                                                sizeof(value.Driver) );
                const size_t      description_n_chars = strnlen(value.Description,
                                                                sizeof(value.Description) );
                const std::string driver_name(value.Driver,
                                              driver_n_chars);
                const std::string description(value.Description,
                                              description_n_chars);

                stream << "{Driver=\"" << driver_name << "\""
                       << " Description=\"" << description << "\""
                       << " DriverVersion=" << HIWORD(value.DriverVersion.HighPart) << "." << LOWORD(value.DriverVersion.HighPart)
                                            << "." << HIWORD(value.DriverVersion.LowPart) << "." << LOWORD(value.DriverVersion.LowPart)
                       << " VendorId=" << ValueFormatter::format_hex(value.VendorId)
                       << " DeviceId=" << ValueFormatter::format_hex(value.DeviceId)
                       << " SubSysId=" << ValueFormatter::format_hex(value.SubSysId)
                       << " Revision=" << value.Revision
                       << " WHQLLevel=" << value.WHQLLevel << "}";

                result = true;
            }

            break;
        }

        case ValueKind::CAPS:
        {
            Interception::Hooks::D3D8::D3DCAPS8 value;

            if (reader.read_struct(&value) )
            {
                stream << "{DeviceType=" << format_enum(ValueKind::DEVICE_TYPE,
                                                       static_cast<uint32_t>(value.DeviceType) )
                       << " AdapterOrdinal=" << value.AdapterOrdinal
                       << " Caps=" << ValueFormatter::format_hex(value.Caps)
                       << " Caps2=" << ValueFormatter::format_hex(value.Caps2)
                       << " Caps3=" << ValueFormatter::format_hex(value.Caps3)
                       << " PresentationIntervals=" << ValueFormatter::format_hex(value.PresentationIntervals)
                       << " CursorCaps=" << ValueFormatter::format_hex(value.CursorCaps)
                       << " DevCaps=" << ValueFormatter::format_hex(value.DevCaps)
                       << " PrimitiveMiscCaps=" << ValueFormatter::format_hex(value.PrimitiveMiscCaps)
                       << " RasterCaps=" << ValueFormatter::format_hex(value.RasterCaps)
                       << " ZCmpCaps=" << ValueFormatter::format_hex(value.ZCmpCaps)
                       << " SrcBlendCaps=" << ValueFormatter::format_hex(value.SrcBlendCaps)
                       << " DestBlendCaps=" << ValueFormatter::format_hex(value.DestBlendCaps)
                       << " AlphaCmpCaps=" << ValueFormatter::format_hex(value.AlphaCmpCaps)
                       << " ShadeCaps=" << ValueFormatter::format_hex(value.ShadeCaps)
                       << " TextureCaps=" << ValueFormatter::format_hex(value.TextureCaps)
                       << " TextureFilterCaps=" << ValueFormatter::format_hex(value.TextureFilterCaps)
                       << " CubeTextureFilterCaps=" << ValueFormatter::format_hex(value.CubeTextureFilterCaps)
                       << " VolumeTextureFilterCaps=" << ValueFormatter::format_hex(value.VolumeTextureFilterCaps)
                       << " TextureAddressCaps=" << ValueFormatter::format_hex(value.TextureAddressCaps)
                       << " VolumeTextureAddressCaps=" << ValueFormatter::format_hex(value.VolumeTextureAddressCaps)
                       << " LineCaps=" << ValueFormatter::format_hex(value.LineCaps)
                       << " MaxTextureWidth=" << value.MaxTextureWidth
                       << " MaxTextureHeight=" << value.MaxTextureHeight
                       << " MaxVolumeExtent=" << value.MaxVolumeExtent
                       << " MaxTextureRepeat=" << value.MaxTextureRepeat
                       << " MaxTextureAspectRatio=" << value.MaxTextureAspectRatio
                       << " MaxAnisotropy=" << value.MaxAnisotropy
                       << " MaxVertexW=" << value.MaxVertexW
                       << " GuardBandLeft=" << value.GuardBandLeft
                       << " GuardBandTop=" << value.GuardBandTop
                       << " GuardBandRight=" << value.GuardBandRight
                       << " GuardBandBottom=" << value.GuardBandBottom
                       << " ExtentsAdjust=" << value.ExtentsAdjust
                       << " StencilCaps=" << ValueFormatter::format_hex(value.StencilCaps)
                       << " FVFCaps=" << ValueFormatter::format_hex(value.FVFCaps)
                       << " TextureOpCaps=" << ValueFormatter::format_hex(value.TextureOpCaps)
                       << " MaxTextureBlendStages=" << value.MaxTextureBlendStages
                       << " MaxSimultaneousTextures=" << value.MaxSimultaneousTextures
                       << " VertexProcessingCaps=" << ValueFormatter::format_hex(value.VertexProcessingCaps)
                       << " MaxActiveLights=" << value.MaxActiveLights
                       << " MaxUserClipPlanes=" << value.MaxUserClipPlanes
                       << " MaxVertexBlendMatrices=" << value.MaxVertexBlendMatrices
                       << " MaxVertexBlendMatrixIndex=" << value.MaxVertexBlendMatrixIndex
                       << " MaxPointSize=" << value.MaxPointSize
                       << " MaxPrimitiveCount=" << value.MaxPrimitiveCount
                       << " MaxVertexIndex=" << value.MaxVertexIndex
                       << " MaxStreams=" << value.MaxStreams
                       << " MaxStreamStride=" << value.MaxStreamStride
                       << " VertexShaderVersion=" << ValueFormatter::format_hex(value.VertexShaderVersion)
                       << " MaxVertexShaderConst=" << value.MaxVertexShaderConst
                       << " PixelShaderVersion=" << ValueFormatter::format_hex(value.PixelShaderVersion)
                       << " MaxPixelShaderValue=" << value.MaxPixelShaderValue
                       << "}";

                result = true;
            }

            break;
        }

        case ValueKind::PRESENT_PARAMETERS:
        {
            /* The layout depends on the pointer size of the dumped process. */
            const size_t pointer_size = (in_chunk_u8_vec.size() == PRESENT_PARAMETERS_N_BYTES_32) ? POINTER_N_BYTES_32
                                                                                                  : POINTER_N_BYTES_64;

            if (in_chunk_u8_vec.size() == PRESENT_PARAMETERS_N_BYTES_32 ||
                in_chunk_u8_vec.size() == PRESENT_PARAMETERS_N_BYTES_64)
            {
                const size_t   tail_offset               = PRESENT_PARAMETERS_HEAD_N_BYTES + pointer_size;
                const uint32_t auto_depth_stencil_format = reader.read_u32(tail_offset + 2 * sizeof(uint32_t));
                const uint32_t back_buffer_format        = reader.read_u32(2 * sizeof(uint32_t));
                const uint32_t multi_sample_type         = reader.read_u32(4 * sizeof(uint32_t));
                const uint32_t swap_effect               = reader.read_u32(5 * sizeof(uint32_t));

                stream << "{BackBufferWidth=" << reader.read_u32(0 * sizeof(uint32_t))
                       << " BackBufferHeight=" << reader.read_u32(1 * sizeof(uint32_t))
                       << " BackBufferFormat=" << format_enum(ValueKind::FORMAT,
                                                              back_buffer_format)
                       << " BackBufferCount=" << reader.read_u32(3 * sizeof(uint32_t))
                       << " MultiSampleType=" << format_enum(ValueKind::MULTI_SAMPLE_TYPE,
                                                             multi_sample_type)
                       << " SwapEffect=" << format_enum(ValueKind::SWAP_EFFECT,
                                                        swap_effect)
                       << " Windowed=" << ValueFormatter::format_boolean(static_cast<int32_t>(reader.read_u32(tail_offset + 0 * sizeof(uint32_t)) ))
                       << " EnableAutoDepthStencil=" << ValueFormatter::format_boolean(static_cast<int32_t>(reader.read_u32(tail_offset + 1 * sizeof(uint32_t)) ))
                       << " AutoDepthStencilFormat=" << format_enum(ValueKind::FORMAT,
                                                                    auto_depth_stencil_format)
                       << " Flags=" << ValueFormatter::format_hex(reader.read_u32(tail_offset + 3 * sizeof(uint32_t)) )
                       << " FullScreen_RefreshRateInHz=" << reader.read_u32(tail_offset + 4 * sizeof(uint32_t))
                       << " FullScreen_PresentationInterval=" << ValueFormatter::format_hex(reader.read_u32(tail_offset + 5 * sizeof(uint32_t)) ) << "}";

                result = true;
            }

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
