cmake_minimum_required(VERSION 3.15)
project(NenAssetCooker VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(NenAssetCooker
    src/NenAssetCooker/AssetPacker.cpp
    src/NenAssetCooker/AssetUnpacker.cpp
    Include/NenAssetCooker/AssetPacker.h
    Include/NenAssetCooker/AssetUnpacker.h
)

target_include_directories(NenAssetCooker PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Include>
    $<INSTALL_INTERFACE:include>
)

install(TARGETS NenAssetCooker DESTINATION lib)
install(DIRECTORY Include/NenAssetCooker DESTINATION include)