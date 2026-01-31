#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include "AssetPacker.h"

namespace nenassetcooker
{

    class AssetUnpacker
    {
    public:
        AssetUnpacker() = default;
        ~AssetUnpacker();

        bool Initialize(const std::string &packPath);

        std::vector<char> LoadRawData(const std::string &virtualPath);

        void Unload();

        void setMagicNumber(int magic) { magicNumber = magic; }

    private:
        int magicNumber;

        std::ifstream m_archiveFile;
        std::unordered_map<std::string, AssetEntry> m_toc;
        PackHeader m_header;
    };
}