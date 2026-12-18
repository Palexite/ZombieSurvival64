#pragma once

#include "utility/math.h"

namespace UI {
    class Panel {
    public:

        quadrant bounds = {0, 0, 0, 0};
        Panel(quadrant quad);
        virtual ~Panel() = default;

        virtual void draw(float deltaTime);
        virtual void update(float deltaTime);

    };
}