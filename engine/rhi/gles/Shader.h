#pragma once
#include "core/Math.h"
#include "rhi/gles/GLES.h"

namespace nx {

class Shader {
public:
    bool create(const char* vertexSource, const char* fragmentSource);
    void destroy();
    void use() const;

    void setMat4(const char* name, const Mat4& value) const;
    void setVec3(const char* name, const Vec3& value) const;
    void setInt(const char* name, int value) const;

private:
    GLint uniformLocation(const char* name) const;
    GLuint program_ = 0;
};

}  // namespace nx
