#pragma once
#include <SDL_mixer.h>
#include <string>
#include <unordered_map>

class Audio {
public:
    // Initializes the SDL_mixer system
    static bool Initialize();
    
    // Cleans up all loaded sounds and shuts down SDL_mixer
    static void Shutdown();

    // Loads a .wav file and maps it to a string name
    static void LoadSound(const std::string& name, const std::string& filePath);
    
    // Plays the sound mapped to the given name
    static void PlaySound(const std::string& name);

private:
    static std::unordered_map<std::string, Mix_Chunk*> sounds;
};
