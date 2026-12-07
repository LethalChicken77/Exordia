#include "asset_manager.hpp"

#include "file_util.hpp"
#include "console.hpp"

namespace exo
{
bool AssetManager::fileCheck(std::filesystem::path path)
{
    if(!FileUtil::FileExists(path))
    {
        Console::error("File not found: " + path.generic_string(), "Asset Manager");
        return false;
    }
    return true;
}

void AssetManager::printLoading(std::string_view typeName, std::string_view path)
{
    std::filesystem::path p = path;
    Console::logf("Loading {} {}", typeName, p.lexically_normal().generic_string());
}
} // namespace exo