#ifndef TERRAIN_GENERATOR_HDR_TEXTURE_H
#define TERRAIN_GENERATOR_HDR_TEXTURE_H
#include <GL/glew.h>
#include <glm/glm.hpp>

GLuint load_hdr_texture(const char* path);

glm::vec3 find_sun_direction(GLuint hdr_tex);

#endif