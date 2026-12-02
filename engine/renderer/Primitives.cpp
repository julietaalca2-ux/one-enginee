#include "renderer/Primitives.h"

#include <cmath>

#include "core/Math.h"

namespace nx {
namespace primitives {

namespace {

struct Face {
    Vec3 n;  // normal
    Vec3 u;  // eje horizontal de la cara
    Vec3 v;  // eje vertical de la cara (cross(u, v) == n)
};

void addQuad(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices,
             Vec3 center, Vec3 u, Vec3 v, Vec3 n, float uvScale) {
    const uint32_t base = static_cast<uint32_t>(vertices.size());
    const float sx[4] = {-1.0f, 1.0f, 1.0f, -1.0f};
    const float sy[4] = {-1.0f, -1.0f, 1.0f, 1.0f};
    const float tu[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    const float tv[4] = {0.0f, 0.0f, 1.0f, 1.0f};

    for (int i = 0; i < 4; ++i) {
        Vec3 p = center + u * sx[i] + v * sy[i];
        vertices.push_back({p.x, p.y, p.z, n.x, n.y, n.z, tu[i] * uvScale, tv[i] * uvScale});
    }
    indices.insert(indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
}

}  // namespace

void cube(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices) {
    const Face faces[6] = {
        {Vec3(0, 0, 1), Vec3(1, 0, 0), Vec3(0, 1, 0)},
        {Vec3(0, 0, -1), Vec3(-1, 0, 0), Vec3(0, 1, 0)},
        {Vec3(1, 0, 0), Vec3(0, 0, -1), Vec3(0, 1, 0)},
        {Vec3(-1, 0, 0), Vec3(0, 0, 1), Vec3(0, 1, 0)},
        {Vec3(0, 1, 0), Vec3(1, 0, 0), Vec3(0, 0, -1)},
        {Vec3(0, -1, 0), Vec3(1, 0, 0), Vec3(0, 0, 1)},
    };
    for (const Face& f : faces) {
        addQuad(vertices, indices, f.n * 0.5f, f.u * 0.5f, f.v * 0.5f, f.n, 1.0f);
    }
}

void sphere(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices,
            float radius, int stacks, int slices) {
    for (int i = 0; i <= stacks; ++i) {
        const float theta = kPi * static_cast<float>(i) / static_cast<float>(stacks);
        for (int j = 0; j <= slices; ++j) {
            const float phi = 2.0f * kPi * static_cast<float>(j) / static_cast<float>(slices);
            const Vec3 n(std::sin(theta) * std::cos(phi), std::cos(theta), std::sin(theta) * std::sin(phi));
            const Vec3 p = n * radius;
            vertices.push_back({p.x, p.y, p.z, n.x, n.y, n.z,
                                static_cast<float>(j) / static_cast<float>(slices) * 2.0f,
                                static_cast<float>(i) / static_cast<float>(stacks)});
        }
    }
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < slices; ++j) {
            const uint32_t a = static_cast<uint32_t>(i * (slices + 1) + j);
            const uint32_t b = a + static_cast<uint32_t>(slices + 1);
            indices.insert(indices.end(), {a, a + 1, b, a + 1, b + 1, b});
        }
    }
}

void plane(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices,
           float half, float uvRepeat) {
    // Mismo orden que la cara +Y del cubo: u = +X, v = -Z.
    addQuad(vertices, indices, Vec3(0, 0, 0), Vec3(half, 0, 0), Vec3(0, 0, -half),
            Vec3(0, 1, 0), uvRepeat);
}

}  // namespace primitives
}  // namespace nx
