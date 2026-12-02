#pragma once

namespace nx {

// Formato de vertice comun del motor: posicion, normal, UV.
struct Vertex {
    float px, py, pz;
    float nx, ny, nz;
    float u, v;
};

}  // namespace nx
