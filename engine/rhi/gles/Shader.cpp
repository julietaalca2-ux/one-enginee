#include "rhi/gles/Shader.h"
#include "core/Log.h"

namespace nx {

static GLuint compileStage(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024] = {0};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        NX_LOGE("Error compilando shader (%s): %s",
                type == GL_VERTEX_SHADER ? "vertex" : "fragment", log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::create(const char* vertexSource, const char* fragmentSource) {
    destroy();

    GLuint vs = compileStage(GL_VERTEX_SHADER, vertexSource);
    GLuint fs = compileStage(GL_FRAGMENT_SHADER, fragmentSource);
    if (vs == 0 || fs == 0) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return false;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024] = {0};
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        NX_LOGE("Error enlazando programa: %s", log);
        glDeleteProgram(program);
        return false;
    }

    program_ = program;
    return true;
}

void Shader::destroy() {
    if (program_ != 0) {
        glDeleteProgram(program_);
        program_ = 0;
    }
}

void Shader::use() const { glUseProgram(program_); }

GLint Shader::uniformLocation(const char* name) const {
    return glGetUniformLocation(program_, name);
}

void Shader::setMat4(const char* name, const Mat4& value) const {
    glUniformMatrix4fv(uniformLocation(name), 1, GL_FALSE, value.m);
}

void Shader::setVec3(const char* name, const Vec3& value) const {
    glUniform3f(uniformLocation(name), value.x, value.y, value.z);
}

void Shader::setInt(const char* name, int value) const {
    glUniform1i(uniformLocation(name), value);
}

}  // namespace nx
