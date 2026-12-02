#include "platform/TouchInput.h"

#include <cmath>

namespace nx {

void TouchInput::setBaseline(const AInputEvent* event, int count) {
    lastX_ = AMotionEvent_getX(event, 0);
    lastY_ = AMotionEvent_getY(event, 0);
    if (count >= 2) {
        const float ddx = AMotionEvent_getX(event, 1) - lastX_;
        const float ddy = AMotionEvent_getY(event, 1) - lastY_;
        lastDist_ = std::sqrt(ddx * ddx + ddy * ddy);
    }
    lastCount_ = count;
}

bool TouchInput::onEvent(const AInputEvent* event) {
    if (AInputEvent_getType(event) != AINPUT_EVENT_TYPE_MOTION) return false;

    const int32_t action = AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_MASK;
    const int count = static_cast<int>(AMotionEvent_getPointerCount(event));

    switch (action) {
        case AMOTION_EVENT_ACTION_UP:
        case AMOTION_EVENT_ACTION_CANCEL:
        case AMOTION_EVENT_ACTION_POINTER_UP:
            lastCount_ = 0;  // el siguiente MOVE recalcula la base sin saltos
            return true;

        case AMOTION_EVENT_ACTION_DOWN:
        case AMOTION_EVENT_ACTION_POINTER_DOWN:
            setBaseline(event, count);
            return true;

        case AMOTION_EVENT_ACTION_MOVE:
            if (count != lastCount_) {
                setBaseline(event, count);
                return true;
            }
            if (count == 1) {
                const float x = AMotionEvent_getX(event, 0);
                const float y = AMotionEvent_getY(event, 0);
                dx_ += x - lastX_;
                dy_ += y - lastY_;
                lastX_ = x;
                lastY_ = y;
            } else if (count >= 2) {
                const float ddx = AMotionEvent_getX(event, 1) - AMotionEvent_getX(event, 0);
                const float ddy = AMotionEvent_getY(event, 1) - AMotionEvent_getY(event, 0);
                const float dist = std::sqrt(ddx * ddx + ddy * ddy);
                pinch_ += dist - lastDist_;
                lastDist_ = dist;
            }
            return true;

        default:
            return false;
    }
}

void TouchInput::consume(float& dx, float& dy, float& pinch) {
    dx = dx_;
    dy = dy_;
    pinch = pinch_;
    dx_ = dy_ = pinch_ = 0.0f;
}

}  // namespace nx
