#ifndef SURFACE_GENERATION_HEIGHTMAP_H
#define SURFACE_GENERATION_HEIGHTMAP_H
#include <string>
#include <vector>
#include <glm/glm.hpp>

constexpr double METERS_PER_DEGREE_LATITUDE = 111320.0;

struct heightmap
{
    glm::dvec2 latitude_range{};
    glm::dvec2 longitude_range{};
    glm::uvec2 dimensions{};
    std::vector<float> height_values;
    glm::vec2 min_max{};

    heightmap() = default;
    heightmap(const std::string& file_name);
    heightmap(const heightmap&) = default;
    heightmap(heightmap&&) = default;
    ~heightmap() = default;

    heightmap& operator=(const heightmap&) = default;
    heightmap& operator=(heightmap&&) = default;

    float operator[](uint32_t x, uint32_t y) const;
    float& operator[](uint32_t x, uint32_t y);

    [[nodiscard]] std::vector<glm::vec3> get_points() const ;
};


inline float heightmap::operator[](uint32_t x, uint32_t y) const
{
    uint32_t index = y * dimensions[0] + x;
    assert(index < height_values.size());
    return height_values[index];
}

inline float& heightmap::operator[](uint32_t x, uint32_t y)
{
    uint32_t index = y * dimensions[0] + x;
    assert(index < height_values.size());
    return height_values[index];
}
#endif //SURFACE_GENERATION_HEIGHTMAP_H