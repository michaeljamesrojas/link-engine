#pragma once

#include <vector>
#include <array>
#include <memory>
#include <type_traits>
#include "Component.h"
#include "ComponentTypeID.h"
#include "components/TransformComponent.h"

class GameObject {
public:
    static constexpr size_t MAX_COMPONENTS = 32;

    GameObject()
    {
        m_ByType.fill(nullptr);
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

        size_t typeID = ComponentTypeID::Get<T>();
        if (typeID < MAX_COMPONENTS)
            m_ByType[typeID] = ptr;

        m_Components.push_back(std::move(comp));
        return ptr;
    }

    template <typename T>
    T* GetComponent() const
    {
        size_t typeID = ComponentTypeID::Get<T>();
        if (typeID < MAX_COMPONENTS)
            return static_cast<T*>(m_ByType[typeID]);
        return nullptr;
    }

    bool IsDead() const { return m_Dead; }
    void Destroy() { m_Dead = true; }

protected:
    bool m_Dead = false;
    TransformComponent* m_Transform = nullptr;
    std::vector<std::unique_ptr<Component>> m_Components;
    std::array<Component*, MAX_COMPONENTS> m_ByType;
};
