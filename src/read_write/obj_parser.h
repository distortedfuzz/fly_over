#ifndef TERRAIN_GENERATOR_OBJ_PARSER_H
#define TERRAIN_GENERATOR_OBJ_PARSER_H
#include <string>
#include <vector>
#include <glm/fwd.hpp>
#include <glm/vec3.hpp>
#include <glm/glm.hpp>
#include <glm/vec2.hpp>


struct obj_mesh_data {
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> uvs;
    std::vector<uint32_t> indices;
};

obj_mesh_data parse_obj_file(const std::string& file_name);


#endif //TERRAIN_GENERATOR_OBJ_PARSER_H