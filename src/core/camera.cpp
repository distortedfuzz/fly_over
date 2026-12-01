#include "camera.h"

camera::camera() {
    position = glm::vec3(0.0f, 0.0f, 0.0f);
    orientation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
}

camera::camera(const glm::vec3 &position) {
    this->position = position;
    orientation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
}


void camera::move_forward(float distance) {
    glm::vec3 forward_direction = orientation * glm::vec3(0, 0, -1);
    position += forward_direction * distance;
}

void camera::move_backward(float distance) {
    glm::vec3 backward_direction = orientation * glm::vec3(0, 0, 1);
    position += backward_direction * distance;
}

void camera::move_left(float distance) {
    glm::vec3 left_direction = orientation * glm::vec3(-1, 0, 0);
    position += left_direction * distance;
}

void camera::move_right(float distance) {
    glm::vec3 right_direction = orientation * glm::vec3(1, 0, 0);
    position += right_direction * distance;
}

void camera::yaw(float angle) {
    glm::vec3 up_local = glm::vec3(0, 1, 0);
    glm::vec3 up_world = orientation * up_local;

    glm::quat yaw_rotation = glm::angleAxis(angle, up_world);
    orientation = yaw_rotation * orientation;

    orientation = glm::normalize(orientation);
}

void camera::pitch(float angle) {
    glm::vec3 right_local = glm::vec3(1, 0, 0);
    glm::vec3 right_world = orientation * right_local;

    glm::quat pitch_rotation = glm::angleAxis(angle, right_world);
    orientation = pitch_rotation * orientation;

    orientation = glm::normalize(orientation);
}

void camera::roll(float angle) {
    glm::vec3 forward_local = glm::vec3(0, 0, -1);
    glm::vec3 forward_world = orientation * forward_local;

    glm::quat roll_rotation = glm::angleAxis(angle, forward_world);
    orientation = roll_rotation * orientation;

    orientation = glm::normalize(orientation);
}


glm::mat4 camera::view_matrix () const {
    glm::mat4 model_matrix = glm::translate(glm::mat4(1.0f), position) * glm::mat4_cast(orientation);

    glm::mat4 view_matrix = glm::inverse(model_matrix);

    return view_matrix;
}