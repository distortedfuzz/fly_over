#include "flat_plane.h"
#include "../math/math_utils.h"

flat_plane_data::flat_plane_data(int row_count, int col_count, float height,
                                    glm::vec3 corner1, glm::vec3 corner2,
                                    glm::vec3 corner3, glm::vec3 corner4,
                                    glm::vec3 normal) {

    this->corner1 = corner1 + glm::vec3(0.0, height, 0.0);
    this->corner2 = corner2 + glm::vec3(0.0, height, 0.0);
    this->corner3 = corner3 + glm::vec3(0.0, height, 0.0);
    this->corner4 = corner4 + glm::vec3(0.0, height, 0.0);


    this->row_count = row_count;
    this->col_count = col_count;
    this->normal = normal;

    glm::vec3 corner_diff_lateral = this->corner2 - this->corner1;
    glm::vec3 corner_diff_vertical = this->corner3 - this->corner1;

    auto* self = this;

    std::vector<glm::vec3> all_points(row_count * col_count, glm::vec3(0.0f));

#pragma omp parallel for default(none) shared(all_points, row_count, col_count, corner1, corner_diff_vertical,\
    corner_diff_lateral, height, self)
    for (int i = 0; i < col_count; i++) {
        glm::vec3 row_start_point = this->corner1 + corner_diff_vertical *
                                    static_cast<float>(i) / static_cast<float>(col_count - 1);
        for (int j = 0; j < row_count; j++) {
            glm::vec3 point = row_start_point + corner_diff_lateral *
                                static_cast<float>(j) / static_cast<float>(row_count - 1);

            all_points[i * row_count + j] = point;
        }

    }

    this->vertices = std::move(all_points);


    this->indices.resize((row_count - 1) * (col_count - 1) * 2 * 3);
    int index_stride = (col_count - 1) * 2 * 3;
    int normal_stride = (col_count - 1) * 2;

    this->normals.resize(row_count * col_count, normal);


#pragma omp parallel for default(none) shared(row_count, col_count,\
    index_stride, normal_stride, self)
    for (int i = 0; i < row_count - 1; i++) {
        for (int j = 0; j < col_count - 1; j++) {
            self->indices[i * index_stride + j * 2 * 3 + 0] = i * col_count + j;
            self->indices[i * index_stride + j * 2 * 3 + 1] = (i + 1) * col_count + j;
            self->indices[i * index_stride + j * 2 * 3 + 2] = i * col_count + j + 1;


            self->indices[i * index_stride + j * 2 * 3 + 3] = (i + 1) * col_count + j;
            self->indices[i * index_stride + j * 2 * 3 + 4] = (i + 1) * col_count + j + 1;
            self->indices[i * index_stride + j * 2 * 3 + 5] = i * col_count + j + 1;

        }
    }

}