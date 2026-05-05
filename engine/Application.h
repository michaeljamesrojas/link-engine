#pragma once

class Application {
public:
    Application(const char* title, int width, int height);
    ~Application();

    void Run();



private:
    bool m_Running;
    const char* m_Title;
    int m_Width;
    int m_Height;
};
