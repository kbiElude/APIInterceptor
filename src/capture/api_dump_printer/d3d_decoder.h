/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Prints the arguments of the calls of Direct3D 8 or 9 in a human-readable form: enums and flags by name, structures field by field, objects
 * by a name which identifies them across the dump (e.g. Texture#3). What is specific to a version comes from its traits type (see
 * d3d8_decoder_traits.h), and from its decoder, which formats the structures that are not the same in the two versions.
 */
#ifndef APIDUMPPRINTER_D3D_DECODER_H
#define APIDUMPPRINTER_D3D_DECODER_H

#include "argument_formatter.h"
#include "capture/api_dump_loader/api_dump_loader.h"
#include "capture/api_dump_loader/object_namer.h"
#include "chunk_reader.h"
#include "common/api_function_argument.h"
#include "common/macros.h"
#include "d3d_names.h"
#include "i_api_decoder.h"
#include "interception/hooks/common/d3d_types.h"
#include "types.h"
#include "value_formatter.h"
#include <sstream>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

namespace Capture
{
    namespace APIDumpPrinter
    {
        template<typename Traits>
        class D3DDecoder : public IAPIDecoder
        {
        public:
            typedef typename Traits::ValueKind ValueKind;

            /* See IAPIDecoder. */
            void forget_released_objects (const Capture::APIDumpLoader::DumpedAPICall& in_call)                       override;
            bool print_argument          (FILE*                                        in_file_handle,
                                          const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                          const uint32_t&                              in_n_argument,
                                          const bool&                                  in_is_out,
                                          const APIInterceptor::APIFunctionArgument&   in_argument,
                                          const Capture::APIDumpLoader::Workload&      in_workload)             const override;
            bool print_returned_value    (FILE*                                        in_file_handle,
                                          const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                          const APIInterceptor::APIFunctionArgument&   in_returned_value)       const override;
            void register_created_objects(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                          const Capture::APIDumpLoader::Workload&      in_workload)                   override;

        protected:
            /* AdapterIdentifier is the structure of the version; in_text_after_description is what follows the description in it, e.g. the name of the device. */
            template<typename AdapterIdentifier>
            static std::string format_adapter_identifier (const AdapterIdentifier&                    in_value,
                                                          const std::string&                          in_text_after_description);

            /* The part of the capabilities which is the same in the two versions, without the closing brace. */
            static std::string format_common_caps        (const Interception::Hooks::Common::D3DCAPS& in_value);
            static std::string format_enum               (const ValueKind&                            in_kind,
                                                          const uint32_t&                             in_value);
            static std::string format_flags              (const ValueKind&                            in_kind,
                                                          const uint32_t&                             in_value);

            /* A name in a field of a structure, in quotes. It ends at the NUL, or at the end of the field. */
            static std::string format_name_field         (const char*                                 in_name_ptr,
                                                          const size_t&                               in_field_n_bytes);

            /* Returns false if the chunk has an unexpected size. */
            static bool        format_present_parameters (const std::vector<uint8_t>&                 in_chunk_u8_vec,
                                                          const bool&                                 in_has_multi_sample_quality,
                                                          const char*                                 in_interval_field_name_ptr,
                                                          std::string*                                out_text_ptr);
            static std::string format_resource_properties(const uint32_t&                             in_format,
                                                          const uint32_t&                             in_type,
                                                          const uint32_t&                             in_usage,
                                                          const uint32_t&                             in_pool);

        private:
            /* Formats the structures that are not the same in the two versions. Returns false if the structure is none of them, or if the
             * chunk has an unexpected size.
             */
            virtual bool format_version_struct(const ValueKind&            in_kind,
                                               const std::vector<uint8_t>& in_chunk_u8_vec,
                                               std::string*                out_text_ptr) const = 0;

            /* Returns false if the structure is not decoded (e.g. the chunk has an unexpected size). */
            bool        format_struct  (const ValueKind&            in_kind,
                                        const std::vector<uint8_t>& in_chunk_u8_vec,
                                        std::string*                out_text_ptr)     const;

            /* Returns "<type>#<n>" if the object has been seen being created, "<type>@0x<address>" otherwise. */
            std::string get_object_name(const void*                 in_object_ptr,
                                        const char*                 in_type_name_ptr) const;

            static std::string format_color_value(const Interception::Hooks::Common::D3DCOLORVALUE& in_value);
            static std::string format_fvf        (const uint32_t&                                   in_value);
            static std::string format_hresult    (const int32_t&                                    in_value);

            Capture::APIDumpLoader::ObjectNamer m_object_namer;
        };
    }
}

template<typename Traits>
void Capture::APIDumpPrinter::D3DDecoder<Traits>::forget_released_objects(const Capture::APIDumpLoader::DumpedAPICall& in_call)
{
    const auto* method_info_ptr = Traits::get_method_info_ptr(in_call.func);

    if (method_info_ptr != nullptr)
    {
        const int name_difference = ::strcmp(method_info_ptr->method_name_ptr,
                                             "Release");

        if (name_difference == 0)
        {
            m_object_namer.forget_after_release(in_call);
        }
    }
}

