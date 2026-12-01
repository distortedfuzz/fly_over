#include "rain.h"
#include <vector>
#include <random>

struct rain_particle {
    glm::vec3 position;
    float speed;
    // the states go loke this:
    // 0 -> live, 1 -> hit, 2 -> dead
    uint32_t state;
    uint32_t rng_seed;
    float animation_time;
    float padding;
};


rain::rain(int particle_count, float rain_cube_size) {
    this->particle_count = particle_count;
    this->rain_cube_size = rain_cube_size;

    update_shader = std::make_unique<shader>(shader::compute{}, "../src/shaders/rain_update.comp");
    render_shader = std::make_unique<shader>("../src/shaders/rain_vertex.glsl",
                                             "../src/shaders/rain_fragment.glsl",
                                             "../src/shaders/rain_geometry.glsl");

    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_real_distribution<float> pos_dist(-rain_cube_size * 0.5f, rain_cube_size * 0.5f);
    std::uniform_real_distribution<float> speed_dist(0.6f, 1.0f);

    std::vector<rain_particle> particles(particle_count);

    for (int i = 0; i < particle_count; i++) {
        particles[i].position = glm::vec3(pos_dist(rng), pos_dist(rng), pos_dist(rng));
        float fall_seconds = 3.0f;
        particles[i].speed = speed_dist(rng) * (rain_cube_size / fall_seconds);
        particles[i].state = 0;
        particles[i].animation_time = 0.0f;
        particles[i].rng_seed = rng();
        particles[i].padding = 0.0f;
    }


    glGenBuffers(1, &ssbo);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
    glBufferData(GL_SHADER_STORAGE_BUFFER,
                 static_cast<GLsizeiptr>(particles.size() * sizeof(rain_particle)),
                 particles.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

    glGenVertexArrays(1, &vao);

    sprite_texture.load("../textures/Splash.png");
}


rain::~rain() {
    glDeleteBuffers(1, &ssbo);
    glDeleteVertexArrays(1, &vao);
}


void rain::update(float delta_time,
                  const glm::vec3& camera_position,
                  const glm::mat4& view_projection,
                  GLuint depth_texture) {
    update_shader->use_shader();
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, depth_texture);
    update_shader->set_uniform("depth_texture", 0);

    update_shader->set_uniform("delta_time", delta_time);
    update_shader->set_uniform("cube_size", rain_cube_size);
    update_shader->set_uniform("hit_duration", hit_duration);
    update_shader->set_uniform("camera_position", camera_position);
    update_shader->set_uniform("view_projection", view_projection);

    auto groups = static_cast<GLuint>((particle_count + 255) / 256);
    update_shader->dispatch_compute(groups, 1, 1);

    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}

void rain::draw(const glm::vec3 &camera_position,
            const glm::mat4 &projection_matrix,
            const glm::mat4 &view_matrix) const {

    render_shader->use_shader();
    render_shader->set_uniform("view_projection", projection_matrix * view_matrix);
    render_shader->set_uniform("camera_position", camera_position);
    render_shader->set_uniform("half_size", glm::vec2(60.0f, 100.0f));
    render_shader->set_uniform("hit_duration", hit_duration);

    sprite_texture.bind(0);
    render_shader->set_uniform("rain_sprite", 0);

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
    glBindVertexArray(vao);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    glDrawArrays(GL_POINTS, 0, particle_count);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glBindVertexArray(0);
}
