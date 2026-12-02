#pragma once
#include <EGL/egl.h>
#include <android/native_window.h>

namespace nx {

// Crea y administra el contexto EGL (OpenGL ES 3) sobre la ventana de Android.
class EglContext {
public:
    bool init(ANativeWindow* window);
    void shutdown();
    bool swap();         // false si fallo el intercambio de buffers
    bool updateSize();   // true si el tamano de la superficie cambio

    bool valid() const { return display_ != EGL_NO_DISPLAY; }
    int width() const { return width_; }
    int height() const { return height_; }

private:
    EGLDisplay display_ = EGL_NO_DISPLAY;
    EGLSurface surface_ = EGL_NO_SURFACE;
    EGLContext context_ = EGL_NO_CONTEXT;
    int width_ = 0;
    int height_ = 0;
};

}  // namespace nx
