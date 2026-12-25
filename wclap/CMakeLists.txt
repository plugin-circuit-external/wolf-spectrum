# Wolf Spectrum as a WCLAP, see docs/dpf.md in circuit-forge
cmake_minimum_required(VERSION 3.25)
project(wolf-spectrum VERSION 1.0.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/src")
set(CIRCUIT_FORGE_DPF "${ROOT}/dpf")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-dpf.cmake")

set(BUNDLE "${CMAKE_BINARY_DIR}/wolf-spectrum.wclap")
add_executable(wolf-spectrum)
target_include_directories(wolf-spectrum PRIVATE "${SRC}" "${SRC}/Structures" "${SRC}/Widgets" "${SRC}/Utils"
    "${ROOT}/libs/kissfft" "${ROOT}/libs/readerwriterqueue" "${CIRCUIT_FORGE}/modules")
target_compile_definitions(wolf-spectrum PRIVATE DISTRHO_PLUGIN_WANT_DIRECT_ACCESS=0
    DISTRHO_UI_DEFAULT_WIDTH=1200 DISTRHO_UI_DEFAULT_HEIGHT=200)

if(EMSCRIPTEN)
    target_sources(wolf-spectrum PRIVATE "${CMAKE_CURRENT_LIST_DIR}/editor.cpp" "${ROOT}/libs/kissfft/kiss_fft.c"
        "${SRC}/Utils/src/Mathf.cpp" "${SRC}/Structures/src/PeakFallSmooth.cpp" "${SRC}/Widgets/src/ResizeHandle.cpp"
        "${SRC}/Widgets/src/ScrollingTexture.cpp" "${SRC}/Widgets/src/StatusBar.cpp" "${SRC}/Widgets/src/Spectrogram.cpp"
        "${SRC}/WolfSpectrumUI.cpp")
    circuit_forge_dpf_editor(wolf-spectrum BUNDLE "${BUNDLE}" INFO "${SRC}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    target_sources(wolf-spectrum PRIVATE "${CMAKE_CURRENT_LIST_DIR}/module.cpp" "${SRC}/WolfSpectrumPlugin.cpp")
    target_compile_definitions(wolf-spectrum PRIVATE WCLAP_DPF_VERSION="${PROJECT_VERSION}"
        WCLAP_DPF_DESCRIPTION="Spectrogram plugin.")
    # readerwriterqueue only knows its semaphore for __unix__, which wasi-sdk doesn't define. Nothing here uses it
    set_source_files_properties("${CMAKE_CURRENT_LIST_DIR}/module.cpp" "${SRC}/WolfSpectrumPlugin.cpp" PROPERTIES COMPILE_DEFINITIONS __unix__=1)
    circuit_forge_dpf_module(wolf-spectrum BUNDLE "${BUNDLE}" INFO "${SRC}")
endif()
