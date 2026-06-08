cmake_minimum_required(VERSION 3.15)

project(Lab7Editor3D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(Lab7Editor3D
    src/main.cpp
    src/Camera.cpp
    src/EditorApp.cpp
    src/EditorTypes.cpp
    src/Renderer.cpp
    src/Scene.cpp
    src/SceneObject.cpp
)

if (TARGET GLUT::GLUT)
    target_link_libraries(Lab7Editor3D PRIVATE GLUT::GLUT)
else()
    target_include_directories(Lab7Editor3D PRIVATE ${GLUT_INCLUDE_DIR})
    target_link_libraries(Lab7Editor3D PRIVATE ${GLUT_LIBRARIES})
endif()

if (TARGET OpenGL::GL)
    target_link_libraries(Lab7Editor3D PRIVATE OpenGL::GL)
else()
    target_link_libraries(Lab7Editor3D PRIVATE ${OPENGL_gl_LIBRARY})
endif()

if (TARGET OpenGL::GLU)
    target_link_libraries(Lab7Editor3D PRIVATE OpenGL::GLU)
elseif (OPENGL_glu_LIBRARY)
    target_link_libraries(Lab7Editor3D PRIVATE ${OPENGL_glu_LIBRARY})
endif()

if (MINGW AND EXISTS "C:/msys64/ucrt64/bin/libfreeglut.dll")
    add_custom_command(TARGET Lab7Editor3D POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "C:/msys64/ucrt64/bin/libfreeglut.dll"
        $<TARGET_FILE_DIR:Lab7Editor3D>
    )
endif()
