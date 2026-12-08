#include "pourAnimation.hpp"

namespace puzzletecore {

void PourAnimation::start(int from,
                         int to,
                         int amount,
                         Color color,
                         const Bottle& sourceBefore,
                         const Bottle& destinationBefore,
                         float duration) {
    from_ = from;
    to_ = to;
    amount_ = amount;
    color_ = color;
    sourceBefore_ = sourceBefore;
    destinationBefore_ = destinationBefore;
    duration_ = duration > 0.0f ? duration : 0.18f;
    elapsed_ = 0.0f;
    active_ = true;
}

void PourAnimation::update(float deltaTime) {
    if (!active_) {
        return;
    }
    elapsed_ += deltaTime;
    if (elapsed_ >= duration_) {
        elapsed_ = duration_;
        active_ = false;
    }
}

void PourAnimation::reset() {
    active_ = false;
    from_ = -1;
    to_ = -1;
    amount_ = 0;
    elapsed_ = 0.0f;
}

bool PourAnimation::active() const {
    return active_;
}

float PourAnimation::progress() const {
    if (!active_) {
        return 1.0f;
    }
    const float denominator = duration_ > 0.0f ? duration_ : 1.0f;
    return elapsed_ / denominator;
}

int PourAnimation::from() const {
    return from_;
}

int PourAnimation::to() const {
    return to_;
}

int PourAnimation::amount() const {
    return amount_;
}

int PourAnimation::moved() const {
    const int total = static_cast<int>(amount_ * progress());
    return total;
}

Color PourAnimation::color() const {
    return color_;
}

const Bottle& PourAnimation::sourceBefore() const {
    return sourceBefore_;
}

const Bottle& PourAnimation::destinationBefore() const {
    return destinationBefore_;
}

} // namespace puzzletecore