#ifndef SURFACE_GENERATION_SHADER_H
#define SURFACE_GENERATION_SHADER_H
#include <GL/glew.h>
#include <string>
#include <glm/fwd.hpp>

class shader {

public:
    GLuint id = 0;

    shader(const std::string& vertex_shader_path,
            const std::string& fragment_shader_path,
            const std::string& geometry_shader_path = "");

    struct compute {};
    shader(compute, const std::string& compute_shader_path);

    ~shader();

    shader(const shader&) = delete;
    shader& operator = (const shader&) = delete;
    shader(shader&&) = delete;
    shader& operator = (shader&&) = delete;

    void use_shader() const;
    void dispatch_compute(GLuint groups_x, GLuint groups_y = 1, GLuint groups_z = 1) const;

    void set_uniform(const std::string& name, int value) const;
    void set_uniform(const std::string& name, float value) const;
    void set_uniform(const std::string& name, const glm::vec2& value) const;
    void set_uniform(const std::string& name, const glm::vec3& value) const;
    void set_uniform(const std::string& name, const glm::vec4& value) const;
    void set_uniform(const std::string& name, const glm::mat3& value) const;
    void set_uniform(const std::string& name, const glm::mat4& value) const;

private:
    static GLuint compile_stage(const std::string& shader_path, GLenum shader_type);
};


#endif //SURFACE_GENERATION_SHADER_H