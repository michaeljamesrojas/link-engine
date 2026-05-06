#pragma once

class GameObject {
public:
    virtual ~GameObject() = default;
    virtual void Update(float deltaTime) = 0;
    virtual void Render() = 0;

    bool IsDead() const { return m_Dead; }
    void Destroy() { m_Dead = true; }

protected:
    bool m_Dead = false;
};
