#pragma once
#include <android_native_app_glue.h>

#include "platform/EglContext.h"
#include "platform/TouchInput.h"
#include "renderer/Camera.h"
#include "renderer/Renderer.h"

namespace nx {

// Bucle principal de NEXUS: ciclo de vida de Android, entrada y dibujado.
class Engine {
public:
    explicit Engine(android_app* app);
    void run();

private:
    static void onAppCmd(android_app* app, int32_t cmd);
    static int32_t onInputEvent(android_app* app, AInputEvent* event);

    void handleCmd(int32_t cmd);
    bool initGraphics();
    void shutdownGraphics();
    void frame();
    bool active() const { return graphicsReady_ && resumed_; }

    android_app* app_;
    EglContext egl_;
    Renderer renderer_;
    Camera camera_;
    TouchInput touch_;

    bool graphicsReady_ = false;
    bool resumed_ = false;
    double startTime_ = 0.0;
    double fpsTimer_ = 0.0;
    int fpsFrames_ = 0;
};

}  // namespace nx
