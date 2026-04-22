cmake_minimum_required(VERSION 3.16)
project(particle_dod CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Permet une vectorisation automatique (cruciale pour le pattern SoA)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -ffast-math -march=native")

# SDL2
find_package(SDL2 REQUIRED)

add_executable(particle_dod
    src/main.cpp
    src/aos_system.cpp
    src/soa_system.cpp
)

target_include_directories(particle_dod PRIVATE include)
target_link_libraries(particle_dod PRIVATE SDL2::SDL2)

# Cree le dossier results/ a cote de l'executable
add_custom_command(TARGET particle_dod POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
    $<TARGET_FILE_DIR:particle_dod>/results)

message(STATUS "")
message(STATUS "  Pour compiler en mode Release (recommande) :")
message(STATUS "    mkdir build && cd build")
message(STATUS "    cmake .. -DCMAKE_BUILD_TYPE=Release")
message(STATUS "    make -j$(nproc)")
message(STATUS "    ./particle_dod")
message(STATUS "")