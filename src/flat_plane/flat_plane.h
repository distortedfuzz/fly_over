#ifndef TERRAIN_GENERATOR_FLAT_PLANE_H
#define TERRAIN_GENERATOR_FLAT_PLANE_H
#include <vector>
#include <glm/glm.hpp>

struct flat_plane_data {
    std::vector<glm::vec3> vertices;
    std::vector<uint32_t> indices;
    std::vector<glm::vec3> normals;
    int row_count, col_count;
    glm::vec3 corner1{}, corner2{}, corner3{}, corner4{};
    glm::vec3 normal{};

    flat_plane_data(int row_count, int col_count, float height,
                    glm::vec3 corner1, glm::vec3 corner2,
                    glm::vec3 corner3, glm::vec3 corner4,
                    glm::vec3 normal = glm::vec3(0.0f, 1.0f, 0.0f));
};



#endif //TERRAIN_GENERATOR_FLAT_PLANE_H