#pragma once

#include <vector>
#include <memory>
#include <type_traits>
#include "Component.h"
#include "components/TransformComponent.h"

class GameObject {
public:
    GameObject()
    {
        m_Transform = AddComponent<TransformComponent>();
    }

    virtual ~GameObject() = default;

    TransformComponent* GetTransform() const { return m_Transform; }

    virtual void Update(float deltaTime)
    {
        for (auto& comp : m_Components)
            comp->Update(deltaTime);
    }

    virtual void Render()
    {
        for (auto& comp : m_Components)
            comp->Render();
    }

    template <typename T, typename... Args>
    T* AddComponent(Args&&... args)
    {
        static_assert(std::is_base_of<Component, T>::value, "T must derive from Component");
        auto comp = std::make_unique<T>(std::forward<Args>(args)...);
        comp->SetOwner(this);
        comp->Init();
        T* ptr = comp.get();
        m_Components.push_back(std::move(comp));
        return ptr;
    }

    template <typename T>
    T* GetComponent() const
    {
        for (auto& comp : m_Components)
        {
            T* casted = dynamic_cast<T*>(comp.get());
            if (casted)
                return casted;
        }
        return nullptr;
    }

    bool IsDead() const { return m_Dead; }
    void Destroy() { m_Dead = true; }

protected:
    bool m_Dead = false;
    TransformComponent* m_Transform = nullptr;
    std::vector<std::unique_ptr<Component>> m_Components;
};
