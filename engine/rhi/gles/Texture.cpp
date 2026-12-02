#include "rhi/gles/Texture.h"

#include <vector>

namespace nx {

bool Texture::createRGBA(int width, int height, const uint8_t* rgba) {
    destroy();
    if (width <= 0 || height <= 0 || rgba == nullptr) return false;

    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, rgba);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    return true;
}

bool Texture::createChecker(int size, int cells, const uint8_t colorA[3], const uint8_t colorB[3]) {
    if (size <= 0 || cells <= 0) return false;

    const int cellSize = size / cells;
    const int border = 3;
    std::vector<uint8_t> pixels(static_cast<size_t>(size) * size * 4);

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const int cx = x / cellSize;
            const int cy = y / cellSize;
            const uint8_t* base = ((cx + cy) & 1) ? colorA : colorB;

            const int lx = x % cellSize;
            const int ly = y % cellSize;
            const bool onEdge = lx < border || ly < border ||
                                lx >= cellSize - border || ly >= cellSize - border;
            const float shade = onEdge ? 0.65f : 1.0f;

            uint8_t* p = &pixels[(static_cast<size_t>(y) * size + x) * 4];
            p[0] = static_cast<uint8_t>(base[0] * shade);
            p[1] = static_cast<uint8_t>(base[1] * shade);
            p[2] = static_cast<uint8_t>(base[2] * shade);
            p[3] = 255;
        }
    }
    return createRGBA(size, size, pixels.data());
}

void Texture::bind(unsigned unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}

void Texture::destroy() {
    if (id_ != 0) {
        glDeleteTextures(1, &id_);
        id_ = 0;
    }
}

}  // namespace nx
