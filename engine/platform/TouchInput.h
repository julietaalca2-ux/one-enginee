#pragma once
#include <android/input.h>

namespace nx {

// Traduce eventos tactiles a: arrastre de un dedo (dx, dy) y pellizco de dos dedos.
class TouchInput {
public:
    // Devuelve true si el evento fue consumido.
    bool onEvent(const AInputEvent* event);

    // Entrega y reinicia lo acumulado desde la ultima llamada.
    void consume(float& dx, float& dy, float& pinch);

private:
    void setBaseline(const AInputEvent* event, int count);

    float dx_ = 0.0f;
    float dy_ = 0.0f;
    float pinch_ = 0.0f;
    float lastX_ = 0.0f;
    float lastY_ = 0.0f;
    float lastDist_ = 0.0f;
    int lastCount_ = 0;
};

}  // namespace nx
