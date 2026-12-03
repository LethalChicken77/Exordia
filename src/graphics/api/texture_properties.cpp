#include "texture_properties.hpp"
#include <format>
#include "tui_helpers.hpp"
#include <TuiScript.h>

namespace graphics
{

std::string ImageFormat::ToString() const
{
    return std::format("ImageFormat{{SRGB: {} \tChannel Count: {} \tChannel Size: {} \tData Type: {} \tChannel Order: {}}}",
        isSRGB, channelCount, channelSize, (uint8_t)dataType, (uint8_t)channelOrder);
}

void TextureConfig::SetFromTui(tui::table table)
{
    
    table = table->getTable("properties");
    if(!table)
        return;

    TuiHelpers::ReadBool(table, "generateMipmaps", generateMipmaps);

    tui::table swizTable = table->getTable("swizzle");
    if(swizTable)
    {
        TuiHelpers::ReadEnum(swizTable, "r", swizzle.r, SwizzleChannel::Red, SwizzleChannel::One);
        TuiHelpers::ReadEnum(swizTable, "g", swizzle.g, SwizzleChannel::Red, SwizzleChannel::One);
        TuiHelpers::ReadEnum(swizTable, "b", swizzle.b, SwizzleChannel::Red, SwizzleChannel::One);
        TuiHelpers::ReadEnum(swizTable, "a", swizzle.a, SwizzleChannel::Red, SwizzleChannel::One);
    }
    TuiHelpers::ReadEnum(table, "shape", shape, TextureShape::s1D, TextureShape::ArrayCube);

    TuiHelpers::ReadEnum(table, "wrapU", wrapU, TextureWrapMode::Repeat, TextureWrapMode::MirrorClampToEdge);
    TuiHelpers::ReadEnum(table, "wrapV", wrapV, TextureWrapMode::Repeat, TextureWrapMode::MirrorClampToEdge);
    TuiHelpers::ReadEnum(table, "wrapW", wrapW, TextureWrapMode::Repeat, TextureWrapMode::MirrorClampToEdge);

    TextureFilterMode combinedFilter{};
    if(TuiHelpers::ReadEnum(table, "filterMode", combinedFilter, TextureFilterMode::Nearest, TextureFilterMode::Cubic))
    {
        magFilter = combinedFilter;
        minFilter = combinedFilter;
    }
    TuiHelpers::ReadEnum(table, "magFilter", magFilter, TextureFilterMode::Nearest, TextureFilterMode::Cubic);
    TuiHelpers::ReadEnum(table, "minFilter", minFilter, TextureFilterMode::Nearest, TextureFilterMode::Cubic);
    TuiHelpers::ReadEnum(table, "mipmapMode", mipmapMode, MipmapMode::None, MipmapMode::Linear);

    TuiHelpers::ReadFloat(table, "mipLodBias", mipLodBias);

    TuiHelpers::ReadEnum(table, "borderColorMode", borderColorMode, BorderColorMode::FTransparentBlack, BorderColorMode::ICustom);
    TuiHelpers::ReadVec4(table, "borderColor", *borderColor.Vec4Ptr());

    TuiHelpers::ReadBool(table, "anisotropicFiltering", anisotropicFiltering);
    TuiHelpers::ReadFloat(table, "maxAnisotropy", maxAnisotropy);

    TuiHelpers::ReadBool(table, "compareEnable", compareEnable);
    TuiHelpers::ReadEnum(table, "compareOp", compareOp, CompareOp::Never, CompareOp::Always);

    TuiHelpers::ReadFloat(table, "minLod", minLod);
    TuiHelpers::ReadFloat(table, "maxLod", maxLod);

    TuiHelpers::ReadBool(table, "srgb", srgb);
    TuiHelpers::ReadBool(table, "readWrite", readWrite);

    TuiHelpers::ReadFloat(table, "pixelsPerUnit", pixelsPerUnit);
}

} // namespace graphics