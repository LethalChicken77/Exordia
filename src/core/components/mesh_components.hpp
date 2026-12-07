#include "core/resources/mesh.hpp"
#include "engine_types.hpp"

namespace exo
{
struct MeshRenderer
{
    MeshData mesh;
    id_t materialID{};
    // graphics::Material* material;
    // Cast shadows

};

struct MeshCollider
{
    MeshData mesh;
    // Physics material
    // Convex hull generation
};

} // namespace exo