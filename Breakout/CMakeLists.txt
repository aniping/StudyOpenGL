cmake_minimum_required(VERSION 3.30)
project(Breakout)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

aux_source_directory(src SRC_BREAKOUT)

add_executable(
        ${PROJECT_NAME}
        main.cpp
        ${SRC_BREAKOUT}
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

file(
    COPY resources/
    DESTINATION ${EXECUTABLE_OUTPUT_PATH}/
)

