cmake_minimum_required(VERSION 3.16)
project(ALGA1T1)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

find_package(OpenGL REQUIRED)

add_executable(ALGA1T1
        main.cpp
        ThirdParty/imgui.cpp
        ThirdParty/imgui_draw.cpp
        ThirdParty/imgui_tables.cpp
        ThirdParty/imgui_widgets.cpp
        ThirdParty/imgui_impl_glfw.cpp
        ThirdParty/imgui_impl_opengl3.cpp
        ThirdParty/implot.cpp
        ThirdParty/implot_items.cpp
)

target_include_directories(ALGA1T1 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ALGA1T1 PRIVATE glfw OpenGL::GL)
