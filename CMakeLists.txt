cmake_minimum_required(VERSION 3.24)

project(SonicEraserRecomp
    VERSION 0.1.0
    LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Engine location
if(NOT DEFINED RECOMP_ROOT OR RECOMP_ROOT STREQUAL "")

    get_filename_component(
        RECOMP_ROOT
        "${CMAKE_CURRENT_LIST_DIR}/../segagenesisrecomp"
        ABSOLUTE
    )

    set(
        RECOMP_ROOT
        "${RECOMP_ROOT}"
        CACHE PATH "GenesisRecomp engine root"
    )
endif()

if(NOT EXISTS "${RECOMP_ROOT}/cmake/GenesisRecompGenerated.cmake")
    message(FATAL_ERROR "GenesisRecomp engine not found")
endif()

# Shared generation and runner integration
include(
    "${RECOMP_ROOT}/cmake/GenesisRecompGenerated.cmake"
)
find_package(SDL2 CONFIG REQUIRED)

# Generate the 68000 code from the original ROM and game.toml
genesisrecomp_add_generated_sources(
    SONIC_ERASER_GENERATED_SOURCES
    sonic_eraser
    "${CMAKE_CURRENT_LIST_DIR}"
    "sonic-eraser.bin"
    ROM_PATH "${CMAKE_CURRENT_LIST_DIR}/../sonic-eraser.bin"
)

# Shared runner source list
genesisrecomp_runner_sources(
    SONIC_ERASER_RUNNER_SOURCES
    TRACE ON
)

# Main executable
add_executable(SonicEraserRecomp

    ${SONIC_ERASER_RUNNER_SOURCES}

    ${SONIC_ERASER_GENERATED_SOURCES}

    "${CMAKE_CURRENT_LIST_DIR}/sonic_eraser_spec.c"
)

# Generated files must exist before compilation
add_dependencies(
    SonicEraserRecomp
    ${SONIC_ERASER_GENERATED_SOURCES_TARGET}
)

# Headers
target_include_directories(SonicEraserRecomp PRIVATE

    "${RECOMP_ROOT}/runner"

    "${RECOMP_ROOT}/runner/include"
    "${RECOMP_ROOT}/runner/external/ymfm/src"
    "${RECOMP_ROOT}/runner/video"
    "${RECOMP_ROOT}/recompiler/src"
    "${RECOMP_ROOT}/runner/external/superzazu"
    "${RECOMP_ROOT}/runner/external/clowncommon"
    "${RECOMP_ROOT}/external/m68k-recomp-core/common"

    "${SONIC_ERASER_GENERATED_SOURCES_DIR}"
)

target_compile_features(
    SonicEraserRecomp PRIVATE
    c_std_11
    cxx_std_17
)

if(MSVC)
    target_compile_definitions(
        SonicEraserRecomp PRIVATE
        _CRT_SECURE_NO_WARNINGS
    )
endif()

# SDL2 host backend
if(TARGET SDL2::SDL2main)
    target_link_libraries(SonicEraserRecomp PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(SonicEraserRecomp PRIVATE SDL2::SDL2)
# Shared runner dependencies and platform requirements
genesisrecomp_runner_target(SonicEraserRecomp)

set_target_properties(SonicEraserRecomp PROPERTIES
    OUTPUT_NAME "SonicEraserRecomp"
)

# Optional start menu (ROM picker, controls) from recomp-ui, if it is next to this repo
set(RECOMP_UI_ROOT "${CMAKE_CURRENT_LIST_DIR}/../recomp-ui" CACHE PATH "recomp-ui location")
if(EXISTS "${RECOMP_UI_ROOT}/cmake/recomp_ui.cmake")
    include("${RECOMP_UI_ROOT}/cmake/recomp_ui.cmake")
elseif(EXISTS "${RECOMP_UI_ROOT}/recomp_ui.cmake")
    include("${RECOMP_UI_ROOT}/recomp_ui.cmake")
endif()
if(COMMAND recomp_target_launcher_ui)
    recomp_target_launcher_ui(SonicEraserRecomp CONSOLE genesis)
endif()
