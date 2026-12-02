#pragma once
#include <cstdint>
#include <vector>

#include "rhi/Vertex.h"

namespace nx {
namespace primitives {

// Cubo de lado 1 centrado en el origen.
void cube(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices);

// Esfera de radio 'radius' centrada en el origen.
void sphere(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices,
            float radius, int stacks, int slices);

// Plano horizontal (y = 0) de lado 2*half; la textura se repite 'uvRepeat' veces.
void plane(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices,
           float half, float uvRepeat);

}  // namespace primitives
}  // namespace nx
