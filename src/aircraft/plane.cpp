#include "plane.h"


plane::plane() {
    position = glm::vec3(0.0f, 0.0f, 0.0f);
    orientation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
}

plane::plane(const glm::vec3 &position) {
    this->position = position;
    orientation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
}


void plane::move_forward(float distance) {
    glm::vec3 forward_direction = orientation * glm::vec3(0, 0, -1);
    position += forward_direction * distance;
}


void plane::yaw(float angle) {
    glm::vec3 up_local = glm::vec3(0, 1, 0);
    glm::vec3 up_world = orientation * up_local;

    glm::quat yaw_rotation = glm::angleAxis(angle, up_world);
    orientation = yaw_rotation * orientation;

    orientation = glm::normalize(orientation);
}

void plane::pitch(float angle) {
    glm::vec3 right_local = glm::vec3(1, 0, 0);
    glm::vec3 right_world = orientation * right_local;

    glm::quat pitch_rotation = glm::angleAxis(angle, right_world);
    orientation = pitch_rotation * orientation;

    orientation = glm::normalize(orientation);
}

void plane::roll(float angle) {
    glm::vec3 forward_local = glm::vec3(0, 0, -1);
    glm::vec3 forward_world = orientation * forward_local;

    glm::quat roll_rotation = glm::angleAxis(angle, forward_world);
    orientation = roll_rotation * orientation;

    orientation = glm::normalize(orientation);
}

