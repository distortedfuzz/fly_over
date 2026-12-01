#include "math_utils.h"


glm::vec2 get_anchor_center(const std::vector<glm::vec3>& anchor_points) {
    float center_x = 0;
    float center_z = 0;

    for(auto& p : anchor_points) {
        center_x += p.x;
        center_z += p.z;
    }

    center_x /= static_cast<float>(anchor_points.size());
    center_z /= static_cast<float>(anchor_points.size());

    return {center_x, center_z};
}

glm::vec4 get_anchor_min_max(const std::vector<glm::vec3>& anchor_points) {
    float min_x = FLT_MAX;
    float min_z = FLT_MAX;
    float max_x = -FLT_MAX;
    float max_z = -FLT_MAX;

    for(auto& p : anchor_points) {
        min_x = std::min(min_x, p.x);
        max_x = std::max(max_x, p.x);
        min_z = std::min(min_z, p.z);
        max_z = std::max(max_z, p.z);
    }

    return {min_x, min_z, max_x, max_z};
}