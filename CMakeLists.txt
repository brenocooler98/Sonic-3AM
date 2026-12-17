cmake_minimum_required(VERSION 3.22)

set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
project(Sonic3AM VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

option(SONIC3AM_TESTS "Build physics tests" OFF)

add_library(physics STATIC src/Boss.cpp src/Enemy.cpp src/Level.cpp src/Player.cpp src/Stick.cpp)
set_target_properties(physics PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(SONIC3AM_TESTS)
    enable_testing()
    add_executable(physics_test tests/physics_test.cpp)
    target_link_libraries(physics_test PRIVATE physics)
    add_test(NAME physics COMMAND physics_test)
endif()

if(ANDROID)
    set(PLATFORM Android CACHE STRING "" FORCE)
endif()
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF)

include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
set(JSON_BuildTests OFF CACHE INTERNAL "")
FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib json)

set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/EnemyArt.cpp
    src/Intro.cpp
    src/Scenery.cpp
    src/Controls.cpp
    src/Hud.cpp
    src/Audio.cpp
    src/SpriteSheet.cpp
)

if(ANDROID)
    add_library(sonic3am SHARED ${SOURCES})
    target_link_options(sonic3am PRIVATE -u ANativeActivity_onCreate -Wl,-z,max-page-size=16384)
    target_link_libraries(sonic3am PRIVATE physics raylib nlohmann_json::nlohmann_json log android EGL GLESv2 OpenSLES)
else()
    add_executable(sonic3am ${SOURCES})
    target_link_libraries(sonic3am PRIVATE physics raylib nlohmann_json::nlohmann_json)
    if(WIN32)
        set_target_properties(sonic3am PROPERTIES WIN32_EXECUTABLE ON OUTPUT_NAME Sonic3AM)
        if(MSVC)
            target_link_options(sonic3am PRIVATE /ENTRY:mainCRTStartup)
        else()
            target_link_options(sonic3am PRIVATE -static)
        endif()
    endif()
    add_custom_command(TARGET sonic3am POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:sonic3am>/assets
    )
endif()
