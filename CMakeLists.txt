cmake_minimum_required(VERSION 3.16)
project(asteroids LANGUAGES CXX)

# ── Language standard ────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Dependencies ─────────────────────────────────────────────────────────────
find_package(SFML 2.5 REQUIRED COMPONENTS window graphics system)

# ── Executable ───────────────────────────────────────────────────────────────
add_executable(asteroids
    asteroids/src/asteroids.cpp
    asteroids/src/controller.cpp
    asteroids/src/icons.cpp
    asteroids/src/model.cpp
    asteroids/src/utils.cpp
    asteroids/src/view.cpp
)

# asteroids/src/Test.cpp is excluded: standalone scaffold with redefinitions
# of struct rock and MAXSize that conflict with model.h.

target_include_directories(asteroids PRIVATE
    asteroids/src
)

target_link_libraries(asteroids PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
)
