#include "NenAssetPacker/AssetUnpacker.h"
#include <iostream>

namespace nenassetpacker
{

    AssetUnpacker::~AssetUnpacker()
    {
        Unload();
    }

    bool AssetUnpacker::Initialize(const std::string &packPath)
    {
        m_archiveFile.open(packPath, std::ios::binary);
        if (!m_archiveFile.is_open())
            return false;

        m_archiveFile.read(reinterpret_cast<char *>(&m_header), sizeof(PackHeader));

        if (m_header.magic != magicNumber)
        {
            std::cerr << "Invalid file format!" << std::endl;
            return false;
        }

      
        for (int i = 0; i < m_header.assetCount; ++i)
        {
            AssetEntry entry;
            m_archiveFile.read(reinterpret_cast<char *>(&entry), sizeof(AssetEntry));

            m_toc[std::string(entry.name)] = entry;
        }

        return true;
    }

    std::vector<char> AssetUnpacker::LoadRawData(const std::string &virtualPath)
    {

        auto it = m_toc.find(virtualPath);
        if (it == m_toc.end())
        {
            std::cerr << "Asset not found: " << virtualPath << std::endl;
            return {};
        }

        const AssetEntry &entry = it->second;
        std::vector<char> buffer(entry.size);

        m_archiveFile.seekg(entry.entryPoint, std::ios::beg);
        m_archiveFile.read(buffer.data(), entry.size);

        return buffer;
    }

    void AssetUnpacker::Unload()
    {
        if (m_archiveFile.is_open())
        {
            m_archiveFile.close();
        }
        m_toc.clear();
    }
}