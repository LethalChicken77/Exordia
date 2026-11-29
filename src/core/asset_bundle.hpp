#pragma once

#include "asset.hpp"
#include <string>
#include <vector>
namespace core
{

/// @brief Structure to keep a set of assets loaded
struct AssetBundle
{
    std::string name = "Asset Bundle";
    std::vector<std::shared_ptr<Asset>> assets{};

    AssetBundle() = default;
    inline AssetBundle(std::string_view _name) { name = _name; }
};

} // namespace core