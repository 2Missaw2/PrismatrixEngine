cmake_minimum_required(VERSION 3.20)
project(PrismatrixEngine LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/glfw)

add_library(glad glad.c)

target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(PrismatrixEngine
    main.cpp
    Application.cpp
    EngineWindow.cpp
    EngineTime.cpp
    Input.cpp
    TestObject.cpp
    Renderer2D.cpp
    Camera2D.cpp
    Texture2D.cpp
    Camera3D.cpp
    Shader.cpp
    Renderer3D.cpp
)

target_link_libraries(PrismatrixEngine
    PRIVATE glfw glad 
)

target_include_directories(PrismatrixEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/external/glm
    ${CMAKE_SOURCE_DIR}/external/stb
)

target_sources(PrismatrixEngine PRIVATE
    stb_image.cpp
)
