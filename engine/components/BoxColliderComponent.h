#pragma once

#include "../Component.h"
#include "../GameObject.h"
#include "../Math.h"

class BoxColliderComponent : public Component {
public:
    int width;
    int height;

    BoxColliderComponent(int w, int h)
        : width(w)
        , height(h)
    {}

    FRect GetRect() const
    {
        TransformComponent* transform = GetOwner()->GetTransform();
        return {
            transform->position.x,
            transform->position.y,
            static_cast<float>(width),
            static_cast<float>(height)
        };
    }
};
