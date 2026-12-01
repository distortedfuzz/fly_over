#include "user_input.h"
#include <algorithm>
#include <cmath>


void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    auto* state = static_cast<program_state*>(glfwGetWindowUserPointer(window));
    state->mouse.update(static_cast<float>(xpos), static_cast<float>(ypos));
}


void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    auto* state = static_cast<program_state*>(glfwGetWindowUserPointer(window));
    if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        state->mouse.left_button_pressed = true;
    }

    if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
        state->mouse.right_button_pressed = true;
    }

    if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
        state->mouse.left_button_pressed = false;
    }

    if(button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE) {
        state->mouse.right_button_pressed = false;
    }

}

void mouse_scroll_callback(GLFWwindow* window, double x_offset, double y_offset) {
    auto* state = static_cast<program_state*>(glfwGetWindowUserPointer(window));

    state->tp_distance -= static_cast<float>(y_offset) * state->tp_distance * 0.1f;
    state->tp_distance = std::clamp(state->tp_distance, 14000.0f, 100000.0f);
}


void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if(action != GLFW_PRESS) return;
    auto* state = static_cast<program_state*>(glfwGetWindowUserPointer(window));

    switch(key) {
        case GLFW_KEY_J: state->segment_sample_frequency--; break;
        case GLFW_KEY_K: state->segment_sample_frequency++; break;
        case GLFW_KEY_L: state->wire_frame = !state->wire_frame; break;
        case GLFW_KEY_O: state->prev_render_mode(); break;
        case GLFW_KEY_P: state->next_render_mode(); break;
        case GLFW_KEY_ENTER: state->fullscreen = !state->fullscreen; break;
        case GLFW_KEY_I: state->height_scale += 5.0f; break;
        case GLFW_KEY_U: state->height_scale -= 5.0f; break;
        default: break;
    }

    state->height_scale = std::max(1.0f, std::min(state->height_scale, 100.0f));
    state->segment_sample_frequency = std::max(1, std::min(state->segment_sample_frequency, 10));
}


void handle_continuous_input(GLFWwindow *window, program_state &state, plane &plane, camera &camera, float delta_time) {
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) state.plane_speed += delta_time * 1e4f;
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) state.plane_speed -= delta_time * 1e4f;

    if(glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) plane.roll(-delta_time);
    if(glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) plane.roll(delta_time);

    if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS &&
       glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS) {
        plane.yaw(state.mouse.dx * state.mouse.sensitivity * delta_time);
        plane.pitch(state.mouse.dy * state.mouse.sensitivity * delta_time);
    }

    state.plane_speed = std::max(0.0f, state.plane_speed);
    plane.move_forward(state.plane_speed * delta_time);

    if(state.mouse.right_button_pressed) {
        state.tp_yaw += state.mouse.dx * state.mouse.sensitivity * delta_time;
        state.tp_pitch += state.mouse.dy * state.mouse.sensitivity * delta_time;
    }

    glm::vec3 orbit_offset = glm::vec3(
        std::sin(state.tp_yaw) * std::cos(state.tp_pitch),
        std::sin(state.tp_pitch),
        std::cos(state.tp_yaw) * std::cos(state.tp_pitch)
    );
    camera.position = plane.position + plane.orientation * orbit_offset * state.tp_distance;
}