#include "NenAssetCooker/AssetPacker.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <filesystem>
#include <iomanip>
#include <sstream>
namespace nenassetcooker
{

    AssetPacker::AssetPacker(std::string sourceDir)
        : sourceDirectory(std::move(sourceDir)), fileMagicNumber(0)
    {
    }
    void AssetPacker::addTypeIdentification(uint32_t typeId, const std::string &description)
    {
        if (description.empty())
        {
            return;
        }
        if (typeIdentificationMap.find(typeId) != typeIdentificationMap.end())
        {
            return;
        }
        typeIdentificationMap[typeId] = description;
    }

    void AssetPacker::setFileMagicNumber(uint32_t magicNumber)
    {
        fileMagicNumber = magicNumber;
    }

    std::vector<PendingAsset> AssetPacker::ScanForAssets()
    {
        std::vector<PendingAsset> pendingAssets;

        for (const auto &entry : fs::recursive_directory_iterator(sourceDirectory))
        {
            if (entry.is_regular_file())
            {
                PendingAsset asset;
                asset.absolutePath = entry.path();
                asset.virtualPath = fs::relative(entry.path(), sourceDirectory).string();
                asset.fileSize = fs::file_size(entry.path());
                pendingAssets.push_back(asset);
            }
        }
        return pendingAssets;
    }

    std::vector<AssetEntry> AssetPacker::CreateAssetEntries(const std::vector<PendingAsset> &pendingAssets)
    {
        std::vector<AssetEntry> assetEntries;

        unsigned long currentOffset = sizeof(PackHeader) + (pendingAssets.size()) * sizeof(AssetEntry);
        for (const auto &pendingAsset : pendingAssets)
        {
            AssetEntry entry;
            std::memset(entry.name, 0, sizeof(entry.name));
            std::strncpy(entry.name, pendingAsset.virtualPath.c_str(), sizeof(entry.name) - 1);
            entry.entryPoint = static_cast<uint32_t>(currentOffset);
            entry.size = static_cast<uint32_t>(pendingAsset.fileSize);

            assetEntries.push_back(entry);
            currentOffset += pendingAsset.fileSize;
        }
        return assetEntries;
    }

    void AssetPacker::setVersion(const std::string &ver)
    {
        version = ver;
    }

    bool AssetPacker::PackAssets(const std::string &outputFilePath)
    {
       
        std::vector<PendingAsset> pendingAssets = ScanForAssets();
        std::vector<AssetEntry> assetEntries = CreateAssetEntries(pendingAssets);

        for (const auto &asset : assetEntries)
        {
            std::cout << "Found Asset: " << asset.name << ", Offset: " << asset.entryPoint << ", Size: " << asset.size << " bytes" << std::endl;
        }

        std::cout << " " << std::endl;
        std::cout << "Packing assets to..: " << outputFilePath << std::endl;
        std::ofstream outFile(outputFilePath, std::ios::binary);

        if (!outFile)
        {
            return false;
        }


        PackHeader header;
        header.magic = fileMagicNumber;
        std::memset(header.version, 0, sizeof(header.version));
        std::strncpy(header.version, version.c_str(), sizeof(header.version) - 1);
        header.assetCount = static_cast<int>(assetEntries.size());

        outFile.write(reinterpret_cast<const char *>(&header), sizeof(header));

        outFile.write(reinterpret_cast<const char *>(assetEntries.data()),
                      assetEntries.size() * sizeof(AssetEntry));

        int totalAssets = header.assetCount;
        int currentAssetIndex = 0;

        for (const auto &pendingAsset : pendingAssets)
        {
            std::ifstream inFile(pendingAsset.absolutePath, std::ios::binary);
            if (!inFile)
            {
                outFile.close();
                return false;
            }


            currentAssetIndex++;

            float progress = (static_cast<float>(currentAssetIndex) / totalAssets) * 100.0f;
            std::stringstream stream;
            stream << std::fixed << std::setprecision(2) << progress;
            std::string decimalProgress = stream.str();

            std::cout << "[ " << decimalProgress << "% ] Packing asset: " << pendingAsset.virtualPath << " (" << pendingAsset.fileSize << " bytes)" << std::endl;
            std::copy(std::istreambuf_iterator<char>(inFile),
          std::istreambuf_iterator<char>(),
          std::ostreambuf_iterator<char>(outFile));
            inFile.close();
        }
       
        outFile.close();
        return true;
    }

}
