#pragma once

#include "../Component.h"
#include "../../shared/Math.h"

class TransformComponent : public Component {
public:
    Vector2 position;
    Vector2 scale;
    float rotation;

    TransformComponent()
        : position(0.0f, 0.0f)
        , scale(1.0f, 1.0f)
        , rotation(0.0f)
    {}

    TransformComponent(float x, float y)
        : position(x, y)
        , scale(1.0f, 1.0f)
        , rotation(0.0f)
    {}

    TransformComponent(const Vector2& pos)
        : position(pos)
        , scale(1.0f, 1.0f)
        , rotation(0.0f)
    {}
};
