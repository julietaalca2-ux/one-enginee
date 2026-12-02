#include "Engine.h"

// Punto de entrada que llama android_native_app_glue.
extern "C" void android_main(android_app* app) {
    nx::Engine engine(app);
    engine.run();
}
