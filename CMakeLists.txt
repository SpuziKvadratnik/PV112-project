# AI assistance: OpenAI Codex, adapted from the Visitlab PV112 build rules.
cmake_minimum_required(VERSION 3.20)

# Support submission inside courses/pv112/template as well as standalone builds.
if(COMMAND visitlab_generate_lecture)
    visitlab_generate_lecture(PV112 template)
    return()
endif()

set(VISITLAB_ROOT "" CACHE PATH "Existing PB009 framework checkout")
if(NOT EXISTS "${VISITLAB_ROOT}/framework/pv112/include/pv112_application.hpp")
    message(FATAL_ERROR "Set VISITLAB_ROOT to the PB009 framework directory.")
endif()

# Reuse installed packages without running vcpkg install.
set(CMAKE_TOOLCHAIN_FILE "${VISITLAB_ROOT}/ext/vcpkg/scripts/buildsystems/vcpkg.cmake")
set(VCPKG_MANIFEST_MODE OFF)
set(VCPKG_INSTALLED_DIR "${VISITLAB_ROOT}/build/vcpkg_installed")
project(OrbitalObservatory LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(VISITLAB_PROJECT_DIR "${VISITLAB_ROOT}")
set(VISITLAB_MODULE_DIR "${VISITLAB_ROOT}/framework")
include("${VISITLAB_ROOT}/cmake/utils.cmake")
include("${VISITLAB_ROOT}/cmake/modules.cmake")
visitlab_prepare_build()

add_executable(orbital main.cpp application.cpp)
visitlab_resolve_dependencies(orbital "${VISITLAB_ROOT}/courses/pv112")
foreach(module IN LISTS visitlab_required_modules)
    visitlab_get_module_path(source_dir ${module})
    add_subdirectory("${source_dir}" "modules/${module}")
endforeach()

file(GENERATE OUTPUT "$<TARGET_FILE_DIR:orbital>/configuration.toml"
    CONTENT "framework_dir = '${VISITLAB_MODULE_DIR}/'
lecture_dir = '${CMAKE_CURRENT_SOURCE_DIR}'
")
