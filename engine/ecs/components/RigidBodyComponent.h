#pragma once

#include "../Component.h"
#include "../../shared/Math.h"

class RigidBodyComponent : public Component {
public:
    Vector2 velocity;

    RigidBodyComponent()
        : velocity(0.0f, 0.0f)
    {}

    RigidBodyComponent(float vx, float vy)
        : velocity(vx, vy)
    {}

    RigidBodyComponent(const Vector2& vel)
        : velocity(vel)
    {}
};
