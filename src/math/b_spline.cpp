#include "b_spline.h"

b_spline::b_spline(const std::vector<glm::vec3> &points) {
    this->points = points;
}

void b_spline::add_point(const glm::vec3 &point) {
    points.push_back(point);
}


std::vector<glm::vec3> b_spline::sample_points(int segment_sample_frequency) const {

    std::vector<glm::vec3> sampled_points;

    for (int i = 0; i < points.size() - 3; i++) {

        glm::vec4 Gx(points[i].x, points[i+1].x, points[i+2].x, points[i+3].x);
        glm::vec4 Gy(points[i].y, points[i+1].y, points[i+2].y, points[i+3].y);
        glm::vec4 Gz(points[i].z, points[i+1].z, points[i+2].z, points[i+3].z);

        glm::vec4 Cx = M * Gx;
        glm::vec4 Cy = M * Gy;
        glm::vec4 Cz = M * Gz;

        float t_offset = 1.0f / static_cast<float>(segment_sample_frequency);
        for (int j = 0; j < segment_sample_frequency; j++) {
            float t = static_cast<float>(j) * t_offset;
            glm::vec4 T(t*t*t, t*t, t, 1.0f);
            glm::vec3 point(glm::dot(T, Cx), glm::dot(T, Cy), glm::dot(T, Cz));
            sampled_points.emplace_back(point);
        }
    }

    int last = static_cast<int>(points.size()) - 1;
    glm::vec4 Gx(points[last-3].x, points[last-2].x, points[last-1].x, points[last].x);
    glm::vec4 Gy(points[last-3].y, points[last-2].y, points[last-1].y, points[last].y);
    glm::vec4 Gz(points[last-3].z, points[last-2].z, points[last-1].z, points[last].z);

    glm::vec4 Cx = M * Gx;
    glm::vec4 Cy = M * Gy;
    glm::vec4 Cz = M * Gz;

    glm::vec4 T(1.0f, 1.0f, 1.0f, 1.0f);
    sampled_points.emplace_back(glm::dot(T, Cx), glm::dot(T, Cy), glm::dot(T, Cz));

    return sampled_points;
}
