#ifndef SURFACE_GENERATION_CAMERA_H
#define SURFACE_GENERATION_CAMERA_H
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>


class camera {

public:

    camera();
    camera(const glm::vec3 &position);

    glm::vec3 position{};
    glm::quat orientation{};

    void move_forward(float distance);
    void move_backward(float distance);
    void move_left(float distance);
    void move_right(float distance);

    void yaw(float angle);
    void pitch(float angle);
    void roll(float angle);

    [[nodiscard]] glm::mat4 view_matrix() const;

};


#endif //SURFACE_GENERATION_CAMERA_H