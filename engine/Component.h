#pragma once

class GameObject;

class Component {
public:
    virtual ~Component() = default;

    virtual void Init() {}
    virtual void Update(float deltaTime) {}
    virtual void Render() {}

    GameObject* GetOwner() const { return m_Owner; }
    void SetOwner(GameObject* owner) { m_Owner = owner; }

private:
    GameObject* m_Owner = nullptr;
};
