#pragma once
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "asset.hpp"
#include "asset_bundle.hpp"
#include "string_hash.hpp"
#include "app_info.hpp"

namespace exo
{
const std::string_view InternalPathSentinel = "${INTERNAL}/";

class AssetManager
{
public:
    // TODO: CreateAsset
    
    /// @brief Load an asset and register it in the table
    template<std::derived_from<Asset> T>
    static Ref<T> LoadAsset(std::string_view pathString, bool reload = false, bool keepLoaded = false)
    {
        std::string effectivePath{pathString};
        std::filesystem::path path = effectivePath;
        if(pathString.starts_with(InternalPathSentinel)) {
            path = Application::InternalDataPath / pathString.substr(InternalPathSentinel.length());
            printLoading(": ", path.string());
        }
        else {
            path = Application::ProjectRoot / effectivePath;
        }

        Ref<T> asset = GetAsset<T>(path);
        // Asset already registered
        if(asset != nullptr) {
            if(reload)
            {
                asset->Reload();
            }
            return asset;
        }

        if(!fileCheck(path))
            return nullptr;

        printLoading(T::assetTypeName, path.string());
        asset = std::make_shared<T>();
        asset->SetPath(path.string());
        asset->Load();

        assetTable.try_emplace(path.string(), asset);
        if(keepLoaded)
            persistent.assets.push_back(asset);

        return asset;
    }

    /// @brief Retrieve an asset that already exists
    template<std::derived_from<Asset> T>
    static Ref<T> GetAsset(std::filesystem::path path)
    {
        auto tableLookup = assetTable.find(path.string());
        if(tableLookup == assetTable.end())
        {
            return nullptr;
        }

        Ref<Asset> asset = tableLookup->second.lock();
        if(!asset)
        {
            return nullptr;
        }

        return std::dynamic_pointer_cast<T>(asset);
    }

    static Ref<Asset> GetAsset(std::filesystem::path path)
    {
        auto tableLookup = assetTable.find(path.string());
        if(tableLookup == assetTable.end())
        {
            return nullptr;
        }

        return tableLookup->second.lock();
    }

    inline static void Cleanup()
    {
        assetTable.clear();
    }
private:
    inline static std::unordered_map<std::string, WRef<Asset>, StringHash, std::equal_to<>> assetTable{};
    static bool fileCheck(std::filesystem::path path);
    static void printLoading(std::string_view typeName, std::string_view path);

    inline static AssetBundle persistent{"Persistent"};
};

} // namespace exo