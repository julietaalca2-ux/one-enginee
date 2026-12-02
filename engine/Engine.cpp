#include "Engine.h"

#include <time.h>

#include "core/Log.h"

namespace nx {

static double nowSeconds() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<double>(ts.tv_sec) + static_cast<double>(ts.tv_nsec) * 1e-9;
}

Engine::Engine(android_app* app) : app_(app) {
    app_->userData = this;
    app_->onAppCmd = &Engine::onAppCmd;
    app_->onInputEvent = &Engine::onInputEvent;
    startTime_ = nowSeconds();
    fpsTimer_ = startTime_;
}

void Engine::onAppCmd(android_app* app, int32_t cmd) {
    static_cast<Engine*>(app->userData)->handleCmd(cmd);
}

int32_t Engine::onInputEvent(android_app* app, AInputEvent* event) {
    return static_cast<Engine*>(app->userData)->touch_.onEvent(event) ? 1 : 0;
}

void Engine::handleCmd(int32_t cmd) {
    switch (cmd) {
        case APP_CMD_INIT_WINDOW:
            if (app_->window != nullptr) initGraphics();
            break;
        case APP_CMD_TERM_WINDOW:
            shutdownGraphics();
            break;
        case APP_CMD_RESUME:
            resumed_ = true;
            break;
        case APP_CMD_PAUSE:
            resumed_ = false;
            break;
        default:
            break;
    }
}

bool Engine::initGraphics() {
    if (!egl_.init(app_->window)) return false;
    if (!renderer_.init()) {
        renderer_.shutdown();
        egl_.shutdown();
        return false;
    }
    renderer_.resize(egl_.width(), egl_.height());
    graphicsReady_ = true;
    NX_LOGI("NEXUS ENGINE v0.1 listo (%dx%d)", egl_.width(), egl_.height());
    return true;
}

void Engine::shutdownGraphics() {
    if (!graphicsReady_ && !egl_.valid()) return;
    if (graphicsReady_) renderer_.shutdown();  // el contexto aun esta activo
    egl_.shutdown();
    graphicsReady_ = false;
}

void Engine::frame() {
    if (egl_.updateSize()) renderer_.resize(egl_.width(), egl_.height());

    float dx = 0.0f, dy = 0.0f, pinch = 0.0f;
    touch_.consume(dx, dy, pinch);
    camera_.orbit(dx, dy);
    camera_.zoom(pinch);

    const double now = nowSeconds();
    renderer_.render(camera_, static_cast<float>(now - startTime_));
    egl_.swap();

    ++fpsFrames_;
    if (now - fpsTimer_ >= 2.0) {
        NX_LOGI("FPS: %.1f", fpsFrames_ / (now - fpsTimer_));
        fpsFrames_ = 0;
        fpsTimer_ = now;
    }
}

void Engine::run() {
    while (!app_->destroyRequested) {
        int events = 0;
        android_poll_source* source = nullptr;

        // Activo: no bloquea (dibuja sin parar). Inactivo: duerme hasta un evento.
        int timeout = active() ? 0 : -1;
        while (ALooper_pollOnce(timeout, nullptr, &events, reinterpret_cast<void**>(&source)) >= 0) {
            if (source != nullptr) source->process(app_, source);
            if (app_->destroyRequested) break;
            timeout = active() ? 0 : -1;
        }
        if (app_->destroyRequested) break;

        if (active()) frame();
    }
    shutdownGraphics();
}

}  // namespace nx
