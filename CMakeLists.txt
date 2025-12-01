cmake_minimum_required(VERSION 3.16)
project(hello)
## set the output directory for built objects.
## This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.h")
add_executable(hello 
    ${SOURCES}
)
find_package(glm CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PUBLIC glm::glm)
find_package(SDL3 CONFIG REQUIRED)
target_link_libraries(${PROJECT_NAME} PUBLIC SDL3::SDL3)


if(DEFINED ENV{IMGUI_DIR})
    message(STATUS "Found IMGUI_DIR: $ENV{IMGUI_DIR}")
    set(IMGUI_ROOT_DIR "$ENV{IMGUI_DIR}")
else()
    message(FATAL_ERROR "IMGUI_DIR environment variable not set! Please set it to the path containing imgui.h")
endif()
find_file(IMGUI_HEADER imgui.h
    PATHS ${IMGUI_ROOT_DIR}
    REQUIRED
    NO_DEFAULT_PATH  # Only look in IMGUI_ROOT_DIR
)
if(NOT IMGUI_HEADER)
    message(FATAL_ERROR "imgui.h not found in ${IMGUI_ROOT_DIR}")
endif()
include_directories(${IMGUI_ROOT_DIR})
add_library(imgui STATIC
    ${IMGUI_ROOT_DIR}/imgui.cpp
    ${IMGUI_ROOT_DIR}/imgui_draw.cpp
    ${IMGUI_ROOT_DIR}/imgui_demo.cpp
    ${IMGUI_ROOT_DIR}/imgui_tables.cpp
    ${IMGUI_ROOT_DIR}/imgui_widgets.cpp
    ${IMGUI_ROOT_DIR}/backends/imgui_impl_sdl3.cpp
    ${IMGUI_ROOT_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_ROOT_DIR})
target_link_libraries(${PROJECT_NAME} PUBLIC imgui)
target_link_libraries(imgui PUBLIC SDL3::SDL3)
set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
    XCODE_SCHEME_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
# set(CMAKE_BUILD_TYPE "Debug")