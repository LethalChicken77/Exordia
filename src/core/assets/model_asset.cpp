#include "model_asset.hpp"

#include "core/asset_manager.hpp"
#include "file_util.hpp"
#include "graphics/api/shader_config.hpp"
#include "modules.hpp"
#include "utils/debug.hpp"
#include "graphics/api/shader_compile.hpp"
#include "console.hpp"
#include "tui_helpers.hpp"

#include "TuiScript.h"

#include <tiny_obj_loader.h>
#include <memory>
#include <cmath>
#include <type_traits>
#include <slang-com-ptr.h>
#include <slang.h>

namespace exo {

// void parseProperties(tui::table table, ShaderProperties& props)
// {
//     table = table->getTable("properties");
//     if(!table)
//         return;

//     TuiHelpers::ReadEnum(table, "shaderType", props.shaderType, ShaderType::Lit, ShaderType::UI);
//     TuiHelpers::ReadEnum(table, "drawMode", props.drawMode, DrawMode::Fill, DrawMode::Points);
//     TuiHelpers::ReadEnum(table, "blendMode", props.blendMode, BlendMode::Opaque, BlendMode::Premultiply);
//     TuiHelpers::ReadEnum(table, "cullMode", props.cullMode, CullMode::None, CullMode::Both);
//     TuiHelpers::ReadEnum(table, "depthTest", props.depthTest, CompareOp::Never, CompareOp::Always);
//     TuiHelpers::ReadEnum(table, "depthWrite", props.depthWrite, DepthWrite::Auto, DepthWrite::Disabled);

//     TuiHelpers::ReadBool(table, "alphaClipping", props.alphaClipping);
//     TuiHelpers::ReadFloat(table, "alphaClippingThreshold", props.alphaClippingThreshold);
// }

using exo::MeshData;
using Vertex = exo::MeshData::Vertex;
using Triangle = exo::MeshData::Triangle;

bool ModelAsset::loadObj() {
    std::string warn, err;
    
    tinyobj::ObjReader reader{};
    tinyobj::ObjReaderConfig config{};
    config.triangulate = true;

    if(!reader.ParseFromString(Data().data(), "", config))
    {
        Console::errorf("Failed to load obj: {}", reader.Error());
        return false;
    }
    const tinyobj::attrib_t& attrib = reader.GetAttrib();
    std::vector<tinyobj::shape_t> shapes = reader.GetShapes();
    std::vector<tinyobj::material_t> materials = reader.GetMaterials(); // TODO: Handle materials


    // Process each shape
    meshes.resize(shapes.size());
    for (int i = 0; i < shapes.size(); i++) {
        const tinyobj::shape_t& shape = shapes[i];
        std::filesystem::path name = std::filesystem::path{Path()}.stem();
        std::string meshName;
        if(shapes.size() > 1)
            meshName = std::format("{}_{}", name.string(), i);
        else
            meshName = name.string();
        meshes[i] = Mesh::LoadObjShape(shape, attrib, meshName);
    }

    return true;
}

void ModelAsset::Load() {
    m_status = exo::AssetStatus::Loading;
    if(!loadFile()) {
        m_status = exo::AssetStatus::Invalid;
        unloadFile();
        return;
    }

    // TODO: Mesh config (scale, axis swap, winding order, etc.)
    if(MetadataString().length() > 0)
    {
        std::string dataString = std::string(MetadataString());
        tui::table table = tui::toTable(TuiRef::loadString(dataString, "loadString"));
        // Load model properties
        // if(table)
        // {
        //     texture->properties.SetFromTui(table);
        //     parseSprites(table, sprites, texture);
        // }
    }
    
    FileType type = FileUtil::IdentifyFileType(Path(), Data());
    bool loadResult = false;
    switch(type)
    {
    case FileType::Obj:
        loadResult = loadObj();
        break;
    case FileType::Fbx:
        // TODO: FBX support
    default:
        invalidate(std::format("Unsupported model format {}", Path()));
        return;
    }

    if(!loadResult)
    {
        invalidate();
        unloadFile();
        return;
    }


    m_status = exo::AssetStatus::Ready;
    unloadFile();
}

void ModelAsset::Unload() {
    // graphicsModule->DeregisterShader(this);
    // unloadFile();
    meshes.clear();
    m_status = exo::AssetStatus::Unloaded;
}

}; // namespace exo