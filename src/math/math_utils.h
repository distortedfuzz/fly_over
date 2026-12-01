#ifndef SURFACE_GENERATION_MATH_UTILS_H
#define SURFACE_GENERATION_MATH_UTILS_H
#include <glm/glm.hpp>
#include <vector>

inline glm::vec3 get_tri_normal(const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& p3) {
    return glm::normalize(glm::cross(p2 - p1, p3 - p1));
}

glm::vec2 get_anchor_center(const std::vector<glm::vec3>& anchor_points);

glm::vec4 get_anchor_min_max(const std::vector<glm::vec3>& anchor_points);

#endif //SURFACE_GENERATION_MATH_UTILS_H