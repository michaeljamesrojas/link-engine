#pragma once

#include <vector>
#include <memory>
#include <algorithm>
#include "GameObject.h"
#include "systems/RenderSystem.h"
#include "systems/MovementSystem.h"

class Scene {
public:
    virtual ~Scene() = default;
    virtual void OnEnter() {}
    virtual void OnExit() {}

    void Update(float deltaTime) {
        RemoveDeadObjects();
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
        auto it = std::find_if(m_GameObjects.begin(), m_GameObjects.end(),
            [obj](const std::unique_ptr<GameObject>& go) { return go.get() == obj; });
        if (it != m_GameObjects.end())
            m_GameObjects.erase(it);
    }

    void Clear() {
        m_GameObjects.clear();
    }

protected:
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}

    std::vector<std::unique_ptr<GameObject>> m_GameObjects;

private:
    void RemoveDeadObjects() {
        m_GameObjects.erase(
            std::remove_if(m_GameObjects.begin(), m_GameObjects.end(),
                [](const std::unique_ptr<GameObject>& obj) { return obj->IsDead(); }),
            m_GameObjects.end());
    }
};
