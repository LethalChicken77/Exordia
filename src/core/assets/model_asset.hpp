#pragma once
#include "core/asset.hpp"
#include "core/resources/mesh.hpp"

namespace exo
{
class ModelAsset : public Asset
{
public:
    static constexpr const std::string_view assetTypeName = "Model Asset";

    void Load() override;
    void Unload() override;

    Mesh GetMesh(int i = 0) const 
    {
        if(i >= meshes.size() || i < 0)
            return {};
        return meshes[i]; 
    }

private:
    std::vector<Mesh> meshes{};

    bool loadObj();

    friend class AssetManager;
};
using Model = Ref<ModelAsset>;

} // namespace exo