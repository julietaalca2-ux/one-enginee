#pragma once
#include <cstdint>

#include "rhi/gles/GLES.h"

namespace nx {

class Texture {
public:
    // Sube una imagen RGBA8 (w*h*4 bytes) y genera mipmaps.
    bool createRGBA(int width, int height, const uint8_t* rgba);

    // Textura procedural de cuadros con borde oscurecido (no necesita archivos).
    bool createChecker(int size, int cells, const uint8_t colorA[3], const uint8_t colorB[3]);

    void bind(unsigned unit) const;
    void destroy();

private:
    GLuint id_ = 0;
};

}  // namespace nx
