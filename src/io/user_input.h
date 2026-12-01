#ifndef SURFACE_GENERATION_USER_INPUT_H
#define SURFACE_GENERATION_USER_INPUT_H
#include <GLFW/glfw3.h>
#include "../core/camera.h"
#include "../aircraft/plane.h"

enum class RENDER_MODE {
    SHADED,
    ALBEDO,
    NORMALS
};


struct mouse_state {
    float x = 0.0f;
    float y = 0.0f;
    float dx = 0.0f;
    float dy = 0.0f;

    bool left_button_pressed = false;
    bool right_button_pressed = false;

    float sensitivity = 0.5f;

    void update(float new_x, float new_y) {
        dx = new_x - x;
        dy = new_y - y;
        x = new_x;
        y = new_y;
    }

    void reset_delta() {
        dx = 0.0f;
        dy = 0.0f;
    }
};



struct program_state {
    mouse_state mouse;
    glm::vec3 light_direction = glm::normalize(glm::vec3(0.0, cos(glm::radians(45.0)),
                                                            -sin(glm::radians(45.0))));
    float plane_speed = 0.0f;
    float height_scale = 50.0f;
    float tp_yaw = 0.0f;
    float tp_pitch = 0.3f;
    float tp_distance = 40000.0f;
    RENDER_MODE render_mode = RENDER_MODE::SHADED;
    int segment_sample_frequency = 10;
    bool wire_frame = false;
    bool fullscreen = false;

    void rotate_light_direction(float angle) {
        float rotation_angle = glm::radians(angle);
        glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), rotation_angle, glm::vec3(0, 1, 0));
        light_direction = glm::normalize(glm::vec3(rotation * glm::vec4(light_direction, 0.0f)));
    }

    void prev_render_mode() {
        render_mode = static_cast<RENDER_MODE>(std::max(static_cast<int>(render_mode) - 1, 0));
    }

    void next_render_mode() {
        render_mode = static_cast<RENDER_MODE>(std::min(static_cast<int>(render_mode) + 1, 2));
    }
};


void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);

void mouse_scroll_callback(GLFWwindow* window, double x_offset, double y_offset);

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

void handle_continuous_input(GLFWwindow* window, program_state &state, plane &plane, camera &camera, float delta_time);

#endif //SURFACE_GENERATION_USER_INPUT_H