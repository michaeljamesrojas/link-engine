#pragma once

#include <string>

class Project {
public:
    static bool IsOpen();
    static const std::string& GetName();
    static const std::string& GetDirectory();
    static const std::string& GetDefaultScene();
    static std::string GetScenesDirectory();

    static void SetName(const std::string& name);
    static void SetDirectory(const std::string& directory);
    static void SetDefaultScene(const std::string& scenePath);
    static void Close();

private:
    static std::string s_Name;
    static std::string s_Directory;
    static std::string s_DefaultScene;
};
