#include <iostream>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include <memory>

#include "app_info.hpp"
#include "file_util.hpp"
#include "modules.hpp"
#include "console.hpp"
#include "engine.hpp"
#include "utils/debug.hpp"
#include "core/input.hpp"

#include "close_handler.hpp"
#include <filesystem>
#include <stdexcept>
#if _WIN32
#include <windows.h>
#include <windows_attach_console.hpp>
#endif

namespace fs = std::filesystem;


using namespace exo;
using namespace graphics;
#if _WIN32
#include <windows.h>
#endif
void SetWorkingDirectoryToExecutable() {
#if _WIN32
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    fs::path exePath = fs::path(path).parent_path();
    fs::current_path(fs::path(path).parent_path());
#elif __linux__
    std::array<char, 4096> path;
    ssize_t length = readlink("/proc/self/exe", path.data(), path.size() - 1);

    if (length == -1)
        throw std::runtime_error("Failed to retrieve executable path");

    path[length] = '\0';
    fs::current_path(fs::path(path.data()).parent_path());
#endif
}

#if _WIN32 && false
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE prevInstance, PSTR cmdLine, int showCmd) 
{
    SetWorkingDirectoryToExecutable();
    // SetupConsole();
    
    HandleSignals();

    Engine engine{};

    engine.run();

    return 0;
}
#else
int main(int argc, char* argv[]) 
{

    auto args = std::span(argv, argc) 
              | std::ranges::views::transform([](const char* arg) { return std::string_view{arg}; });

    for(int i = 0; i < args.size(); i++)
    {
        if(args[i].starts_with("-proj="))
        {
        Console::debug(args[i].substr(6));
            fs::path projPath = args[i].substr(6);
            Application::ProjectRoot = fs::absolute(projPath);
            Application::ProjectName = projPath.stem().generic_string();
        }
    }
    if(!FileUtil::DirectoryExists(Application::ProjectRoot))
    {
        Console::errorf("Project path does not exist: ", Application::ProjectRoot.generic_string());
        throw std::runtime_error("Project path does not exist");
    }
    SetWorkingDirectoryToExecutable();
    Console::logf("Loading project {}: {}", Application::ProjectName, Application::ProjectRoot.generic_string());

    HandleSignals();
    

    Engine engine{};

    engine.run();
    

    return 0;
}
#endif