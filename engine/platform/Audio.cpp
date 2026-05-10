#include "Audio.h"
#include <iostream>

std::unordered_map<std::string, Mix_Chunk*> Audio::sounds;

bool Audio::Initialize() {
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "SDL_mixer could not initialize! SDL_mixer Error: " << Mix_GetError() << std::endl;
        return false;
    }
    return true;
}

void Audio::Shutdown() {
    for (auto& pair : sounds) {
        Mix_FreeChunk(pair.second);
    }
    sounds.clear();
    Mix_Quit();
}

void Audio::LoadSound(const std::string& name, const std::string& filePath) {
    Mix_Chunk* sound = Mix_LoadWAV(filePath.c_str());
    if (sound == nullptr) {
        std::cerr << "Failed to load sound file! SDL_mixer Error: " << Mix_GetError() << std::endl;
    } else {
        sounds[name] = sound;
    }
}

void Audio::PlaySound(const std::string& name) {
    if (sounds.find(name) != sounds.end()) {
        Mix_PlayChannel(-1, sounds[name], 0);
    } else {
        std::cerr << "Sound not found: " << name << std::endl;
    }
}
