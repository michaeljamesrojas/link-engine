#pragma once
#include <SDL_mixer.h>
#include <string>
#include <unordered_map>

class Audio {
public:
    static bool Initialize();
    static void Shutdown();
    static void LoadSound(const std::string& name, const std::string& filePath);
    static void PlaySound(const std::string& name);

private:
    static std::unordered_map<std::string, Mix_Chunk*> sounds;
};
