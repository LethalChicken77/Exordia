#include "asset_data.hpp"
#include "utils/file_util.hpp"
#include "console.hpp"

namespace exo
{
void AssetData::LoadData()
{
    if(!FileUtil::FileExists(path))
    {
        Console::error("File not found: " + path, "AssetData");
        return;
    }
    data = FileUtil::ReadFile<std::vector<char>>(path);
}
} // namespace exo