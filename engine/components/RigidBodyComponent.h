#pragma once

#include "../Component.h"
#include "../GameObject.h"
#include "../Math.h"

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

    void Update(float deltaTime) override
    {
        TransformComponent* transform = GetOwner()->GetTransform();
        transform->position += velocity * deltaTime;
    }
};
