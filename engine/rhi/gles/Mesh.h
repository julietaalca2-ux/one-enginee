#pragma once
#include <cstdint>
#include <vector>

#include "rhi/Vertex.h"
#include "rhi/gles/GLES.h"

namespace nx {

class Mesh {
public:
    bool create(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices);
    void draw() const;
    void destroy();

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;
    GLsizei indexCount_ = 0;
};

}  // namespace nx
