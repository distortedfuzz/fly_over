#ifndef TERRAIN_GENERATOR_RAIN_H
#define TERRAIN_GENERATOR_RAIN_H
#include <GL/glew.h>
#include <glm/glm.hpp>
#include "../core/shader.h"
#include <memory>
#include "../core/texture.h"


class rain {
public:
    rain(int particle_count, float rain_cube_size);
    ~rain();

    void update(float delta_time,
                const glm::vec3& camera_position,
                const glm::mat4& view_projection,
                GLuint depth_texture);

    void draw(const glm::vec3 &camera_position,
                const glm::mat4 &projection_matrix,
                const glm::mat4 &view_matrix) const;

private:
    int particle_count;
    float rain_cube_size;

    texture sprite_texture;
    float hit_duration = 0.06f;

    GLuint ssbo = 0;
    GLuint vao  = 0;

    // compute shader
    std::unique_ptr<shader> update_shader;
    // vertex, geometry, fragment shader
    std::unique_ptr<shader> render_shader;
};


#endif //TERRAIN_GENERATOR_RAIN_H