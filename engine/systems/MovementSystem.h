#pragma once

#include <vector>
#include <memory>
#include "../GameObject.h"
#include "../components/TransformComponent.h"
#include "../components/RigidBodyComponent.h"

// MovementSystem — an external law that acts on atoms through their
// observable characteristics. Components don't know this system exists.
// It finds GameObjects with RigidBodyComponent + TransformComponent
// and applies velocity to position.
class MovementSystem {
public:
    static void Update(const std::vector<std::unique_ptr<GameObject>>& gameObjects, float deltaTime)
    {
        for (auto& obj : gameObjects)
        {
            auto* rigidBody = obj->GetComponent<RigidBodyComponent>();
            if (!rigidBody)
                continue;

            TransformComponent* transform = obj->GetTransform();
            transform->position += rigidBody->velocity * deltaTime;
        }
    }
};
