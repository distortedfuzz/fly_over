#ifndef SURFACE_GENERATION_TERRAIN_H
#define SURFACE_GENERATION_TERRAIN_H
#include <vector>
#include <glm/glm.hpp>

struct terrain_mesh_data {
    std::vector<glm::vec3> vertices;
    std::vector<uint32_t> indices;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> uvs;
};

struct base_terrain {

    std::vector<glm::vec3> anchor_points;
    uint32_t row_count, col_count;

    base_terrain(const std::vector<glm::vec3> &anchor_points, uint32_t row_count, uint32_t col_count);
    ~base_terrain() = default;

    terrain_mesh_data generate_terrain(int segment_sample_frequency);
};


#endif //SURFACE_GENERATION_TERRAIN_H