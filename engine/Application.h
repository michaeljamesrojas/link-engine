#pragma once

class Application {
public:
    Application(const char* title, int width, int height);
    ~Application();

    void Run();

private:
    bool InitializeSystems();
    void ShutdownSystems();
    void PollEvents();
    void UpdateSystems();
    void RenderFrame();
    void RenderSceneToTexture();
    void RenderEditorToScreen();

    bool m_Running;
    const char* m_Title;
    int m_Width;
    int m_Height;
};
