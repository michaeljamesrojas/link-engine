#pragma once

#include <vector>
#include <memory>
#include "GameObject.h"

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
                (*it)->Update(deltaTime);
                ++it;
            }
        }
        OnUpdate(deltaTime);
    }
    
    void Render() {
        for (auto& obj : m_GameObjects) {
            obj->Render();
        }
        OnRender();
    }

    void AddGameObject(std::unique_ptr<GameObject> obj) {
        m_GameObjects.push_back(std::move(obj));
    }

protected:
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}

    std::vector<std::unique_ptr<GameObject>> m_GameObjects;
};