template<typename Traits>
template<typename AdapterIdentifier>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_adapter_identifier(const AdapterIdentifier& in_value,
                                                                                   const std::string&       in_text_after_description)
{
    const std::string  description = format_name_field(in_value.Description,
                                                       sizeof(in_value.Description) );
    const std::string  driver_name = format_name_field(in_value.Driver,
                                                       sizeof(in_value.Driver) );
    std::ostringstream stream;

    stream << "{Driver=" << driver_name
           << " Description=" << description
           << in_text_after_description
           << " DriverVersion=" << HIWORD(in_value.DriverVersion.HighPart) << "." << LOWORD(in_value.DriverVersion.HighPart)
                                << "." << HIWORD(in_value.DriverVersion.LowPart) << "." << LOWORD(in_value.DriverVersion.LowPart)
           << " VendorId=" << ValueFormatter::format_hex(in_value.VendorId)
           << " DeviceId=" << ValueFormatter::format_hex(in_value.DeviceId)
           << " SubSysId=" << ValueFormatter::format_hex(in_value.SubSysId)
           << " Revision=" << in_value.Revision
           << " WHQLLevel=" << in_value.WHQLLevel << "}";

    return stream.str();
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_color_value(const Interception::Hooks::Common::D3DCOLORVALUE& in_value)
{
    std::ostringstream stream;

    stream << "(" << in_value.r << " " << in_value.g << " " << in_value.b << " " << in_value.a << ")";

    return stream.str();
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_common_caps(const Interception::Hooks::Common::D3DCAPS& in_value)
{
    std::ostringstream stream;

    stream << "{DeviceType=" << format_enum(ValueKind::DEVICE_TYPE,
                                           static_cast<uint32_t>(in_value.DeviceType) )
           << " AdapterOrdinal=" << in_value.AdapterOrdinal
           << " Caps=" << ValueFormatter::format_hex(in_value.Caps)
           << " Caps2=" << ValueFormatter::format_hex(in_value.Caps2)
           << " Caps3=" << ValueFormatter::format_hex(in_value.Caps3)
           << " PresentationIntervals=" << ValueFormatter::format_hex(in_value.PresentationIntervals)
           << " CursorCaps=" << ValueFormatter::format_hex(in_value.CursorCaps)
           << " DevCaps=" << ValueFormatter::format_hex(in_value.DevCaps)
           << " PrimitiveMiscCaps=" << ValueFormatter::format_hex(in_value.PrimitiveMiscCaps)
           << " RasterCaps=" << ValueFormatter::format_hex(in_value.RasterCaps)
           << " ZCmpCaps=" << ValueFormatter::format_hex(in_value.ZCmpCaps)
           << " SrcBlendCaps=" << ValueFormatter::format_hex(in_value.SrcBlendCaps)
           << " DestBlendCaps=" << ValueFormatter::format_hex(in_value.DestBlendCaps)
           << " AlphaCmpCaps=" << ValueFormatter::format_hex(in_value.AlphaCmpCaps)
           << " ShadeCaps=" << ValueFormatter::format_hex(in_value.ShadeCaps)
           << " TextureCaps=" << ValueFormatter::format_hex(in_value.TextureCaps)
           << " TextureFilterCaps=" << ValueFormatter::format_hex(in_value.TextureFilterCaps)
           << " CubeTextureFilterCaps=" << ValueFormatter::format_hex(in_value.CubeTextureFilterCaps)
           << " VolumeTextureFilterCaps=" << ValueFormatter::format_hex(in_value.VolumeTextureFilterCaps)
           << " TextureAddressCaps=" << ValueFormatter::format_hex(in_value.TextureAddressCaps)
           << " VolumeTextureAddressCaps=" << ValueFormatter::format_hex(in_value.VolumeTextureAddressCaps)
           << " LineCaps=" << ValueFormatter::format_hex(in_value.LineCaps)
           << " MaxTextureWidth=" << in_value.MaxTextureWidth
           << " MaxTextureHeight=" << in_value.MaxTextureHeight
           << " MaxVolumeExtent=" << in_value.MaxVolumeExtent
           << " MaxTextureRepeat=" << in_value.MaxTextureRepeat
           << " MaxTextureAspectRatio=" << in_value.MaxTextureAspectRatio
           << " MaxAnisotropy=" << in_value.MaxAnisotropy
           << " MaxVertexW=" << in_value.MaxVertexW
           << " GuardBandLeft=" << in_value.GuardBandLeft
           << " GuardBandTop=" << in_value.GuardBandTop
           << " GuardBandRight=" << in_value.GuardBandRight
           << " GuardBandBottom=" << in_value.GuardBandBottom
           << " ExtentsAdjust=" << in_value.ExtentsAdjust
           << " StencilCaps=" << ValueFormatter::format_hex(in_value.StencilCaps)
           << " FVFCaps=" << ValueFormatter::format_hex(in_value.FVFCaps)
           << " TextureOpCaps=" << ValueFormatter::format_hex(in_value.TextureOpCaps)
           << " MaxTextureBlendStages=" << in_value.MaxTextureBlendStages
           << " MaxSimultaneousTextures=" << in_value.MaxSimultaneousTextures
           << " VertexProcessingCaps=" << ValueFormatter::format_hex(in_value.VertexProcessingCaps)
           << " MaxActiveLights=" << in_value.MaxActiveLights
           << " MaxUserClipPlanes=" << in_value.MaxUserClipPlanes
           << " MaxVertexBlendMatrices=" << in_value.MaxVertexBlendMatrices
           << " MaxVertexBlendMatrixIndex=" << in_value.MaxVertexBlendMatrixIndex
           << " MaxPointSize=" << in_value.MaxPointSize
           << " MaxPrimitiveCount=" << in_value.MaxPrimitiveCount
           << " MaxVertexIndex=" << in_value.MaxVertexIndex
           << " MaxStreams=" << in_value.MaxStreams
           << " MaxStreamStride=" << in_value.MaxStreamStride
           << " VertexShaderVersion=" << ValueFormatter::format_hex(in_value.VertexShaderVersion)
           << " MaxVertexShaderConst=" << in_value.MaxVertexShaderConst
           << " PixelShaderVersion=" << ValueFormatter::format_hex(in_value.PixelShaderVersion);

    return stream.str();
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_enum(const ValueKind& in_kind,
                                                                     const uint32_t&  in_value)
{
    const ValueNameEntry* table_ptr = nullptr;
    uint32_t              n_entries = 0;

    Traits::get_value_name_table(in_kind,
                                &table_ptr,
                                &n_entries);

    return ValueFormatter::format_enum(table_ptr,
                                       n_entries,
                                       in_value);
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_flags(const ValueKind& in_kind,
                                                                      const uint32_t&  in_value)
{
    const FlagNameEntry* table_ptr = nullptr;
    uint32_t             n_entries = 0;

    D3DNames::get_flag_name_table(in_kind,
                                 &table_ptr,
                                 &n_entries);

    return ValueFormatter::format_flags(table_ptr,
                                        n_entries,
                                        in_value);
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_fvf(const uint32_t& in_value)
{
    static const ValueFormatter::FvfStyle style = Traits::get_fvf_style();

    return ValueFormatter::format_fvf(in_value,
                                      style);
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_hresult(const int32_t& in_value)
{
    /* HRESULTs returned by Direct3D 8 and 9. */
    static const ValueNameEntry hresult_name_array[] =
    {
        {"S_OK",                                    0x00000000},
        {"S_FALSE",                                 0x00000001},
        {"E_NOINTERFACE",                           0x80004002},
        {"E_FAIL",                                  0x80004005},
        {"E_OUTOFMEMORY",                           0x8007000E},
        {"E_INVALIDARG",                            0x80070057},
        {"D3DERR_OUTOFVIDEOMEMORY",                 0x8876017C},
        {"D3DERR_WASSTILLDRAWING",                  0x8876021C},
        {"D3DERR_WRONGTEXTUREFORMAT",               0x88760818},
        {"D3DERR_UNSUPPORTEDCOLOROPERATION",        0x88760819},
        {"D3DERR_UNSUPPORTEDCOLORARG",              0x8876081A},
        {"D3DERR_UNSUPPORTEDALPHAOPERATION",        0x8876081B},
        {"D3DERR_UNSUPPORTEDALPHAARG",              0x8876081C},
        {"D3DERR_TOOMANYOPERATIONS",                0x8876081D},
        {"D3DERR_CONFLICTINGTEXTUREFILTER",         0x8876081E},
        {"D3DERR_UNSUPPORTEDFACTORVALUE",           0x8876081F},
        {"D3DERR_CONFLICTINGRENDERSTATE",           0x88760821},
        {"D3DERR_UNSUPPORTEDTEXTUREFILTER",         0x88760822},
        {"D3DERR_CONFLICTINGTEXTUREPALETTE",        0x88760826},
        {"D3DERR_DRIVERINTERNALERROR",              0x88760827},
        {"D3DERR_NOTFOUND",                         0x88760866},
        {"D3DERR_MOREDATA",                         0x88760867},
        {"D3DERR_DEVICELOST",                       0x88760868},
        {"D3DERR_DEVICENOTRESET",                   0x88760869},
        {"D3DERR_NOTAVAILABLE",                     0x8876086A},
        {"D3DERR_INVALIDDEVICE",                    0x8876086B},
        {"D3DERR_INVALIDCALL",                      0x8876086C},
        {"D3DERR_DRIVERINVALIDCALL",                0x8876086D},
    };

    return ValueFormatter::format_hresult(hresult_name_array,
                                          static_cast<uint32_t>(sizeof(hresult_name_array) / sizeof(hresult_name_array[0]) ),
                                          in_value);
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_name_field(const char*   in_name_ptr,
                                                                           const size_t& in_field_n_bytes)
{
    const size_t      n_characters = ::strnlen(in_name_ptr,
                                               in_field_n_bytes);
    const std::string name(in_name_ptr,
                           n_characters);

    return "\"" + name + "\"";
}

template<typename Traits>
bool Capture::APIDumpPrinter::D3DDecoder<Traits>::format_present_parameters(const std::vector<uint8_t>& in_chunk_u8_vec,
                                                                            const bool&                 in_has_multi_sample_quality,
                                                                            const char*                 in_interval_field_name_ptr,
                                                                            std::string*                out_text_ptr)
{
    /* The fields before hDeviceWindow, and those after it. The window is as wide as a pointer of the dumped process, and aligned to its size. */
    constexpr size_t N_HEAD_FIELDS          = 6; /* BackBufferWidth to SwapEffect, without MultiSampleQuality */
    constexpr size_t N_TAIL_FIELDS          = 6; /* Windowed to the presentation interval */
    constexpr size_t SWAP_EFFECT_INDEX      = 5; /* without MultiSampleQuality, which is before it */
    constexpr size_t TAIL_N_BYTES           = N_TAIL_FIELDS * sizeof(uint32_t);
    constexpr size_t WINDOW_N_BYTES_ARRAY[] = {sizeof(uint32_t), sizeof(uint64_t)};

    const size_t       n_quality_fields = (in_has_multi_sample_quality) ? 1
                                                                        : 0;
    const size_t       head_n_bytes     = (N_HEAD_FIELDS + n_quality_fields) * sizeof(uint32_t);
    const ChunkReader  reader(in_chunk_u8_vec);
    bool               result           = false;
    std::ostringstream stream;
    size_t             tail_offset      = 0;

    for (const size_t& window_n_bytes : WINDOW_N_BYTES_ARRAY)
    {
        const size_t window_offset = (head_n_bytes + window_n_bytes - 1) / window_n_bytes * window_n_bytes;

        if (in_chunk_u8_vec.size() == window_offset + window_n_bytes + TAIL_N_BYTES)
        {
            result      = true;
            tail_offset = window_offset + window_n_bytes;
        }
    }

    if (result)
    {
        const uint32_t auto_depth_stencil_format = reader.read_u32(tail_offset + 2 * sizeof(uint32_t) );
        const uint32_t back_buffer_format        = reader.read_u32(2 * sizeof(uint32_t) );
        const uint32_t multi_sample_type         = reader.read_u32(4 * sizeof(uint32_t) );
        const uint32_t swap_effect               = reader.read_u32((SWAP_EFFECT_INDEX + n_quality_fields) * sizeof(uint32_t) );

        stream << "{BackBufferWidth=" << reader.read_u32(0 * sizeof(uint32_t) )
               << " BackBufferHeight=" << reader.read_u32(1 * sizeof(uint32_t) )
               << " BackBufferFormat=" << format_enum(ValueKind::FORMAT,
                                                      back_buffer_format)
               << " BackBufferCount=" << reader.read_u32(3 * sizeof(uint32_t) )
               << " MultiSampleType=" << format_enum(ValueKind::MULTI_SAMPLE_TYPE,
                                                     multi_sample_type);

        if (in_has_multi_sample_quality)
        {
            stream << " MultiSampleQuality=" << reader.read_u32(5 * sizeof(uint32_t) );
        }

        stream << " SwapEffect=" << format_enum(ValueKind::SWAP_EFFECT,
                                                swap_effect)
               << " Windowed=" << ValueFormatter::format_boolean(static_cast<int32_t>(reader.read_u32(tail_offset + 0 * sizeof(uint32_t) ) ) )
               << " EnableAutoDepthStencil=" << ValueFormatter::format_boolean(static_cast<int32_t>(reader.read_u32(tail_offset + 1 * sizeof(uint32_t) ) ) )
               << " AutoDepthStencilFormat=" << format_enum(ValueKind::FORMAT,
                                                            auto_depth_stencil_format)
               << " Flags=" << ValueFormatter::format_hex(reader.read_u32(tail_offset + 3 * sizeof(uint32_t) ) )
               << " FullScreen_RefreshRateInHz=" << reader.read_u32(tail_offset + 4 * sizeof(uint32_t) )
               << " " << in_interval_field_name_ptr << "=" << ValueFormatter::format_hex(reader.read_u32(tail_offset + 5 * sizeof(uint32_t) ) ) << "}";

        *out_text_ptr = stream.str();
    }

    return result;
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::format_resource_properties(const uint32_t& in_format,
                                                                                    const uint32_t& in_type,
                                                                                    const uint32_t& in_usage,
                                                                                    const uint32_t& in_pool)
{
    const std::string format_name = format_enum(ValueKind::FORMAT,
                                                in_format);
    const std::string pool_name   = format_enum(ValueKind::POOL,
                                                in_pool);
    const std::string type_name   = format_enum(ValueKind::RESOURCE_TYPE,
                                                in_type);
    const std::string usage_names = format_flags(ValueKind::USAGE_FLAGS,
                                                 in_usage);

    return "Format=" + format_name + " Type=" + type_name + " Usage=" + usage_names + " Pool=" + pool_name;
}

template<typename Traits>
bool Capture::APIDumpPrinter::D3DDecoder<Traits>::format_struct(const ValueKind& in_kind,
                                                                const std::vector<uint8_t>&                 in_chunk_u8_vec,
                                                                std::string*                                out_text_ptr) const
{
    /* The dumped process may be 32- or 64-bit, so the layout of the structures holding pointers differs. */
    constexpr size_t POINTER_N_BYTES_32 = 4;
    constexpr size_t POINTER_N_BYTES_64 = 8;

    constexpr size_t CREATION_PARAMETERS_HEAD_N_BYTES = 2 * sizeof(uint32_t); /* AdapterOrdinal, DeviceType */
    constexpr size_t CREATION_PARAMETERS_N_BYTES_32   = CREATION_PARAMETERS_HEAD_N_BYTES + POINTER_N_BYTES_32 + sizeof(uint32_t); /* hFocusWindow, BehaviorFlags */
    constexpr size_t CREATION_PARAMETERS_N_BYTES_64   = 3 * POINTER_N_BYTES_64; /* the same, padded to pointer alignment */
    constexpr size_t GUID_TEXT_N_BYTES                = 39;                     /* "{8-4-4-4-12 hex digits}" and NUL */
    constexpr size_t LOCKED_BOX_BITS_OFFSET           = 2 * sizeof(uint32_t); /* RowPitch, SlicePitch */
    constexpr size_t LOCKED_BOX_N_BYTES_32            = LOCKED_BOX_BITS_OFFSET + POINTER_N_BYTES_32;
    constexpr size_t LOCKED_BOX_N_BYTES_64            = LOCKED_BOX_BITS_OFFSET + POINTER_N_BYTES_64;
    constexpr size_t LOCKED_RECT_N_BYTES_32           = sizeof(uint32_t) + POINTER_N_BYTES_32;
    constexpr size_t LOCKED_RECT_N_BYTES_64           = 2 * POINTER_N_BYTES_64; /* Pitch, padded to pointer alignment; pBits */
    constexpr size_t MAX_N_DISPLAYED_FLOATS           = 64;                     /* 16 registers of a shader */
    constexpr size_t MAX_N_DISPLAYED_ITEMS            = 8;                      /* of another printed array */

    const ChunkReader  reader(in_chunk_u8_vec);
    std::ostringstream stream;
    bool               result = false;

    switch (in_kind)
    {
        case ValueKind::BOX:
        {
            Interception::Hooks::Common::D3DBOX value;

            if (reader.read_struct(&value) )
            {
                stream << "{Left=" << value.Left << " Top=" << value.Top << " Right=" << value.Right << " Bottom=" << value.Bottom
                       << " Front=" << value.Front << " Back=" << value.Back << "}";

                result = true;
            }

            break;
        }

        case ValueKind::CLIP_STATUS:
        {
            Interception::Hooks::Common::D3DCLIPSTATUS value;

            if (reader.read_struct(&value) )
            {
                stream << "{ClipUnion=" << ValueFormatter::format_hex(value.ClipUnion) << " ClipIntersection=" << ValueFormatter::format_hex(value.ClipIntersection) << "}";

                result = true;
            }

            break;
        }

        case ValueKind::CREATION_PARAMETERS:
        {
            /* The layout depends on the pointer size of the dumped process. */
            const size_t pointer_size = (in_chunk_u8_vec.size() == CREATION_PARAMETERS_N_BYTES_32) ? POINTER_N_BYTES_32
                                                                                                    : POINTER_N_BYTES_64;

            if (in_chunk_u8_vec.size() == CREATION_PARAMETERS_N_BYTES_32 ||
                in_chunk_u8_vec.size() == CREATION_PARAMETERS_N_BYTES_64)
            {
                const uint32_t behavior_flags = reader.read_u32(CREATION_PARAMETERS_HEAD_N_BYTES + pointer_size);
                const uint32_t device_type    = reader.read_u32(1 * sizeof(uint32_t));

                stream << "{AdapterOrdinal=" << reader.read_u32(0 * sizeof(uint32_t))
                       << " DeviceType=" << format_enum(ValueKind::DEVICE_TYPE,
                                                        device_type)
                       << " BehaviorFlags=" << format_flags(ValueKind::CREATE_FLAGS,
                                                            behavior_flags) << "}";

                result = true;
            }

            break;
        }

        case ValueKind::DISPLAY_MODE:
        {
            Interception::Hooks::Common::D3DDISPLAYMODE value;

            if (reader.read_struct(&value) )
            {
                stream << "{Width=" << value.Width << " Height=" << value.Height << " RefreshRate=" << value.RefreshRate
                       << " Format=" << format_enum(ValueKind::FORMAT,
                                                    value.Format) << "}";

                result = true;
            }

            break;
        }

        case ValueKind::FLOAT_ARRAY:
        {
            if (in_chunk_u8_vec.size() % sizeof(float) == 0)
            {
                const size_t n_floats = in_chunk_u8_vec.size() / sizeof(float);

                stream << "[";

                for (size_t n_float = 0;
                            n_float < n_floats && n_float < MAX_N_DISPLAYED_FLOATS;
                          ++n_float)
                {
                    float value;

                    ::memcpy(&value,
                             in_chunk_u8_vec.data() + n_float * sizeof(float),
                             sizeof(float) );

                    stream << ((n_float == 0) ? "" : " ") << value;
                }

                stream << ((n_floats > MAX_N_DISPLAYED_FLOATS) ? " ..." : "") << "]";

                result = true;
            }

            break;
        }

        case ValueKind::GAMMA_RAMP:
        {
            Interception::Hooks::Common::D3DGAMMARAMP value;

            if (reader.read_struct(&value) )
            {
                const size_t last_entry = (sizeof(value.red) / sizeof(value.red[0]) ) - 1;

                stream << "{red[0]=" << value.red[0] << " red[" << last_entry << "]=" << value.red[last_entry]
                       << " green[0]=" << value.green[0] << " green[" << last_entry << "]=" << value.green[last_entry]
                       << " blue[0]=" << value.blue[0] << " blue[" << last_entry << "]=" << value.blue[last_entry] << "}";

                result = true;
            }

            break;
        }

        case ValueKind::GUID:
        {
            GUID value;

            if (reader.read_struct(&value) )
            {
                char buffer_i8vec39[GUID_TEXT_N_BYTES];

                ::snprintf(buffer_i8vec39,
                         sizeof(buffer_i8vec39),
                         "{%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
                         value.Data1,
                         value.Data2,
                         value.Data3,
                         value.Data4[0],
                         value.Data4[1],
                         value.Data4[2],
                         value.Data4[3],
                         value.Data4[4],
                         value.Data4[5],
                         value.Data4[6],
                         value.Data4[7]);

                stream << buffer_i8vec39;

                result = true;
            }

            break;
        }

        case ValueKind::INDEX_BUFFER_DESC:
        {
            Interception::Hooks::Common::D3DINDEXBUFFER_DESC value;

            if (reader.read_struct(&value) )
            {
                stream << "{" << format_resource_properties(value.Format,
                                                            value.Type,
                                                            value.Usage,
                                                            value.Pool)
                       << " Size=" << value.Size << "}";

                result = true;
            }

            break;
        }

        case ValueKind::LIGHT:
        {
            Interception::Hooks::Common::D3DLIGHT value;

            if (reader.read_struct(&value) )
            {
                stream << "{Type=" << format_enum(ValueKind::LIGHT_TYPE,
                                                  value.Type)
                       << " Diffuse=" << format_color_value(value.Diffuse)
                       << " Specular=" << format_color_value(value.Specular)
                       << " Ambient=" << format_color_value(value.Ambient)
                       << " Position=(" << value.Position.x << " " << value.Position.y << " " << value.Position.z << ")"
                       << " Direction=(" << value.Direction.x << " " << value.Direction.y << " " << value.Direction.z << ")"
                       << " Range=" << value.Range
                       << " Falloff=" << value.Falloff
                       << " Attenuation=(" << value.Attenuation0 << " " << value.Attenuation1 << " " << value.Attenuation2 << ")"
                       << " Theta=" << value.Theta
                       << " Phi=" << value.Phi << "}";

                result = true;
            }

            break;
        }

        case ValueKind::LOCKED_BOX:
        {
            /* The layout depends on the pointer size of the dumped process. */
            if (in_chunk_u8_vec.size() == LOCKED_BOX_N_BYTES_32 ||
                in_chunk_u8_vec.size() == LOCKED_BOX_N_BYTES_64)
            {
                uint64_t bits_ptr = 0;

                ::memcpy(&bits_ptr,
                       in_chunk_u8_vec.data() + LOCKED_BOX_BITS_OFFSET,
                       in_chunk_u8_vec.size() - LOCKED_BOX_BITS_OFFSET);

                stream << "{RowPitch=" << static_cast<int32_t>(reader.read_u32(0 * sizeof(uint32_t)) )
                       << " SlicePitch=" << static_cast<int32_t>(reader.read_u32(1 * sizeof(uint32_t)) )
                       << " pBits=0x" << std::hex << bits_ptr << "}";

                result = true;
            }

            break;
        }

        case ValueKind::LOCKED_RECT:
        {
            /* The layout depends on the pointer size of the dumped process. */
            if (in_chunk_u8_vec.size() == LOCKED_RECT_N_BYTES_32 ||
                in_chunk_u8_vec.size() == LOCKED_RECT_N_BYTES_64)
            {
                const size_t pointer_size = (in_chunk_u8_vec.size() == LOCKED_RECT_N_BYTES_32) ? POINTER_N_BYTES_32
                                                                                                : POINTER_N_BYTES_64;

                uint64_t bits_ptr = 0;

                ::memcpy(&bits_ptr,
                       in_chunk_u8_vec.data() + in_chunk_u8_vec.size() - pointer_size,
                       pointer_size);

                stream << "{Pitch=" << static_cast<int32_t>(reader.read_u32(0 * sizeof(uint32_t)) ) << " pBits=0x" << std::hex << bits_ptr << "}";

                result = true;
            }

            break;
        }

        case ValueKind::MATERIAL:
        {
            Interception::Hooks::Common::D3DMATERIAL value;

            if (reader.read_struct(&value) )
            {
                stream << "{Diffuse=" << format_color_value(value.Diffuse)
                       << " Ambient=" << format_color_value(value.Ambient)
                       << " Specular=" << format_color_value(value.Specular)
                       << " Emissive=" << format_color_value(value.Emissive)
                       << " Power=" << value.Power << "}";

                result = true;
            }

            break;
        }

        case ValueKind::MATRIX:
        {
            Interception::Hooks::Common::D3DMATRIX value;

            if (reader.read_struct(&value) )
            {
                stream << "{";

                for (uint32_t n_row = 0;
                              n_row < sizeof(value.m) / sizeof(value.m[0]);
                            ++n_row)
                {
                    stream << ((n_row == 0) ? "" : " ")
                           << "[" << value.m[n_row][0] << " " << value.m[n_row][1] << " " << value.m[n_row][2] << " " << value.m[n_row][3] << "]";
                }

                stream << "}";

                result = true;
            }

            break;
        }

        case ValueKind::POINT_ARRAY:
        {
            if (in_chunk_u8_vec.size() % sizeof(POINT) == 0)
            {
                const size_t n_points = in_chunk_u8_vec.size() / sizeof(POINT);

                stream << "[";

                for (size_t n_point = 0;
                            n_point < n_points && n_point < MAX_N_DISPLAYED_ITEMS;
                          ++n_point)
                {
                    stream << ((n_point == 0) ? "" : " ")
                           << "(" << static_cast<int32_t>(reader.read_u32(n_point * sizeof(POINT) + 0 * sizeof(uint32_t)) )
                           << " " << static_cast<int32_t>(reader.read_u32(n_point * sizeof(POINT) + 1 * sizeof(uint32_t)) ) << ")";
                }

                stream << ((n_points > MAX_N_DISPLAYED_ITEMS) ? " ..." : "") << "] (" << n_points << " points)";

                result = true;
            }

            break;
        }

        case ValueKind::RASTER_STATUS:
        {
            Interception::Hooks::Common::D3DRASTER_STATUS value;

            if (reader.read_struct(&value) )
            {
                stream << "{InVBlank=" << ValueFormatter::format_boolean(value.InVBlank) << " ScanLine=" << value.ScanLine << "}";

                result = true;
            }

            break;
        }

        case ValueKind::RECT:
        {
            RECT value;

            if (reader.read_struct(&value) )
            {
                stream << "{left=" << value.left << " top=" << value.top << " right=" << value.right << " bottom=" << value.bottom << "}";

                result = true;
            }

            break;
        }

        case ValueKind::RECT_ARRAY:
        {
            /* D3DRECT and RECT are both four 32-bit integers. */
            if (in_chunk_u8_vec.size() % sizeof(RECT) == 0)
            {
                const size_t n_rects = in_chunk_u8_vec.size() / sizeof(RECT);

                stream << "[";

                for (size_t n_rect = 0;
                            n_rect < n_rects && n_rect < MAX_N_DISPLAYED_ITEMS;
                          ++n_rect)
                {
                    stream << ((n_rect == 0) ? "" : " ")
                           << "{" << static_cast<int32_t>(reader.read_u32(n_rect * sizeof(RECT) + 0 * sizeof(uint32_t)) )
                           << " " << static_cast<int32_t>(reader.read_u32(n_rect * sizeof(RECT) + 1 * sizeof(uint32_t)) )
                           << " " << static_cast<int32_t>(reader.read_u32(n_rect * sizeof(RECT) + 2 * sizeof(uint32_t)) )
                           << " " << static_cast<int32_t>(reader.read_u32(n_rect * sizeof(RECT) + 3 * sizeof(uint32_t)) ) << "}";
                }

                stream << ((n_rects > MAX_N_DISPLAYED_ITEMS) ? " ..." : "") << "] (" << n_rects << " rects)";

                result = true;
            }

            break;
        }

        case ValueKind::RECT_PATCH_INFO:
        {
            Interception::Hooks::Common::D3DRECTPATCH_INFO value;

            if (reader.read_struct(&value) )
            {
                stream << "{StartVertexOffsetWidth=" << value.StartVertexOffsetWidth
                       << " StartVertexOffsetHeight=" << value.StartVertexOffsetHeight
                       << " Width=" << value.Width
                       << " Height=" << value.Height
                       << " Stride=" << value.Stride
                       << " Basis=" << format_enum(ValueKind::BASIS_TYPE,
                                                   value.Basis)
                       << " Order=" << format_enum(ValueKind::ORDER_TYPE,
                                                   value.Order) << "}";

                result = true;
            }

            break;
        }

        case ValueKind::TRI_PATCH_INFO:
        {
            Interception::Hooks::Common::D3DTRIPATCH_INFO value;

            if (reader.read_struct(&value) )
            {
                stream << "{StartVertexOffset=" << value.StartVertexOffset
                       << " NumVertices=" << value.NumVertices
                       << " Basis=" << format_enum(ValueKind::BASIS_TYPE,
                                                   value.Basis)
                       << " Order=" << format_enum(ValueKind::ORDER_TYPE,
                                                   value.Order) << "}";

                result = true;
            }

            break;
        }

        case ValueKind::VERTEX_BUFFER_DESC:
        {
            Interception::Hooks::Common::D3DVERTEXBUFFER_DESC value;

            if (reader.read_struct(&value) )
            {
                stream << "{" << format_resource_properties(value.Format,
                                                            value.Type,
                                                            value.Usage,
                                                            value.Pool)
                       << " Size=" << value.Size
                       << " FVF=" << format_fvf(value.FVF) << "}";

                result = true;
            }

            break;
        }

        case ValueKind::VIEWPORT:
        {
            Interception::Hooks::Common::D3DVIEWPORT value;

            if (reader.read_struct(&value) )
            {
                stream << "{X=" << value.X << " Y=" << value.Y << " Width=" << value.Width << " Height=" << value.Height
                       << " MinZ=" << value.MinZ << " MaxZ=" << value.MaxZ << "}";

                result = true;
            }

            break;
        }

        default:
        {
            std::string version_text;

            result = format_version_struct(in_kind,
                                           in_chunk_u8_vec,
                                          &version_text);

            stream << version_text;

            break;
        }
    }

    if (result)
    {
        *out_text_ptr = stream.str();
    }

    return result;
}

template<typename Traits>
std::string Capture::APIDumpPrinter::D3DDecoder<Traits>::get_object_name(const void* in_object_ptr,
                                                                         const char* in_type_name_ptr) const
{
    return m_object_namer.get_name(reinterpret_cast<uint64_t>(in_object_ptr),
                                   in_type_name_ptr);
}

template<typename Traits>
bool Capture::APIDumpPrinter::D3DDecoder<Traits>::print_argument(FILE*                                        in_file_handle,
                                                                 const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                 const uint32_t&                              in_n_argument,
                                                                 const bool&                                  in_is_out,
                                                                 const APIInterceptor::APIFunctionArgument&   in_argument,
                                                                 const Capture::APIDumpLoader::Workload&      in_workload) const
{
    typename Traits::ArgumentInfo info   = {};
    bool                          result = false;
    std::string                   text;

    if (Traits::get_argument_info(in_call.func,
                                  in_n_argument,
                                 &info) == false)
    {
        goto end;
    }

    switch (info.kind)
    {
        case ValueKind::BOOLEAN:
        {
            result = ArgumentFormatter::format_boolean(in_argument,
                                                      &text);

            break;
        }

        case ValueKind::BACK_BUFFER_TYPE:
        case ValueKind::CUBE_MAP_FACE:
        case ValueKind::DEVICE_TYPE:
        case ValueKind::FORMAT:
        case ValueKind::MULTI_SAMPLE_TYPE:
        case ValueKind::POOL:
        case ValueKind::PRIMITIVE_TYPE:
        case ValueKind::QUERY_TYPE:
        case ValueKind::RENDER_STATE_TYPE:
        case ValueKind::RESOURCE_TYPE:
        case ValueKind::SAMPLER_STATE_TYPE:
        case ValueKind::STATE_BLOCK_TYPE:
        case ValueKind::SWAP_EFFECT:
        case ValueKind::TEXTURE_FILTER_TYPE:
        case ValueKind::TEXTURE_STAGE_STATE_TYPE:
        case ValueKind::TRANSFORM_STATE_TYPE:
        {
            const auto format_enum_func = [&info](const uint32_t& in_value)
            {
                return format_enum(info.kind,
                                   in_value);
            };

            result = ArgumentFormatter::format_u32(in_argument,
                                                   format_enum_func,
                                                  &text);

            break;
        }

        case ValueKind::CLEAR_FLAGS:
        case ValueKind::CREATE_FLAGS:
        case ValueKind::LOCK_FLAGS:
        case ValueKind::USAGE_FLAGS:
        {
            const auto format_flags_func = [&info](const uint32_t& in_value)
            {
                return format_flags(info.kind,
                                    in_value);
            };

            result = ArgumentFormatter::format_u32(in_argument,
                                                   format_flags_func,
                                                  &text);

            break;
        }

        case ValueKind::COLOR:
        {
            result = ArgumentFormatter::format_u32(in_argument,
                                                   &ValueFormatter::format_color,
                                                  &text);

            break;
        }

        case ValueKind::FVF_FLAGS:
        {
            result = ArgumentFormatter::format_u32(in_argument,
                                                   &format_fvf,
                                                  &text);

            break;
        }

        case ValueKind::HRESULT:
        {
            result = ArgumentFormatter::format_i32(in_argument,
                                                   &format_hresult,
                                                  &text);

            break;
        }

        case ValueKind::OBJECT:
        {
            const auto get_object_name_func = [this, &info](const void* in_pointer)
            {
                return get_object_name(in_pointer,
                                       info.object_type_name_ptr);
            };

            result = ArgumentFormatter::format_pointer(in_argument,
                                                       get_object_name_func,
                                                      &text);

            break;
        }

        case ValueKind::OBJECT_OUT:
        {
            const auto get_object_name_func = [this, &info](const void* in_pointer)
            {
                return get_object_name(in_pointer,
                                       info.object_type_name_ptr);
            };

            result = ArgumentFormatter::format_pointer_out(in_argument,
                                                           in_is_out,
                                                           get_object_name_func,
                                                          &text);

            break;
        }

        case ValueKind::RENDER_STATE_VALUE:
        case ValueKind::SAMPLER_STATE_VALUE:
        case ValueKind::TEXTURE_STAGE_STATE_VALUE:
        {
            const auto format_state_value_func = [&info](const uint32_t& in_state,
                                                         const uint32_t& in_value)
            {
                StateValueInfo value_info = {};

                D3DNames::get_state_value_info(info.kind,
                                               in_state,
                                              &value_info);

                return ValueFormatter::format_state_value(value_info,
                                                          in_value);
            };

            result = ArgumentFormatter::format_u32_after_state(in_call,
                                                               in_n_argument,
                                                               in_argument,
                                                               format_state_value_func,
                                                              &text);

            break;
        }

        case ValueKind::PLAIN:
        {
            break;
        }

        default:
        {
            const auto format_struct_func = [this, &info](const Capture::APIDumpLoader::DataChunk& in_chunk,
                                                    std::string*                             out_text_ptr)
            {
                return format_struct(info.kind,
                                     in_chunk,
                                     out_text_ptr);
            };

            /* Structures and GUIDs, stored as data chunks. */
            result = ArgumentFormatter::format_chunk(in_workload,
                                                     in_argument,
                                                     format_struct_func,
                                                    &text);

            break;
        }
    }

    if (result == false)
    {
        goto end;
    }

    ::fprintf(in_file_handle,
            "%s",
            text.c_str() );

end:
    return result;
}

template<typename Traits>
bool Capture::APIDumpPrinter::D3DDecoder<Traits>::print_returned_value(FILE*                                        in_file_handle,
                                                                       const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                       const APIInterceptor::APIFunctionArgument&   in_returned_value) const
{
    typename Traits::ArgumentInfo info   = {};
    bool                          result = false;
    std::string                   text;

    if (in_call.func == Traits::get_create_api_function() )
    {
        text   = get_object_name(in_returned_value.get_ptr(),
                                 Traits::get_create_api_object_type_name_ptr() );
        result = true;
    }
    else
    {
        if (Traits::get_return_info(in_call.func,
                                   &info) == false)
        {
            goto end;
        }

        const bool is_enum = (info.kind == ValueKind::QUERY_TYPE          ||
                              info.kind == ValueKind::RESOURCE_TYPE       ||
                              info.kind == ValueKind::TEXTURE_FILTER_TYPE);

        if (info.kind              == ValueKind::HRESULT &&
            in_returned_value.type == APIInterceptor::ARGTYPE_I32)
        {
            text   = format_hresult(in_returned_value.get_i32() );
            result = true;
        }
        else
        if (info.kind              == ValueKind::BOOLEAN &&
            in_returned_value.type == APIInterceptor::ARGTYPE_I32)
        {
            text   = ValueFormatter::format_boolean(in_returned_value.get_i32() );
            result = true;
        }
        else
        if (is_enum                                                  &&
            in_returned_value.type == APIInterceptor::ARGTYPE_U32)
        {
            text   = format_enum(info.kind,
                                 in_returned_value.get_u32() );
            result = true;
        }
    }

    if (result == false)
    {
        goto end;
    }

    ::fprintf(in_file_handle,
            "%s",
            text.c_str() );

end:
    return result;
}

template<typename Traits>
void Capture::APIDumpPrinter::D3DDecoder<Traits>::register_created_objects(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                           const Capture::APIDumpLoader::Workload&      in_workload)
{
    (void) in_workload;

    const auto register_func = [&](const void* in_object_ptr,
                                   const char* in_type_name_ptr,
                                   const bool& in_is_new)
    {
        m_object_namer.register_object(reinterpret_cast<uint64_t>(in_object_ptr),
                                       in_type_name_ptr,
                                       in_is_new);
    };

    if (in_call.func == Traits::get_create_api_function() )
    {
        if (in_call.returned_value_ptr != nullptr &&
            in_call.returned_value_ptr->type == APIInterceptor::ARGTYPE_VOID_PTR)
        {
            register_func(in_call.returned_value_ptr->get_ptr(),
                          Traits::get_create_api_object_type_name_ptr(),
                          true); /* in_is_new */
        }
    }
    else
    {
        const auto* method_info_ptr = Traits::get_method_info_ptr(in_call.func);

        bool is_call_succeeded = false;

        if (in_call.returned_value_ptr       != nullptr                     &&
            in_call.returned_value_ptr->type == APIInterceptor::ARGTYPE_I32)
        {
            const int32_t returned_value = in_call.returned_value_ptr->get_i32();

            is_call_succeeded = (returned_value >= 0);
        }

        if (is_call_succeeded   &&
            method_info_ptr != nullptr)
        {
            /* Create* methods, and EndStateBlock of Direct3D 9, always return new objects; Get* ones return existing objects, which may be unknown to us. */
            constexpr char CREATE_PREFIX[]        = "Create";
            constexpr char END_STATE_BLOCK_NAME[] = "EndStateBlock";

            const int  create_difference          = ::strncmp(method_info_ptr->method_name_ptr,
                                                              CREATE_PREFIX,
                                                              sizeof(CREATE_PREFIX) - 1);
            const int  end_state_block_difference = ::strcmp (method_info_ptr->method_name_ptr,
                                                              END_STATE_BLOCK_NAME);
            const bool is_new                     = (create_difference          == 0 ||
                                                     end_state_block_difference == 0);

            for (uint32_t n_argument = 0;
                          n_argument < in_call.arg_out_vec.size();
                        ++n_argument)
            {
                typename Traits::ArgumentInfo info = {};

                const bool is_argument_known = Traits::get_argument_info(in_call.func,
                                                                         n_argument,
                                                                        &info);

                if (is_argument_known == false)
                {
                    continue;
                }

                if (info.kind                               == ValueKind::OBJECT_OUT &&
                    in_call.arg_out_vec.at(n_argument).type == APIInterceptor::ARGTYPE_VOID_PTR)
                {
                    register_func(in_call.arg_out_vec.at(n_argument).get_ptr(),
                                  info.object_type_name_ptr,
                                  is_new);
                }
            }
        }
    }
}

#endif /* APIDUMPPRINTER_D3D_DECODER_H */
