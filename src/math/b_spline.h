#ifndef SURFACE_GENERATION_B_SPLINE_H
#define SURFACE_GENERATION_B_SPLINE_H
#include <vector>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

struct b_spline {

    std::vector<glm::vec3> points;
    glm::mat4 M = glm::mat4(
    -1.0f/6.0f, 1.0f/2.0f, -1.0f/2.0f, 1.0f/6.0f,
    1.0f/2.0f, -1.0f, 0.0f, 2.0f/3.0f,
    -1.0f/2.0f, 1.0f/2.0f, 1.0f/2.0f, 1.0f/6.0f,
    1.0f/6.0f, 0.0f, 0.0f, 0.0f);

    b_spline() = default;
    b_spline(const std::vector<glm::vec3> &points);
    ~b_spline() = default;

    void add_point(const glm::vec3 &point);
    [[nodiscard]] std::vector<glm::vec3> sample_points(int segment_sample_frequency) const;
};


#endif //SURFACE_GENERATION_B_SPLINE_H