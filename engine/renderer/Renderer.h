#pragma once

#include "renderer/Camera.h"
#include "rhi/gles/Mesh.h"
#include "rhi/gles/Shader.h"
#include "rhi/gles/Texture.h"

namespace nx {

class Renderer {
public:
    bool init();      // requiere un contexto GLES 3 activo
    void shutdown();  // liberar recursos GPU antes de destruir el contexto
    void resize(int width, int height);
    void render(const Camera& camera, float timeSeconds);

private:
    Shader shader_;
    Mesh cube_, sphere_, plane_;
    Texture texCube_, texSphere_, texGround_;
    int width_ = 1;
    int height_ = 1;
};

}  // namespace nx
