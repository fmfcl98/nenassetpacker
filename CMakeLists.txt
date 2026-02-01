cmake_minimum_required(VERSION 3.15)
project(NenAssetPacker VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(NenAssetPacker
    src/NenAssetPacker/AssetPacker.cpp
    src/NenAssetPacker/AssetUnpacker.cpp
    Include/NenAssetPacker/AssetPacker.h
    Include/NenAssetPacker/AssetUnpacker.h
)

target_include_directories(NenAssetPacker PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Include>
    $<INSTALL_INTERFACE:include>
)

install(TARGETS NenAssetPacker DESTINATION lib)
install(DIRECTORY Include/NenAssetPacker DESTINATION include)