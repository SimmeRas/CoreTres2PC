cmake_minimum_required(VERSION 3.24)
project(ac3p_jp_pc LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

get_filename_component(PSPRECOMP_ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
get_filename_component(REPO_ROOT "${PSPRECOMP_ROOT}/../.." ABSOLUTE)
set(AC3P_JP_GENERATED_DIR "${REPO_ROOT}/games/ac3p-jp/generated" CACHE PATH
    "Directory containing ac3p-jp C emitted with its replacement list")
option(AC3P_JP_FPS_LOOP "Compile the optional 30 Hz simulation / high-rate render loop" OFF)

if(NOT EXISTS "${AC3P_JP_GENERATED_DIR}/ac3p_jp_funcs.c" OR
   NOT EXISTS "${AC3P_JP_GENERATED_DIR}/ac3p_jp_imports.c")
    message(FATAL_ERROR
        "ac3p-jp C has not been generated. Run scripts/emit-pc-ac3p-jp.sh first.")
endif()
if(AC3P_JP_FPS_LOOP AND NOT EXISTS "${AC3P_JP_GENERATED_DIR}/fps_loop.inc")
    message(FATAL_ERROR
        "AC3P_JP_FPS_LOOP is ON, but fps_loop.inc is missing. Run the emitter with FPS_LOOP=1 first.")
endif()
file(GLOB AC3P_JP_GENERATED_C CONFIGURE_DEPENDS "${AC3P_JP_GENERATED_DIR}/*.c")

# This target is a direct single-process link of the title, AC host integration,
# and shared host. It does not load the desktop launcher or a pack at runtime.
add_subdirectory("${PSPRECOMP_ROOT}" "${CMAKE_CURRENT_BINARY_DIR}/psprecomp")

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL REQUIRED IMPORTED_TARGET sdl2 SDL2_ttf)

set(PSPRECOMP_RECOMP "${PSPRECOMP_ROOT}/tools/allegrexrecomp")
set(PSPRECOMP_IMGUI "${PSPRECOMP_ROOT}/third_party/imgui")
set(AC3P_JP_HOST "${REPO_ROOT}/host")

add_executable(ac3p-jp
    ${AC3P_JP_GENERATED_C}
    "${PSPRECOMP_ROOT}/src/host/boot.c"
    "${PSPRECOMP_ROOT}/src/host/present.c"
    "${PSPRECOMP_ROOT}/src/host/input.c"
    "${PSPRECOMP_ROOT}/src/host/save_dialog.c"
    "${PSPRECOMP_ROOT}/src/host/render_gl.c"
    "${PSPRECOMP_ROOT}/src/host/overlay.c"
    "${PSPRECOMP_ROOT}/src/host/pages.c"
    "${PSPRECOMP_ROOT}/src/host/ui.cpp"
    "${PSPRECOMP_ROOT}/third_party/imgui/imgui.cpp"
    "${PSPRECOMP_ROOT}/third_party/imgui/imgui_draw.cpp"
    "${PSPRECOMP_ROOT}/third_party/imgui/imgui_tables.cpp"
    "${PSPRECOMP_ROOT}/third_party/imgui/imgui_widgets.cpp"
    "${PSPRECOMP_ROOT}/third_party/imgui/backends/imgui_impl_sdl2.cpp"
    "${PSPRECOMP_ROOT}/third_party/imgui/backends/imgui_impl_sdlrenderer2.cpp"
    "${AC3P_JP_HOST}/settings.c"
    "${AC3P_JP_HOST}/replacements-ac3p-jp.c"
    "${PSPRECOMP_RECOMP}/loader.c"
    "${PSPRECOMP_RECOMP}/container.c"
    "${PSPRECOMP_RECOMP}/decode.c"
)

target_include_directories(ac3p-jp PRIVATE
    "${PSPRECOMP_ROOT}/include"
    "${PSPRECOMP_ROOT}/src/host"
    "${PSPRECOMP_RECOMP}"
    "${PSPRECOMP_IMGUI}"
    "${AC3P_JP_HOST}"
    "${AC3P_JP_GENERATED_DIR}"
)
target_compile_definitions(ac3p-jp PRIVATE HAVE_SDL2 PSP_AC3P_JP_SETTINGS=1)
if(AC3P_JP_FPS_LOOP)
    target_compile_definitions(ac3p-jp PRIVATE PSP_AC3P_JP_FPS_LOOP=1)
endif()
target_compile_options(ac3p-jp PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions;-fno-rtti;-fno-threadsafe-statics>"
)
set_source_files_properties(${AC3P_JP_GENERATED_C} PROPERTIES
    COMPILE_OPTIONS "-O0;-fno-strict-aliasing;-fwrapv")
target_link_libraries(ac3p-jp PRIVATE
    psprecomp
    psprecomp_settings
    psprecomp_imgui
    PkgConfig::SDL
    opengl32
)
set_target_properties(ac3p-jp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${REPO_ROOT}/build-pc"
    OUTPUT_NAME "ac3p-jp"
)
