#include "mesh.h"

void mesh::draw(bool wire_frame) const {
    vertex_array.bind();

    if (!wire_frame) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }else{
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }

    glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, nullptr);
    VAO::unbind();
}

void mesh::set_data(const std::vector<glm::vec3>& positions,
                  const std::vector<glm::vec3>& normals,
                  const std::vector<uint32_t>& indices) {

    index_count = static_cast<int>(indices.size());

    vertex_array.bind();

    position_buffer.set_data(positions);
    VAO::set_attribute(0, 3, sizeof(glm::vec3), 0);

    normal_buffer.set_data(normals);
    VAO::set_attribute(1, 3, sizeof(glm::vec3), 0);

    index_buffer.set_data(indices.data(), static_cast<int>(indices.size() * sizeof(uint32_t)));

    VAO::unbind();
}


void mesh::set_data(const std::vector<glm::vec3>& positions,
                  const std::vector<glm::vec3>& normals,
                  const std::vector<glm::vec2>& uvs,
                  const std::vector<uint32_t>& indices) {

    index_count = static_cast<int>(indices.size());

    vertex_array.bind();

    position_buffer.set_data(positions);
    VAO::set_attribute(0, 3, sizeof(glm::vec3), 0);

    normal_buffer.set_data(normals);
    VAO::set_attribute(1, 3, sizeof(glm::vec3), 0);

    uv_buffer.set_data(uvs);
    VAO::set_attribute(2, 2, sizeof(glm::vec2), 0);

    index_buffer.set_data(indices.data(), static_cast<int>(indices.size() * sizeof(uint32_t)));

    VAO::unbind();
}


void mesh::set_data(const obj_mesh_data& mesh_data) {

    index_count = static_cast<int>(mesh_data.indices.size());

    vertex_array.bind();

    position_buffer.set_data(mesh_data.vertices);
    VAO::set_attribute(0, 3, sizeof(glm::vec3), 0);

    normal_buffer.set_data(mesh_data.normals);
    VAO::set_attribute(1, 3, sizeof(glm::vec3), 0);

    uv_buffer.set_data(mesh_data.uvs);
    VAO::set_attribute(2, 2, sizeof(glm::vec2), 0);

    index_buffer.set_data(mesh_data.indices.data(), static_cast<int>(mesh_data.indices.size() * sizeof(uint32_t)));

    VAO::unbind();
}