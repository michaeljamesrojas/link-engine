#pragma once

#include <vector>
#include <memory>
#include "../GameObject.h"
#include "../../rendering/Renderer.h"
#include "../components/TransformComponent.h"
#include "../components/BoxRendererComponent.h"

// RenderSystem — an external law that acts on atoms through their
// observable characteristics. Components don't know this system exists.
// It finds GameObjects with BoxRendererComponent + TransformComponent
// and draws them.
class RenderSystem {
public:
    static void Render(const std::vector<std::unique_ptr<GameObject>>& gameObjects)
    {
        for (auto& obj : gameObjects)
        {
            auto* boxRenderer = obj->GetComponent<BoxRendererComponent>();
            if (!boxRenderer)
                continue;

            TransformComponent* transform = obj->GetTransform();

            Renderer::SetDrawColor(
                boxRenderer->color.r,
                boxRenderer->color.g,
                boxRenderer->color.b,
                boxRenderer->color.a
            );
            Renderer::DrawRect(
                static_cast<int>(transform->position.x),
                static_cast<int>(transform->position.y),
                boxRenderer->width,
                boxRenderer->height
            );
        }
    }
};
