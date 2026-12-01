#include "obj_parser.h"
#include <fstream>
#include <iostream>
#include <sstream>

obj_mesh_data parse_obj_file(const std::string& file_name) {

    std::ifstream file(file_name);
    if(!file)
    {
        std::cout << "Unable to open OBJ file: " << file_name << std::endl;
        return obj_mesh_data{};
    }

    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> uvs;
    std::vector<uint32_t> indices;

    obj_mesh_data mesh_data;

    std::string line;

    while (std::getline(file, line)) {
        std::istringstream stream(line);

        std::string input_type;
        stream >> input_type;

        if (input_type == "v") {

            glm::vec3 vertex;
            stream >> vertex.x >> vertex.y >> vertex.z;
            vertices.push_back(vertex);

        } else if (input_type == "vn") {

            glm::vec3 normal;
            stream >> normal.x >> normal.y >> normal.z;
            normals.push_back(normal);

        } else if (input_type == "vt") {

            glm::vec2 uv;
            stream >> uv.x >> uv.y;
            uvs.push_back(uv);

        } else if (input_type == "f") {
            for (int i = 0; i < 3; i++) {
                std::string full_row_token;

                stream >> full_row_token;

                int vertex_index, uv_index, normal_index;
                sscanf(full_row_token.c_str(), "%d/%d/%d", &vertex_index, &uv_index, &normal_index);

                vertex_index--;
                uv_index--;
                normal_index--;

                mesh_data.vertices.push_back(vertices[vertex_index]);
                mesh_data.normals.push_back(normals[normal_index]);
                mesh_data.uvs.push_back(uvs[uv_index]);
                mesh_data.indices.push_back(static_cast<uint32_t>(mesh_data.indices.size()));
            }

        }
    }

    return mesh_data;
}
