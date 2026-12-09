cmake_minimum_required(VERSION 3.20)
project(otari_roster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(ENABLE_ASAN "Build with AddressSanitizer" OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

if(ENABLE_ASAN)
    if(MSVC)
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
    else()
        add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
        add_link_options(-fsanitize=address)
    endif()
endif()

add_library(otari_lib STATIC
    src/Combatant.cpp
    src/Hero.cpp
    src/Monster.cpp
    src/CombatUtils.cpp
)
target_include_directories(otari_lib PUBLIC include)

add_executable(otari_roster app/main.cpp)
target_link_libraries(otari_roster PRIVATE otari_lib)