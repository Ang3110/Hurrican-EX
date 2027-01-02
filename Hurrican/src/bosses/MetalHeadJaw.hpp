#pragma once

#include <algorithm>
#include <cmath>

// The jaw cycles independently of the enemy's movement and collision states.
class MetalHeadJaw {
  public:
    enum class Phase { Opening, Firing, Closing };
    Phase phase() const { return state; }

    void reset() {
        state = Phase::Opening;
        angle = 0.0f;
    }

    bool open(float step) {
        angle = std::min(fullyOpen, angle + step);
        if (angle < fullyOpen) return false;
        state = Phase::Firing;
        return true;
    }

    void finishVolley() { state = Phase::Closing; }

    bool close(float step) {
        angle = std::max(0.0f, angle - step);
        if (angle > 0.0f) return false;
        reset();
        return true;
    }

    float amount() const { return (std::sin)(angle); }

  private:
    static constexpr float fullyOpen = 1.57079632679f;
    float angle = 0.0f;
    Phase state = Phase::Opening;
};
