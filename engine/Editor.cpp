#include "Editor.h"
#include "Renderer.h"
#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_sdlrenderer2.h>

bool Editor::Init() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    if (!ImGui_ImplSDL2_InitForSDLRenderer(Renderer::GetSDLWindow(), Renderer::GetSDLRenderer())) {
        return false;
    }

    if (!ImGui_ImplSDLRenderer2_Init(Renderer::GetSDLRenderer())) {
        return false;
    }

    return true;
}

void Editor::Shutdown() {
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
}

void Editor::BeginFrame() {
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    // Test window to verify ImGui is working
    ImGui::Begin("Link Engine Editor");
    ImGui::Text("Hello from Link Engine Editor!");
    ImGui::End();
}

void Editor::EndFrame() {
    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), Renderer::GetSDLRenderer());
}
