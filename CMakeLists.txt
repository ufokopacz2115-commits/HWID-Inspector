cmake_minimum_required(VERSION 3.20)
project(HWIDInspector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(HWIDInspector WIN32
    src/main.cpp
    src/hwid.cpp
    src/hwid.h
    src/gui.cpp
    src/gui.h
)

target_compile_definitions(HWIDInspector PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(HWIDInspector PRIVATE wbemuuid ole32 oleaut32 comsuppw)

if(MSVC)
    target_compile_options(HWIDInspector PRIVATE /W4 /permissive-)
endif()
