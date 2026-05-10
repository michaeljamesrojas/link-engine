#include "Project.h"

std::string Project::s_Name;
std::string Project::s_Directory;
std::string Project::s_DefaultScene;

bool Project::IsOpen() {
    return !s_Directory.empty();
}

const std::string& Project::GetName() {
    return s_Name;
}

const std::string& Project::GetDirectory() {
    return s_Directory;
}

const std::string& Project::GetDefaultScene() {
    return s_DefaultScene;
}

std::string Project::GetScenesDirectory() {
    return s_Directory + "/scenes";
}

void Project::SetName(const std::string& name) {
    s_Name = name;
}

void Project::SetDirectory(const std::string& directory) {
    s_Directory = directory;
}

void Project::SetDefaultScene(const std::string& scenePath) {
    s_DefaultScene = scenePath;
}

void Project::Close() {
    s_Name.clear();
    s_Directory.clear();
    s_DefaultScene.clear();
}
