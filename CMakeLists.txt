cmake_minimum_required(VERSION 3.14)
project(Minesweeper)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

set(SOURCE_FILES "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/main.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Welcome.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Welcome.h"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Overall_Data.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Overall_Data.h"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/GameScreen.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/GameScreen.h"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Texture.h"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Texture.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Tile.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/Tile.h"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/LeaderboardScreen.cpp"
        "cmake-build-debug/Teipel_Stephanie_project3_Summer2024/LeaderboardScreen.h")

add_executable(Minesweeper ${SOURCE_FILES})

find_package(SFML 2.5 COMPONENTS system window graphics network audio REQUIRED)
target_link_libraries(Minesweeper sfml-system sfml-window sfml-graphics sfml-audio sfml-network)
