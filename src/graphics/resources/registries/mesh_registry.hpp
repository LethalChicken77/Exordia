#pragma once
#include "registry.hpp"
#include "graphics/resources/graphics_mesh.hpp"

namespace graphics
{
    
class MeshRegistry : public GraphicsRegistry<GraphicsMesh, MeshHandle>
{
public:
    MeshHandle Register(exo::MeshData &meshData);
    bool Update(exo::MeshData &meshData);
    using GraphicsRegistry<GraphicsMesh, MeshHandle>::Deregister;
    inline bool Deregister(exo::MeshData &meshData)
    {
        return Deregister(meshData.graphicsHandle);
    }
};

} // namespace graphics