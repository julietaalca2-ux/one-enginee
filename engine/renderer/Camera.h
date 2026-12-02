#pragma once
#include <algorithm>
#include <cmath>

#include "core/Math.h"

namespace nx {

// Camara orbital: gira alrededor de un punto y se acerca/aleja con pellizco.
class Camera {
public:
    void orbit(float dxPixels, float dyPixels) {
        yaw_ -= dxPixels * 0.006f;
        pitch_ += dyPixels * 0.006f;
        pitch_ = std::clamp(pitch_, 0.05f, 1.45f);
    }

    // pinchPixels > 0: dedos separandose (acercar). < 0: juntandose (alejar).
    void zoom(float pinchPixels) {
        distance_ *= std::exp(-pinchPixels * 0.004f);
        distance_ = std::clamp(distance_, 2.0f, 30.0f);
    }

    Vec3 position() const {
        const float cp = std::cos(pitch_);
        return target_ + Vec3(cp * std::sin(yaw_), std::sin(pitch_), cp * std::cos(yaw_)) * distance_;
    }

    Mat4 view() const { return Mat4::lookAt(position(), target_, Vec3(0.0f, 1.0f, 0.0f)); }

    Mat4 projection(float aspect) const {
        return Mat4::perspective(60.0f * kPi / 180.0f, aspect, 0.1f, 200.0f);
    }

private:
    Vec3 target_ = Vec3(0.0f, 0.5f, 0.0f);
    float yaw_ = 0.6f;
    float pitch_ = 0.45f;
    float distance_ = 6.0f;
};

}  // namespace nx
