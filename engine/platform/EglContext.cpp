#include "platform/EglContext.h"

#include <EGL/eglext.h>

#include "core/Log.h"

#ifndef EGL_OPENGL_ES3_BIT
#define EGL_OPENGL_ES3_BIT 0x00000040
#endif

namespace nx {

bool EglContext::init(ANativeWindow* window) {
    display_ = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display_ == EGL_NO_DISPLAY) {
        NX_LOGE("eglGetDisplay fallo");
        return false;
    }
    if (!eglInitialize(display_, nullptr, nullptr)) {
        NX_LOGE("eglInitialize fallo");
        display_ = EGL_NO_DISPLAY;
        return false;
    }

    // Se intenta primero con MSAA 4x y, si no hay configuracion, sin MSAA.
    EGLConfig config = nullptr;
    const int sampleOptions[2] = {4, 0};
    for (int samples : sampleOptions) {
        const EGLint attribs[] = {
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_RED_SIZE, 8,
            EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8,
            EGL_DEPTH_SIZE, 24,
            EGL_SAMPLE_BUFFERS, samples > 0 ? 1 : 0,
            EGL_SAMPLES, samples,
            EGL_NONE};
        EGLint numConfigs = 0;
        if (eglChooseConfig(display_, attribs, &config, 1, &numConfigs) && numConfigs > 0) {
            NX_LOGI("Configuracion EGL elegida con MSAA x%d", samples);
            break;
        }
        config = nullptr;
    }
    if (config == nullptr) {
        NX_LOGE("No hay configuracion EGL compatible con OpenGL ES 3");
        shutdown();
        return false;
    }

    EGLint format = 0;
    eglGetConfigAttrib(display_, config, EGL_NATIVE_VISUAL_ID, &format);
    ANativeWindow_setBuffersGeometry(window, 0, 0, format);

    surface_ = eglCreateWindowSurface(display_, config, window, nullptr);
    if (surface_ == EGL_NO_SURFACE) {
        NX_LOGE("eglCreateWindowSurface fallo (0x%x)", eglGetError());
        shutdown();
        return false;
    }

    const EGLint contextAttribs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    context_ = eglCreateContext(display_, config, EGL_NO_CONTEXT, contextAttribs);
    if (context_ == EGL_NO_CONTEXT) {
        NX_LOGE("eglCreateContext fallo (0x%x)", eglGetError());
        shutdown();
        return false;
    }

    if (!eglMakeCurrent(display_, surface_, surface_, context_)) {
        NX_LOGE("eglMakeCurrent fallo (0x%x)", eglGetError());
        shutdown();
        return false;
    }

    eglSwapInterval(display_, 1);  // VSync
    updateSize();
    return true;
}

void EglContext::shutdown() {
    if (display_ != EGL_NO_DISPLAY) {
        eglMakeCurrent(display_, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (context_ != EGL_NO_CONTEXT) eglDestroyContext(display_, context_);
        if (surface_ != EGL_NO_SURFACE) eglDestroySurface(display_, surface_);
        eglTerminate(display_);
    }
    display_ = EGL_NO_DISPLAY;
    surface_ = EGL_NO_SURFACE;
    context_ = EGL_NO_CONTEXT;
    width_ = height_ = 0;
}

bool EglContext::swap() {
    if (display_ == EGL_NO_DISPLAY || surface_ == EGL_NO_SURFACE) return false;
    return eglSwapBuffers(display_, surface_) == EGL_TRUE;
}

bool EglContext::updateSize() {
    if (display_ == EGL_NO_DISPLAY || surface_ == EGL_NO_SURFACE) return false;
    EGLint w = 0, h = 0;
    eglQuerySurface(display_, surface_, EGL_WIDTH, &w);
    eglQuerySurface(display_, surface_, EGL_HEIGHT, &h);
    if (w == width_ && h == height_) return false;
    width_ = w;
    height_ = h;
    return true;
}

}  // namespace nx
