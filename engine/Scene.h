#pragma once

#include <vector>
#include <memory>
#include "GameObject.h"
#include "systems/RenderSystem.h"
#include "systems/MovementSystem.h"

class Scene {
public:
    virtual ~Scene() = default;
    virtual void OnEnter() {}
    virtual void OnExit() {}

    void Update(float deltaTime) {
        for (auto it = m_GameObjects.begin(); it != m_GameObjects.end(); ) {
            if ((*it)->IsDead()) {
                it = m_GameObjects.erase(it);
            } else {
                ++it;
            }
        }
        MovementSystem::Update(m_GameObjects, deltaTime);
        OnUpdate(deltaTime);
    }

    void Render() {
        RenderSystem::Render(m_GameObjects);
        OnRender();
    }

    void AddGameObject(std::unique_ptr<GameObject> obj) {
        m_GameObjects.push_back(std::move(obj));
    }

    const std::vector<std::unique_ptr<GameObject>>& GetGameObjects() const {
        return m_GameObjects;
    }

    void RemoveGameObject(GameObject* obj) {
        for (auto it = m_GameObjects.begin(); it != m_GameObjects.end(); ++it) {
            if (it->get() == obj) {
                m_GameObjects.erase(it);
                return;
            }
        }
    }

protected:
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}

    std::vector<std::unique_ptr<GameObject>> m_GameObjects;
};
