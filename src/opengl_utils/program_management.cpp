#include <GL/glew.h>
#include "program_management.h"


GLFWwindow* init_opengl_window(int width, int height, const std::string &title) {

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    glfwMakeContextCurrent(window);

    glewInit();
    glEnable(GL_DEPTH_TEST);

    return window;
}


void create_hdr_frame_buffer(int width, int height,
                                GLuint &hdr_buffer,
                                GLuint &hdr_texture,
                                GLuint &hdr_depth_buffer) {

    glGenFramebuffers(1, &hdr_buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, hdr_buffer);

    glGenTextures(1, &hdr_texture);
    glBindTexture(GL_TEXTURE_2D, hdr_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, hdr_texture, 0);

    glGenTextures(1, &hdr_depth_buffer);
    glBindTexture(GL_TEXTURE_2D, hdr_depth_buffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F, width, height, 0,
                 GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, hdr_depth_buffer, 0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void resize_frame_buffer(int width, int height,
                            GLuint &hdr_buffer,
                            GLuint &hdr_texture,
                            GLuint &hdr_depth_buffer) {

    glDeleteFramebuffers(1, &hdr_buffer);
    glDeleteTextures(1, &hdr_texture);
    glDeleteTextures(1, &hdr_depth_buffer);
    create_hdr_frame_buffer(width, height, hdr_buffer, hdr_texture, hdr_depth_buffer);

}