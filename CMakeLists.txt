cmake_minimum_required(VERSION 4.1)
project(terrain_generator)

set(CMAKE_CXX_STANDARD 23)

# system packages
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(OpenMP REQUIRED)

# imgui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/deps/imgui)
add_library(imgui STATIC
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
        src/rain/rain.cpp
        src/rain/rain.h
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)

# sources
add_executable(terrain_generator
        src/main.cpp
        src/opengl_utils/vao.cpp
        src/opengl_utils/vao.h
        src/opengl_utils/vbo.cpp
        src/opengl_utils/vbo.h
        src/opengl_utils/ebo.cpp
        src/opengl_utils/ebo.h
        src/core/mesh.cpp
        src/core/mesh.h
        src/core/shader.cpp
        src/core/shader.h
        src/opengl_utils/vbo.cpp
        src/opengl_utils/vao.cpp
        src/opengl_utils/ebo.cpp
        src/math/b_spline.cpp
        src/math/b_spline.h
        src/read_write/dted_parser.cpp
        src/read_write/dted_parser.h
        src/terrain/heightmap.cpp
        src/terrain/heightmap.h
        src/terrain/terrain.cpp
        src/terrain/terrain.h
        src/math/math_utils.cpp
        src/math/math_utils.h
        src/core/camera.cpp
        src/core/camera.h
        src/opengl_utils/program_management.cpp
        src/opengl_utils/program_management.h
        src/io/user_input.cpp
        src/io/user_input.h
        src/env_mapping/full_screen_quad.cpp
        src/env_mapping/full_screen_quad.h
        src/env_mapping/hdr_texture.cpp
        src/env_mapping/hdr_texture.h
        src/core/texture.cpp
        src/core/texture.h
        src/flat_plane/flat_plane.cpp
        src/flat_plane/flat_plane.h
        src/read_write/obj_parser.cpp
        src/read_write/obj_parser.h
        src/aircraft/plane.cpp
        src/aircraft/plane.h
)

# link
target_link_libraries(terrain_generator PRIVATE
        OpenGL::GL
        GLEW::GLEW
        glfw
        glm::glm
        OpenMP::OpenMP_CXX
        imgui
)

# include paths
target_include_directories(terrain_generator PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${IMGUI_DIR}
        ${IMGUI_DIR}/backends
)