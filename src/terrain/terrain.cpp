#include "terrain.h"
#include "../math/b_spline.h"
#include <vector>
#include <glm/glm.hpp>
#include "../math/math_utils.h"


base_terrain::base_terrain(const std::vector<glm::vec3> &anchor_points, uint32_t row_count, uint32_t col_count) {

    this->anchor_points = anchor_points;
    this->row_count = row_count;
    this->col_count = col_count;

}

terrain_mesh_data base_terrain::generate_terrain(int segment_sample_frequency) {

    int total_col_count = (static_cast<int>(col_count) - 3) * segment_sample_frequency + 1;
    int total_row_count = (static_cast<int>(row_count) - 3) * segment_sample_frequency + 1;

    std::vector<glm::vec3> intermediate_buffer(row_count * total_col_count, glm::vec3(0.0f));

#pragma omp parallel for default(none) shared(anchor_points, intermediate_buffer, col_count,\
    row_count, total_col_count, segment_sample_frequency)
    for (int i = 0; i < row_count; i++) {
        std::vector<glm::vec3> row_anchors(anchor_points.begin() + i * col_count,
                                           anchor_points.begin() + i * col_count + col_count);
        b_spline spline(row_anchors);
        std::vector<glm::vec3> sampled_points = spline.sample_points(segment_sample_frequency);

        for (int k = 0; k < sampled_points.size(); k++) {
            intermediate_buffer[i * total_col_count + k] = sampled_points[k];
        }
    }

    std::vector<glm::vec3> all_points(total_col_count * total_row_count, glm::vec3(0.0f));

#pragma omp parallel for default(none) shared(intermediate_buffer, all_points, row_count, total_col_count,\
    total_row_count, segment_sample_frequency)
    for (int i = 0; i < total_col_count; i++) {
        std::vector<glm::vec3> col_anchors;
        for (int j = 0; j < row_count; j++) {
            col_anchors.push_back(intermediate_buffer[j * total_col_count + i]);
        }

        b_spline spline(col_anchors);
        std::vector<glm::vec3> sampled_points = spline.sample_points(segment_sample_frequency);

        for (int k = 0; k < sampled_points.size(); k++) {
            all_points[k * total_col_count + i] = sampled_points[k];
        }
    }

    terrain_mesh_data mesh_data;
    mesh_data.vertices = std::move(all_points);

    mesh_data.uvs.resize(mesh_data.vertices.size());
#pragma omp parallel for default(none) shared(total_col_count, total_row_count, mesh_data)
    for (int i = 0; i < total_row_count; i++) {
        for (int j = 0; j < total_col_count; j++) {
            float u = static_cast<float>(j) / static_cast<float>(total_col_count - 1);
            float v = static_cast<float>(i) / static_cast<float>(total_row_count - 1);
            mesh_data.uvs[i * total_col_count + j] = glm::vec2(u, v);
        }
    }

    std::vector<glm::vec3> triangle_normals((total_row_count - 1) * (total_col_count - 1) * 2,
                                            glm::vec3(0.0f));

    mesh_data.indices.resize((total_row_count - 1) * (total_col_count - 1) * 2 * 3);
    int index_stride = (total_col_count - 1) * 2 * 3;
    int normal_stride = (total_col_count - 1) * 2;

#pragma omp parallel for default(none) shared(total_col_count, total_row_count,\
    mesh_data, index_stride, normal_stride, triangle_normals)
    for (int i = 0; i < total_row_count - 1; i++) {
        for (int j = 0; j < total_col_count - 1; j++) {
            mesh_data.indices[i * index_stride + j * 2 * 3 + 0] = i * total_col_count + j;
            mesh_data.indices[i * index_stride + j * 2 * 3 + 1] = (i + 1) * total_col_count + j;
            mesh_data.indices[i * index_stride + j * 2 * 3 + 2] = i * total_col_count + j + 1;

            glm::vec3 normal1 = get_tri_normal(mesh_data.vertices[i * total_col_count + j],
                                                mesh_data.vertices[(i + 1) * total_col_count + j],
                                                mesh_data.vertices[i * total_col_count + j + 1]);

            triangle_normals[i * normal_stride + j * 2] = normal1;

            mesh_data.indices[i * index_stride + j * 2 * 3 + 3] = (i + 1) * total_col_count + j;
            mesh_data.indices[i * index_stride + j * 2 * 3 + 4] = (i + 1) * total_col_count + j + 1;
            mesh_data.indices[i * index_stride + j * 2 * 3 + 5] = i * total_col_count + j + 1;

            glm::vec3 normal2 = get_tri_normal(mesh_data.vertices[(i + 1) * total_col_count + j],
                                                mesh_data.vertices[(i + 1) * total_col_count + j + 1],
                                                mesh_data.vertices[i * total_col_count + j + 1]);

            triangle_normals[i * normal_stride + j * 2 + 1] = normal2;
        }
    }

    std::vector<glm::vec3> vertex_normals(mesh_data.vertices.size(), glm::vec3(0.0f));

#pragma omp parallel for default(none) shared(vertex_normals, triangle_normals, total_col_count, total_row_count, normal_stride)
    for(int i = 0; i < total_row_count; i++) {
        for(int j = 0; j < total_col_count; j++) {
            glm::vec3 normal_sum(0.0f);


            if(i > 0 && j > 0) {
                normal_sum += triangle_normals[(i-1) * normal_stride + (j-1) * 2];
                normal_sum += triangle_normals[(i-1) * normal_stride + (j-1) * 2 + 1];
            }

            if(i < total_row_count - 1 && j < total_col_count - 1) {
                normal_sum += triangle_normals[i * normal_stride + j * 2];
                normal_sum += triangle_normals[i * normal_stride + j * 2 + 1];
            }

            if(i > 0 && j < total_col_count - 1) {
                normal_sum += triangle_normals[(i-1) * normal_stride + j * 2];
            }

            if(i < total_row_count - 1 && j > 0) {
                normal_sum += triangle_normals[i * normal_stride + (j-1) * 2 + 1];
            }

            vertex_normals[i * total_col_count + j] = glm::normalize(normal_sum);
        }
    }

    mesh_data.normals = std::move(vertex_normals);

    return mesh_data;
}