#ifndef SURFACE_GENERATION_PROGRAM_MANAGEMENT_H
#define SURFACE_GENERATION_PROGRAM_MANAGEMENT_H
#include <GLFW/glfw3.h>
#include <string>


GLFWwindow* init_opengl_window(int width, int height, const std::string &title);

void create_hdr_frame_buffer(int width, int height,
                                GLuint &hdr_buffer,
                                GLuint &hdr_texture,
                                GLuint &hdr_depth_buffer);

void resize_frame_buffer(int width, int height,
                            GLuint &hdr_buffer,
                            GLuint &hdr_texture,
                            GLuint &hdr_depth_buffer);

#endif //SURFACE_GENERATION_PROGRAM_MANAGEMENT_H