#include "core/resources/mesh.hpp"

namespace editor
{
    class Gizmos
    {
        public:
            // Visuals for transformation gizmos
            static std::unique_ptr<exo::MeshData> createMoveHandleMesh();
            static std::unique_ptr<exo::MeshData> createScaleHandleMesh();
            static std::unique_ptr<exo::MeshData> createRotateHandleMesh();
            static std::unique_ptr<exo::MeshData> createUniformHandleMesh();
            static std::unique_ptr<exo::MeshData> createPlanarHandleMesh(); // Uniform planar transformation
            static std::unique_ptr<exo::MeshData> createRotateHandleOccluder(); // Sphere to hide back side of rotate handles
            
            // Hitboxes for handles, bigger than the visuals
            static std::unique_ptr<exo::MeshData> createBarHandleHitbox(); // Shared between move and scale handles
            static std::unique_ptr<exo::MeshData> createUniformHandleHitbox();
            static std::unique_ptr<exo::MeshData> createPlanarHandleHitbox();
            static std::unique_ptr<exo::MeshData> createRotateHandleHitbox();

    };
} // namespace editor