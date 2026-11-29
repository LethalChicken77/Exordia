#include "console.hpp"
#include "graphics/api/texture_properties.hpp"
#include "texture_asset.hpp"
#include "file_util.hpp"
#include "graphics/resources/layouts/var_layout.hpp"
#include "asset.hpp"
#include "core/asset_manager.hpp"
#include <filesystem>
#include <memory>
#include "TuiScript.h"
#include "TuiTable.h"
#include "TuiTypes.h"
#include "tui_helpers.hpp"


namespace graphics
{

void parseProperties(tui::table table, TextureConfig& config)
{
    table = table->getTable("properties");
    if(!table)
        return;

    TuiHelpers::ReadBool(table, "generateMipmaps", config.generateMipmaps);

    tui::table swizTable = table->getTable("swizzle");
    if(swizTable)
    {
        TuiHelpers::ReadEnum(swizTable, "r", config.swizzle.r, SwizzleChannel::Red, SwizzleChannel::One);
        TuiHelpers::ReadEnum(swizTable, "g", config.swizzle.g, SwizzleChannel::Red, SwizzleChannel::One);
        TuiHelpers::ReadEnum(swizTable, "b", config.swizzle.b, SwizzleChannel::Red, SwizzleChannel::One);
        TuiHelpers::ReadEnum(swizTable, "a", config.swizzle.a, SwizzleChannel::Red, SwizzleChannel::One);
    }
    TuiHelpers::ReadEnum(table, "shape", config.shape, TextureShape::s1D, TextureShape::ArrayCube);

    TuiHelpers::ReadEnum(table, "wrapU", config.wrapU, TextureWrapMode::Repeat, TextureWrapMode::MirrorClampToEdge);
    TuiHelpers::ReadEnum(table, "wrapV", config.wrapV, TextureWrapMode::Repeat, TextureWrapMode::MirrorClampToEdge);
    TuiHelpers::ReadEnum(table, "wrapW", config.wrapW, TextureWrapMode::Repeat, TextureWrapMode::MirrorClampToEdge);

    TextureFilterMode combinedFilter{};
    if(TuiHelpers::ReadEnum(table, "filterMode", combinedFilter, TextureFilterMode::Nearest, TextureFilterMode::Cubic))
    {
        config.magFilter = combinedFilter;
        config.minFilter = combinedFilter;
    }
    TuiHelpers::ReadEnum(table, "magFilter", config.magFilter, TextureFilterMode::Nearest, TextureFilterMode::Cubic);
    TuiHelpers::ReadEnum(table, "minFilter", config.minFilter, TextureFilterMode::Nearest, TextureFilterMode::Cubic);
    TuiHelpers::ReadEnum(table, "mipmapMode", config.mipmapMode, MipmapMode::None, MipmapMode::Linear);

    TuiHelpers::ReadFloat(table, "mipLodBias", config.mipLodBias);

    TuiHelpers::ReadEnum(table, "borderColorMode", config.borderColorMode, BorderColorMode::FTransparentBlack, BorderColorMode::ICustom);
    TuiHelpers::ReadVec4(table, "borderColor", *config.borderColor.Vec4Ptr());

    TuiHelpers::ReadBool(table, "anisotropicFiltering", config.anisotropicFiltering);
    TuiHelpers::ReadFloat(table, "maxAnisotropy", config.maxAnisotropy);

    TuiHelpers::ReadBool(table, "compareEnable", config.compareEnable);
    TuiHelpers::ReadEnum(table, "compareOp", config.compareOp, CompareOp::Never, CompareOp::Always);

    TuiHelpers::ReadFloat(table, "minLod", config.minLod);
    TuiHelpers::ReadFloat(table, "maxLod", config.maxLod);

    TuiHelpers::ReadBool(table, "srgb", config.srgb);
    TuiHelpers::ReadBool(table, "readWrite", config.readWrite);

    TuiHelpers::ReadFloat(table, "pixelsPerUnit", config.pixelsPerUnit);
}


void parseSprites(tui::table table, std::vector<Sprite>& sprites, Texture texture)
{
    table = table->getTable("sprites");
    if(!table)
        return;
    sprites.reserve(table->objectsByStringKey.size());
    for(const std::pair<std::string, tui::ref>& entry : table->objectsByStringKey)
    {
        tui::table entryTable = tui::toTable(entry.second);
        if(!entryTable)
            continue;
        Sprite s{};
        s.name = entry.first;
        s.SetTexture(texture);

        glm::vec2 pos;
        if(TuiHelpers::ReadVec2(entryTable, "pos", pos))
            s.SetPosition(pos);
        glm::vec2 size;
        if(TuiHelpers::ReadVec2(entryTable, "size", size))
            s.SetSize(size);
        glm::vec4 border;
        if(TuiHelpers::ReadVec4(entryTable, "border", border))
            s.SetBorder(border);
        glm::vec2 pivot;
        if(TuiHelpers::ReadVec2(entryTable, "pivot", pivot))
            s.SetPivot(pivot);

        Console::logf("\tLoaded sprite {}", entry.first, "TextureAsset");
        sprites.push_back(s);
    }
    sprites.shrink_to_fit();
}

void TextureAsset::Load() {
    m_status = core::AssetStatus::Loading;
    if(!loadFile()) {
        invalidate();
        return;
    }

    texture = std::make_shared<TextureData>();
    FileType type = FileUtil::IdentifyFileType(Path(), Data());
    switch(type)
    {
    case FileType::Png:
    case FileType::Jpeg:
        texture->LoadSTB(Data<uint8_t>());
        break;
    case FileType::Exr:
        texture->LoadEXR(Data<uint8_t>());
        break;
    default:
        invalidate(std::format("Unsupported image type {}", Path()));
        return;
    }

    if(MetadataString().length() > 0)
    {
        std::string dataString = std::string(MetadataString());
        tui::table table = tui::toTable(TuiRef::loadString(dataString, "loadString"));
        // Load texture properties
        if(table)
        {
            parseProperties(table, texture->properties);
            parseSprites(table, sprites, texture);
        }
    }

    texture->Create();
    texture->name = std::filesystem::path(Path()).stem().string();
    
    m_status = core::AssetStatus::Ready;
    unloadFile();
}

void TextureAsset::Unload() {
    // TODO: Unload texture data if not RW enabled
    unloadFile();
}

const Sprite* TextureAsset::GetSprite(std::string_view name) const
{
    for(const Sprite& sprite : sprites)
    {
        if(sprite.name == name)
        {
            return &sprite;
        }
    }
    return nullptr;
}


} // namespace graphics