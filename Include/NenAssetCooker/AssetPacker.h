#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>

#include <filesystem>
namespace fs = std::filesystem;
namespace nenassetcooker
{

    struct PendingAsset
    {
        fs::path absolutePath;   
        std::string virtualPath; 
        uint64_t fileSize;
    };

    struct PackHeader
    {
        uint32_t magic;
        char version[16];
        int assetCount;
    };


    
#pragma pack(push, 1)
    struct AssetEntry
    {
        char name[64];
        uint32_t entryPoint;
        uint32_t size;
    };
#pragma pack(pop)


    class AssetPacker
    {
    public:
        explicit AssetPacker(std::string sourceDir);

    private:
        std::unordered_map<uint32_t, std::string> typeIdentificationMap;
        uint32_t fileMagicNumber;
        std::string sourceDirectory;

        std::string version;
    public:
        void setVersion(const std::string &ver);
        void addTypeIdentification(uint32_t typeId, const std::string &description);
        void setFileMagicNumber(uint32_t magicNumber);
        std::vector<PendingAsset> ScanForAssets();
        std::vector<AssetEntry> CreateAssetEntries(const std::vector<PendingAsset> &pendingAssets);
        bool PackAssets(const std::string &outputFilePath);
    };
}