cmake_minimum_required(VERSION 3.20)
project(obs-svg-image-source VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PLUGIN_BUILD_VERSION "0.2.0-dev" CACHE STRING "Unique plugin build version")
set(OBS_SDK_ROOT "" CACHE PATH "OBS Studio source checkout / SDK root")
set(LUNASVG_SOURCE_DIR "" CACHE PATH "Cached LunaSVG source checkout")

if(NOT OBS_SDK_ROOT)
  message(FATAL_ERROR "OBS_SDK_ROOT must point to an OBS Studio 28.1.2 checkout.")
endif()
set(OBS_SOURCE_INCLUDE_DIR "${OBS_SDK_ROOT}/libobs")
set(OBS_GENERATED_INCLUDE_DIR "${OBS_SDK_ROOT}/build64/config")
if(NOT EXISTS "${OBS_SOURCE_INCLUDE_DIR}/obs-module.h")
  message(FATAL_ERROR "OBS headers not found: ${OBS_SOURCE_INCLUDE_DIR}")
endif()
if(NOT EXISTS "${OBS_GENERATED_INCLUDE_DIR}/obsconfig.h")
  message(FATAL_ERROR "Generated OBS headers not found: ${OBS_GENERATED_INCLUDE_DIR}")
endif()
find_library(OBS_LIBOBS_LIBRARY NAMES obs libobs
  HINTS "${OBS_SDK_ROOT}/build64/install/bin/64bit" "${OBS_SDK_ROOT}/build64/libobs/Release")
if(NOT OBS_LIBOBS_LIBRARY)
  message(FATAL_ERROR "OBS import library not found under ${OBS_SDK_ROOT}/build64")
endif()

if(NOT LUNASVG_SOURCE_DIR OR NOT EXISTS "${LUNASVG_SOURCE_DIR}/CMakeLists.txt")
  message(FATAL_ERROR "LUNASVG_SOURCE_DIR must point to a valid LunaSVG checkout.")
endif()
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(LUNASVG_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(LUNASVG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory("${LUNASVG_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/lunasvg" EXCLUDE_FROM_ALL)

add_library(obs-svg-image-source MODULE src/plugin-main.cpp src/svg-source.cpp)
target_include_directories(obs-svg-image-source PRIVATE
  "${OBS_SOURCE_INCLUDE_DIR}" "${OBS_GENERATED_INCLUDE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(obs-svg-image-source PRIVATE "${OBS_LIBOBS_LIBRARY}" lunasvg)
target_compile_definitions(obs-svg-image-source PRIVATE
  WIN32_LEAN_AND_MEAN NOMINMAX PLUGIN_BUILD_VERSION="${PLUGIN_BUILD_VERSION}")
set_target_properties(obs-svg-image-source PROPERTIES PREFIX "" OUTPUT_NAME "obs-svg-image-source" SUFFIX ".dll")
install(TARGETS obs-svg-image-source RUNTIME DESTINATION "obs-plugins/64bit" LIBRARY DESTINATION "obs-plugins/64bit")
