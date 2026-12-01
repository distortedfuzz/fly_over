#include "shader.h"
#include <fstream>
#include <sstream>
#include <glm/gtc/type_ptr.hpp>
#include <vector>


shader::shader(const std::string &vertex_shader_path,
                const std::string &fragment_shader_path,
                const std::string& geometry_shader_path) {

    // compile shaders
    GLuint vertex_shader = compile_stage(vertex_shader_path, GL_VERTEX_SHADER);
    GLuint fragment_shader = compile_stage(fragment_shader_path, GL_FRAGMENT_SHADER);

    // geometry shader (optional)
    GLuint geometry_shader = 0;
    if (!geometry_shader_path.empty()) {
        geometry_shader = compile_stage(geometry_shader_path, GL_GEOMETRY_SHADER);
    }

    // link shaders
    id = glCreateProgram();
    glAttachShader(id, vertex_shader);
    glAttachShader(id, fragment_shader);
    if (geometry_shader != 0) {
        glAttachShader(id, geometry_shader);
    }
    glLinkProgram(id);

    // clean up shaders
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    if (geometry_shader != 0) {
        glDeleteShader(geometry_shader);
    }

}

shader::shader(compute, const std::string& compute_shader_path) {

    // compile shader
    GLuint compute_shader = compile_stage(compute_shader_path, GL_COMPUTE_SHADER);

    // link shader
    id = glCreateProgram();
    glAttachShader(id, compute_shader);
    glLinkProgram(id);

    // clean up shader
    glDeleteShader(compute_shader);
}


shader::~shader() {
    glDeleteProgram(id);
}

void shader::use_shader() const {
    glUseProgram(id);
}

void shader::dispatch_compute(GLuint gx, GLuint gy, GLuint gz) const {
    glUseProgram(id);
    glDispatchCompute(gx, gy, gz);
}

void shader::set_uniform(const std::string& name, const int value) const {
    glUniform1i(glGetUniformLocation(id, name.c_str()), value);
}

void shader::set_uniform(const std::string& name, const float value) const {
    glUniform1f(glGetUniformLocation(id, name.c_str()), value);
}

void shader::set_uniform(const std::string& name, const glm::vec2& value) const {
    glUniform2fv(glGetUniformLocation(id, name.c_str()), 1, glm::value_ptr(value));
}

void shader::set_uniform(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(id, name.c_str()), 1, glm::value_ptr(value));
}

void shader::set_uniform(const std::string& name, const glm::vec4& value) const {
    glUniform4fv(glGetUniformLocation(id, name.c_str()), 1, glm::value_ptr(value));
}

void shader::set_uniform(const std::string& name, const glm::mat3& value) const {
    glUniformMatrix3fv(glGetUniformLocation(id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

void shader::set_uniform(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}

GLuint shader::compile_stage(const std::string& shader_path, GLenum shader_type) {

    // read shader source from file
    std::ifstream shader_file(shader_path);
    if (!shader_file.is_open()) {
        throw std::runtime_error("Failed to open shader file: " + shader_path);
    }

    std::stringstream shader_source_stream;
    shader_source_stream << shader_file.rdbuf();
    std::string shader_source = shader_source_stream.str();
    const char* shader_source_c_str = shader_source.c_str();

    // create and compile shader
    GLuint shader_stage = glCreateShader(shader_type);
    glShaderSource(shader_stage, 1, &shader_source_c_str, nullptr);
    glCompileShader(shader_stage);

    return shader_stage;
}
