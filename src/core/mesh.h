#ifndef SURFACE_GENERATION_MESH_H
#define SURFACE_GENERATION_MESH_H
#include "../opengl_utils/ebo.h"
#include "../opengl_utils/vao.h"
#include "../opengl_utils/vbo.h"
#include "../opengl_utils/program_management.h"
#include <vector>
#include <glm/glm.hpp>
#include "../read_write/obj_parser.h"


class mesh {

    VAO vertex_array;
    VBO position_buffer;
    VBO normal_buffer;
    VBO uv_buffer;
    EBO index_buffer;
    GLsizei index_count = 0;

public:
    void set_data(const std::vector<glm::vec3>& positions,
                    const std::vector<glm::vec3>& normals,
                    const std::vector<uint32_t>& indices);

    void set_data(const std::vector<glm::vec3>& positions,
                    const std::vector<glm::vec3>& normals,
                    const std::vector<glm::vec2>& uvs,
                    const std::vector<uint32_t>& indices);

    void set_data(const obj_mesh_data& mesh_data);

    void draw(bool wire_frame = false) const;
};


#endif //SURFACE_GENERATION_MESH_H