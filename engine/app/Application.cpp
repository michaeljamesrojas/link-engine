#include "Application.h"
#include "../platform/Window.h"
#include "../rendering/Renderer.h"
#include "../shared/Time.h"
#include "../platform/Input.h"
#include "../platform/Audio.h"
#include "Editor.h"
#include "../reflection/Reflection.h"
#include "../ecs/SceneManager.h"
#include "../ecs/ComponentRegistry.h"
#include <iostream>
#include <SDL.h>

Application::Application(const char* title, int width, int height)
    : m_Title(title), m_Width(width), m_Height(height), m_Running(true) {
    m_Running = InitializeSystems();
}

Application::~Application() {
    ShutdownSystems();
}

void Application::Run() {
    while (m_Running) {
        PollEvents();
        UpdateSystems();
        RenderFrame();
    }
}

bool Application::InitializeSystems() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        std::cout << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    if (!Window::Init(m_Title, m_Width, m_Height)) return false;
    if (!Renderer::Init()) return false;
    Time::Init();
    Input::Init();
    if (!Audio::Initialize()) return false;
    if (!Editor::Init()) return false;
    Reflection::Init();
    ComponentRegistry::Init();
    if (!Renderer::CreateSceneTarget(800, 600)) return false;
    return true;
}

void Application::ShutdownSystems() {
    Editor::Shutdown();
    SceneManager::CleanUp();
    Audio::Shutdown();
    Renderer::Shutdown();
    Window::Shutdown();
    SDL_Quit();
}

void Application::PollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        Editor::ProcessEvent(&event);
        if (event.type == SDL_QUIT)
            m_Running = false;
    }
}

void Application::UpdateSystems() {
    Input::Update();
    Time::Update();
    SceneManager::ProcessPendingSceneChange();

    if (Editor::IsPlaying())
        SceneManager::Update(Time::GetDeltaTime());
}

void Application::RenderFrame() {
    RenderSceneToTexture();
    RenderEditorToScreen();
    Renderer::Present();
}

void Application::RenderSceneToTexture() {
    Renderer::BeginSceneTarget();
    Renderer::SetDrawColor(0, 0, 0, 255);
    Renderer::Clear();
    SceneManager::Render();
    Renderer::EndSceneTarget();
}

void Application::RenderEditorToScreen() {
    Renderer::SetDrawColor(30, 30, 30, 255);
    Renderer::Clear();
    Editor::BeginFrame();
    Editor::EndFrame();
}
