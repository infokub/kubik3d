#include "Mesh.h"

namespace Kubik::LowLevel::Graphics
{
    void Mesh::CalculateNormals()
    {
        for (Vertex& vertex : vertices)
            vertex.normal = Maths::Vector3::zero();

        // Accumulation de la normale de chaque face sur ses 3 sommets.
        // Avec un maillage où les faces ne partagent pas leurs sommets
        // (chaque face a ses propres indices), la moyenne se réduit à la
        // normale de la face : le résultat est un ombrage plat. Avec des
        // sommets partagés entre faces, le résultat est un ombrage lissé.
        for (size_t i = 0; i + 2 < triangles.size(); i += 3)
        {
            const uint32_t i0 = triangles[i];
            const uint32_t i1 = triangles[i + 1];
            const uint32_t i2 = triangles[i + 2];

            const Maths::Vector3& v0 = vertices[i0].position;
            const Maths::Vector3& v1 = vertices[i1].position;
            const Maths::Vector3& v2 = vertices[i2].position;

            const Maths::Vector3 faceNormal =
                Maths::Vector3::cross(v1 - v0, v2 - v0);

            vertices[i0].normal += faceNormal;
            vertices[i1].normal += faceNormal;
            vertices[i2].normal += faceNormal;
        }

        for (Vertex& vertex : vertices)
            vertex.normal = vertex.normal.normalized();
    }
}