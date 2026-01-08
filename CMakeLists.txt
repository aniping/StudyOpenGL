cmake_minimum_required(VERSION 3.30)
project(OpenGL)

set(CMAKE_CXX_STANDARD 17)

SET(EXECUTABLE_OUTPUT_PATH "${PROJECT_SOURCE_DIR}/build")
SET(LIBRARY_OUTPUT_PATH  "${PROJECT_SOURCE_DIR}/build")

SET(RC_FILE ${PROJECT_SOURCE_DIR}/resources/resources.rc)

include_directories(
        third-part/glm-0.9.5
        third-part/glew-2.3.0/include
        third-part/glfw-3.4.bin.WIN64/include
        third-part/Simple-OpenGL-Image-Library/inc
        third-part/assimp-6.0.2/include
)

link_directories(
        third-part/glew-2.3.0/lib/Release/x64
        third-part/glfw-3.4.bin.WIN64/lib-mingw-w64
        third-part/Simple-OpenGL-Image-Library/lib
        third-part/assimp-6.0.2/lib
)

add_executable(
        ${PROJECT_NAME}
        src/main.cpp
        src/Shader.cpp
        src/Camera.cpp
        src/Mesh.cpp
        src/Model.cpp
)

if (WIN32)
    add_custom_command(
            OUTPUT ${PROJECT_BINARY_DIR}/resources.obj
            COMMAND ${CMAKE_RC_COMPILER}
            -I${PROJECT_SOURCE_DIR}
            -i ${RC_FILE}
            -o ${CMAKE_CURRENT_BINARY_DIR}/resources.obj
            DEPENDS ${RC_FILE}
            VERBATIM
    )

    target_sources(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/resources.obj)
endif ()

target_link_libraries(
        ${PROJECT_NAME}
        glfw3
        glew32s
        soil
        opengl32
        assimp.dll
)

# 隐藏黑窗口
if (WIN32 AND MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE
        "/SUBSYSTEM:WINDOWS"
        "/ENTRY:mainCRTStartup"
    )
elseif(WIN32 AND MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -mwindows)
endif ()
