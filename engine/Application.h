#pragma once

class Application {
public:
    Application(const char* title, int width, int height);
    virtual ~Application();

    void Run();

protected:
    virtual void OnUpdate(float deltaTime) = 0;
    virtual void OnRender() = 0;

private:
    bool m_Running;
    const char* m_Title;
    int m_Width;
    int m_Height;
};
