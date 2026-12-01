#ifndef TERRAIN_GENERATOR_PLANE_H
#define TERRAIN_GENERATOR_PLANE_H
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>


class plane {

public:

    plane();
    plane(const glm::vec3 &position);

    glm::vec3 position{};
    glm::quat orientation{};

    void move_forward(float distance);

    void yaw(float angle);
    void pitch(float angle);
    void roll(float angle);

};



#endif //TERRAIN_GENERATOR_PLANE_H