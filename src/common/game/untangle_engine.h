#pragma once

namespace common::game {

class UntangleEngine {
public:
    void tick(double dt) {
        elapsed_seconds_ += dt;
    }

private:
    double elapsed_seconds_{0.0};
};

}  // namespace common::game
