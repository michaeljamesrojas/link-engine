#pragma once

#include <SDL.h>
#include "../Component.h"
#include "../GameObject.h"
#include "../Renderer.h"
#include "TransformComponent.h"

class BoxRendererComponent : public Component {
public:
    int width;
    int height;
    SDL_Color color;

    BoxRendererComponent(int w, int h, SDL_Color col)
        : width(w)
        , height(h)
        , color(col)
    {}

    void Render() override
    {
        TransformComponent* transform = GetOwner()->GetComponent<TransformComponent>();
        if (!transform) return;

        Renderer::SetDrawColor(color.r, color.g, color.b, color.a);
        Renderer::DrawRect(
            static_cast<int>(transform->position.x),
            static_cast<int>(transform->position.y),
            width,
            height
        );
    }
};
