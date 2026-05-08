#include "Application.h"
#include "Window.h"
#include "Renderer.h"
#include "Time.h"
#include "Input.h"
#include "Audio.h"
#include "Editor.h"
#include "Reflection.h"
#include <iostream>
#include <SDL.h>
#include "SceneManager.h"

Application::Application(const char* title, int width, int height)
    : m_Title(title), m_Width(width), m_Height(height), m_Running(true) {

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        std::cout << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        m_Running = false;
        return;
    }

    if (!Window::Init(m_Title, m_Width, m_Height)) {
        m_Running = false;
        return;
    }

    if (!Renderer::Init()) {
        m_Running = false;
        return;
    }

    Time::Init();
    Input::Init();
    
    if (!Audio::Initialize()) {
        m_Running = false;
        return;
    }

    if (!Editor::Init()) {
        m_Running = false;
        return;
    }

    Reflection::Init();
}

Application::~Application() {
    Editor::Shutdown();
    SceneManager::CleanUp();
    Audio::Shutdown();
    Renderer::Shutdown();
    Window::Shutdown();
    SDL_Quit();
}

void Application::Run() {
    while (m_Running) {
        // Application (composition root) owns event polling and distributes
        // to Input and Editor separately — neither knows about the other.
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            Editor::ProcessEvent(&event);
            if (event.type == SDL_QUIT) {
                m_Running = false;
            }
        }

        Input::Update();
        Time::Update();
        float deltaTime = Time::GetDeltaTime();

        if (Editor::IsPlaying()) {
            SceneManager::Update(deltaTime);
        }

        Renderer::SetDrawColor(0, 0, 0, 255);
        Renderer::Clear();

        SceneManager::Render();

        Editor::BeginFrame();
        Editor::EndFrame();

        Renderer::Present();
    }
}
