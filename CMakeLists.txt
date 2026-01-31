cmake_minimum_required(VERSION 3.16)

project(NenAssetCooker
    VERSION 1.0
    LANGUAGES CXX
)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executable
add_executable(NenAssetCooker
    src/main.cpp
    src/NenAssetCooker/AssetPacker.cpp
    src/NenAssetCooker/AssetUnpacker.cpp
)

# Include directories
target_include_directories(NenAssetCooker
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

