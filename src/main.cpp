#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "terrain/terrain.h"
#include "terrain/heightmap.h"
#include "core/mesh.h"
#include "core/shader.h"
#include <glm/gtc/matrix_transform.hpp>
#include "opengl_utils/program_management.h"
#include "io/user_input.h"
#include "core/camera.h"
#include "math/math_utils.h"
#include <algorithm>
#include <iostream>
#include "env_mapping/hdr_texture.h"
#include "env_mapping/full_screen_quad.h"
#include "core/texture.h"
#include "flat_plane/flat_plane.h"
#include "aircraft/plane.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "rain/rain.h"

int main() {

    GLFWwindow* window = init_opengl_window(800, 600, "terrain_renderer");

    program_state state;
    glfwSetWindowUserPointer(window, &state);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetScrollCallback(window, mouse_scroll_callback);
    glfwSetKeyCallback(window, key_callback);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    heightmap hmap("../models/terrains/n36_e029_1arc_v3.dt2");
    std::vector<glm::vec3> anchor_points = hmap.get_points();

    GLuint hdr_buffer, hdr_texture, hdr_depth_buffer;
    create_hdr_frame_buffer(800, 600, hdr_buffer, hdr_texture, hdr_depth_buffer);

    GLuint env_texture = load_hdr_texture("../textures/qwantani_sunset_puresky_4k.hdr");
    full_screen_quad env_quad;
    env_quad.init();

    shader environment_shader("../src/shaders/environment_vertex.glsl",
                    "../src/shaders/environment_fragment.glsl");

    shader tonemap_shader("../src/shaders/environment_vertex.glsl",
                "../src/shaders/tonemap_fragment.glsl");

    GLuint cubemap;
    glGenTextures(1, &cubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
    for (int i = 0; i < 6; ++i) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA16F,
                     1024, 1024, 0, GL_RGBA, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    int used_rows = 0, used_cols = 0;
    for(int i = 0; i < hmap.dimensions.y; i += 20) used_rows++;
    for(int j = 0; j < hmap.dimensions.x; j += 20) used_cols++;

    base_terrain terrain(anchor_points, used_rows, used_cols);
    terrain_mesh_data mesh_data = terrain.generate_terrain(4);


    mesh terrain_mesh;
    terrain_mesh.set_data(mesh_data.vertices, mesh_data.normals, mesh_data.uvs, mesh_data.indices);


    shader terrain_shader("../src/shaders/terrain_tex_vertex.glsl",
                        "../src/shaders/terrain_tex_fragment.glsl");

    std::vector<float> heights;
    for(auto& vertex : mesh_data.vertices) {
        heights.push_back(vertex.y);
    }
    std::ranges::sort(heights.begin(), heights.end());

    float min_height = heights[0];
    float max_height = heights[heights.size() - 1];
    float p40 = heights[static_cast<size_t>(static_cast<float>(heights.size()) * 0.40f)];
    float p30 = heights[static_cast<size_t>(static_cast<float>(heights.size()) * 0.35f)];
    float p60 = heights[static_cast<size_t>(static_cast<float>(heights.size()) * 0.60f)];
    float p80 = heights[static_cast<size_t>(static_cast<float>(heights.size()) * 0.80f)];
    float p98 = heights[static_cast<size_t>(static_cast<float>(heights.size()) * 0.98f)];


    glm::mat4 model = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 50.0f, 1.0f));
    glm::mat3 normal_matrix = glm::transpose(glm::inverse(glm::mat3(model)));

    terrain_shader.use_shader();
    terrain_shader.set_uniform("min_height", min_height);
    terrain_shader.set_uniform("max_height", max_height);
    terrain_shader.set_uniform("p40", p40);
    terrain_shader.set_uniform("p60", p60);
    terrain_shader.set_uniform("p80", p80);
    terrain_shader.set_uniform("p98", p98);
    terrain_shader.set_uniform("height_scale", 50.0f);
    terrain_shader.set_uniform("mode", 2);
    terrain_shader.set_uniform("model", model);
    terrain_shader.set_uniform("normal_matrix", normal_matrix);

    texture shore_tex, grass_tex, rock_tex, snow_tex;
    shore_tex.load("../textures/shore_diff_2k.jpg");
    grass_tex.load("../textures/grass_diff_2k.jpg");
    rock_tex.load("../textures/rock_diff_2k.jpg");
    snow_tex.load("../textures/snow_diff_2k.jpg");


    glm::vec4 anchor_min_max = get_anchor_min_max(anchor_points);
    float min_x = anchor_min_max.x;
    float min_z = anchor_min_max.y;
    float max_x = anchor_min_max.z;
    float max_z = anchor_min_max.w;

    glm::vec2 center = get_anchor_center(anchor_points);
    float center_x = center.x;
    float center_z = center.y;

    glm::vec3 start_position = glm::vec3(min_x, 200000.f, min_z);
    glm::vec3 terrain_center = glm::vec3(center_x, 200000.f, center_z);
    glm::vec3 default_forward = glm::vec3(0, 0, -1);
    glm::vec3 forward = glm::normalize(terrain_center - start_position);
    float cos_angle = glm::dot(default_forward, forward);
    glm::vec3 axis = glm::cross(default_forward, forward);

    camera camera(start_position);
    camera.orientation = glm::normalize(glm::quat(1.0f + cos_angle, axis.x, axis.y, axis.z));

    float delta_time = 0.0f;
    float last_time = 0.0f;
    float current_time = 0.0f;
    bool prev_fullscreen = false;
    int prev_segment_sample_frequency = 4;

    flat_plane_data water_plane_data(100, 100, state.height_scale * p30,
    glm::vec3(min_x, 0.0f, min_z),
    glm::vec3(max_x, 0.0f, min_z),
    glm::vec3(min_x, 0.0f, max_z),
    glm::vec3(max_x, 0.0f, max_z),
    glm::vec3(0.0f, 1.0f, 0.0f));

    mesh water_mesh;
    water_mesh.set_data(water_plane_data.vertices, water_plane_data.normals, water_plane_data.indices);

    shader water_shader("../src/shaders/water_vertex.glsl",
                        "../src/shaders/water_fragment.glsl");


    obj_mesh_data body_obj = parse_obj_file("../models/meshes/plane_body.obj");
    obj_mesh_data cable_obj = parse_obj_file("../models/meshes/plane_cable.obj");
    obj_mesh_data cockpit_obj = parse_obj_file("../models/meshes/plane_glass.obj");
    obj_mesh_data propeller_obj = parse_obj_file("../models/meshes/plane_helix.obj");


    mesh body_mesh, cable_mesh, cockpit_mesh, propeller_mesh;
    body_mesh.set_data(body_obj);
    cable_mesh.set_data(cable_obj);
    cockpit_mesh.set_data(cockpit_obj);
    propeller_mesh.set_data(propeller_obj);

    glm::mat4 body_transformation = glm::mat4(1.0f);
    glm::mat4 cable_transformation = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 3.644f, -10.638f));
    glm::mat4 cockpit_transformation = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.733f, -1.489f));
    glm::mat4 propeller_transformation = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 13.719f));

    float propeller_angle = 0.0f;

    texture plane_base_texture, plane_helix_texture;
    plane_base_texture.load("../textures/plane_base_albedo.jpg");
    plane_helix_texture.load("../textures/plane_helix_albedo.jpg");

    shader plane_shader("../src/shaders/plane_vertex.glsl",
                    "../src/shaders/plane_fragment.glsl");

    shader cockpit_shader("../src/shaders/plane_vertex.glsl",
                "../src/shaders/cockpit_fragment.glsl");


    plane plane(start_position);
    plane.orientation = glm::normalize(glm::quat(1.0f + cos_angle, axis.x, axis.y, axis.z));

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow* w, int width, int height) {
        glViewport(0, 0, width, height);
    });

    double fps_last_time = glfwGetTime();
    int fps_frame_count = 0;
    int prev_width = 800, prev_height = 600;

    shader hdr_to_cubemap(shader::compute{}, "../src/shaders/hdr_cubemap_compute.comp");
    float noise_scale = 2.3f;
    auto noise_offset = glm::vec3(0.0f);
    int num_octaves = 4;
    int noise_conversion = 1;
    float coverage = 0.68f;
    float density_scale = 15.0f;
    float cloud_bottom = 0.5f;
    float cloud_top = 4.0f;
    int cloud_steps = 64;
    int light_steps = 6;
    float max_march = 1.5f;
    glm::vec3 sun_color = glm::vec3(1.0f, 0.95f, 0.9f);

    glm::vec3 sun_direction = find_sun_direction(env_texture);

    auto calculate_clouds = [&]() {
        hdr_to_cubemap.use_shader();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, env_texture);
        hdr_to_cubemap.set_uniform("equirectangular_map", 0);
        hdr_to_cubemap.set_uniform("face_size", 1024);
        hdr_to_cubemap.set_uniform("noise_offset", noise_offset);
        hdr_to_cubemap.set_uniform("noise_scale", noise_scale);
        hdr_to_cubemap.set_uniform("num_octaves", num_octaves);
        hdr_to_cubemap.set_uniform("noise_conversion", noise_conversion);
        hdr_to_cubemap.set_uniform("coverage", coverage);
        hdr_to_cubemap.set_uniform("density_scale", density_scale);
        hdr_to_cubemap.set_uniform("cloud_bottom", cloud_bottom);
        hdr_to_cubemap.set_uniform("cloud_top", cloud_top);
        hdr_to_cubemap.set_uniform("cloud_steps", cloud_steps);
        hdr_to_cubemap.set_uniform("light_steps", light_steps);
        hdr_to_cubemap.set_uniform("max_march", max_march);
        hdr_to_cubemap.set_uniform("sun_direction", sun_direction);
        hdr_to_cubemap.set_uniform("sun_color", sun_color);

        glBindImageTexture(0, cubemap, 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);
        hdr_to_cubemap.dispatch_compute((1024 + 15) / 16, (1024 + 15) / 16, 6);
        glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    };

    calculate_clouds();

    rain rain_system(20000, 40000.0f);
    last_time = static_cast<float>(glfwGetTime());

    while(!glfwWindowShouldClose(window)) {

        glBindFramebuffer(GL_FRAMEBUFFER, hdr_buffer);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // finding delta time
        current_time = static_cast<float>(glfwGetTime());
        delta_time = current_time - last_time;
        last_time = current_time;

        // poll one time press and mouse events
        state.mouse.reset_delta();
        glfwPollEvents();

        // ImGUI calls per frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_FirstUseEver);
        ImGui::Begin("Cloud Controls");

        bool imgui_change = false;
        if (ImGui::SliderInt("OFF/ON", &noise_conversion, 0, 1)) imgui_change = true;
        if (ImGui::SliderFloat("Noise Scale", &noise_scale, 0.01f, 5.0f)) imgui_change = true;
        if (ImGui::SliderInt("Octaves", &num_octaves, 1, 8)) imgui_change = true;
        if (ImGui::SliderFloat("Coverage", &coverage, 0.0f, 1.0f)) imgui_change = true;
        if (ImGui::SliderFloat("Density", &density_scale, 0.0f, 30.0f)) imgui_change = true;
        if (ImGui::SliderInt("Cloud Steps", &cloud_steps, 8, 256)) imgui_change = true;
        if (ImGui::SliderInt("Light Steps", &light_steps, 1, 16)) imgui_change = true;
        if (ImGui::SliderFloat("Max March", &max_march, 0.5f, 10.0f)) imgui_change = true;
        if (ImGui::ColorEdit3("Sun Color", &sun_color.x)) imgui_change = true;

        ImGui::End();

        if (imgui_change) {
            calculate_clouds();
        }

        // fullscreen toggle
        if (state.fullscreen != prev_fullscreen) {

            if (state.fullscreen) {
                GLFWmonitor* monitor = glfwGetPrimaryMonitor();
                const GLFWvidmode* mode = glfwGetVideoMode(monitor);
                glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
            }else {
                glfwSetWindowMonitor(window, nullptr, 0, 0, 800, 600, 0);
            }

            prev_fullscreen = state.fullscreen;
        }

        // segment sample frequency toggle
        if (state.segment_sample_frequency != prev_segment_sample_frequency) {
            mesh_data = terrain.generate_terrain(state.segment_sample_frequency);
            std::cout << "Triangle count: " << mesh_data.indices.size() / 3 << std::endl;
            terrain_mesh.set_data(mesh_data.vertices, mesh_data.normals, mesh_data.uvs, mesh_data.indices);
            prev_segment_sample_frequency = state.segment_sample_frequency;
        }

        // handle continuous inputs like movement and orientation changes
        if (!ImGui::GetIO().WantCaptureMouse && !ImGui::GetIO().WantCaptureKeyboard) {
            handle_continuous_input(window, state, plane, camera, delta_time);
        }

        // compute MVP matrix
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f),
            static_cast<float>(width) / static_cast<float>(height), 100.0f, 1e8f);
        glm::vec3 plane_up = plane.orientation * glm::vec3(0, 1, 0);
        glm::mat4 view = glm::lookAt(camera.position, plane.position, plane_up);
        glm::mat4 MVP = projection * view;

        if (width != prev_width || height != prev_height) {
            resize_frame_buffer(width, height, hdr_buffer, hdr_texture, hdr_depth_buffer);
            prev_width = width;
            prev_height = height;
        }

        // draw the background environment quad first
        glDepthMask(GL_FALSE);
        environment_shader.use_shader();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
        environment_shader.set_uniform("hdr_map", 0);
        environment_shader.set_uniform("inv_projection", glm::inverse(projection));
        environment_shader.set_uniform("inv_view", glm::inverse(view));
        env_quad.draw();
        glDepthMask(GL_TRUE);


        // set the terrain shader values
        terrain_shader.use_shader();
        terrain_shader.set_uniform("MVP", MVP);
        terrain_shader.set_uniform("light_direction", state.light_direction);
        terrain_shader.set_uniform("height_scale", state.height_scale);
        shore_tex.bind(1);
        grass_tex.bind(2);
        rock_tex.bind(3);
        snow_tex.bind(4);
        terrain_shader.set_uniform("shore_tex", 1);
        terrain_shader.set_uniform("grass_tex", 2);
        terrain_shader.set_uniform("rock_tex", 3);
        terrain_shader.set_uniform("snow_tex", 4);

        glActiveTexture(GL_TEXTURE5);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);

        terrain_shader.set_uniform("hdr_env_map", 5);

        model = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, state.height_scale, 1.0f));
        normal_matrix = glm::transpose(glm::inverse(glm::mat3(model)));
        terrain_shader.set_uniform("model", model);
        terrain_shader.set_uniform("normal_matrix", normal_matrix);

        // shading mode toggle
        if (state.render_mode == RENDER_MODE::ALBEDO) {
            terrain_shader.set_uniform("mode", 1);
        } else if (state.render_mode == RENDER_MODE::SHADED) {
            terrain_shader.set_uniform("mode", 2);
        }else if (state.render_mode == RENDER_MODE::NORMALS) {
            terrain_shader.set_uniform("mode", 3);
        }


        // wireframe toggle
        if (state.wire_frame) {
            terrain_mesh.draw(true);
        }else {
            terrain_mesh.draw(false);
        }

        // draw water
        water_shader.use_shader();
        water_shader.set_uniform("MVP", MVP);
        water_shader.set_uniform("time", current_time);
        water_shader.set_uniform("height", p30 * state.height_scale);
        water_shader.set_uniform("camera_position", camera.position);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
        water_shader.set_uniform("hdr_env_map", 0);
        water_mesh.draw();


        glm::mat4 plane_world = glm::translate(glm::mat4(1.0f), plane.position)
                               * glm::mat4_cast(plane.orientation)
                               * glm::rotate(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f))
                               * glm::scale(glm::mat4(1.0f), glm::vec3(500.0f));

        plane_shader.use_shader();
        plane_base_texture.bind(1);
        plane_shader.set_uniform("plane_texture", 1);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
        plane_shader.set_uniform("hdr_env_map", 2);
        glm::mat3 body_normal_mat = glm::transpose(glm::inverse(glm::mat3(plane_world * body_transformation)));
        plane_shader.set_uniform("normal_matrix", body_normal_mat);
        plane_shader.set_uniform("MVP", projection * view * plane_world * body_transformation);
        plane_shader.set_uniform("model", plane_world * body_transformation);
        body_mesh.draw();

        glm::mat3 cable_normal_mat = glm::transpose(glm::inverse(glm::mat3(plane_world * cable_transformation)));
        plane_shader.set_uniform("normal_matrix", cable_normal_mat);
        plane_shader.set_uniform("MVP", projection * view * plane_world * cable_transformation);
        plane_shader.set_uniform("model", plane_world * cable_transformation);
        cable_mesh.draw();

        propeller_angle += delta_time * 700.0f;
        glm::mat4 propeller_rot_transform = propeller_transformation
                                                * glm::rotate(glm::mat4(1.0f),
                                            glm::radians(propeller_angle), glm::vec3(0.0f, 0.0f, 1.0f));
        plane_helix_texture.bind(1);
        plane_shader.set_uniform("plane_texture", 1);
        plane_shader.set_uniform("MVP", projection * view * plane_world * propeller_rot_transform);
        plane_shader.set_uniform("model", plane_world * propeller_rot_transform);
        propeller_mesh.draw();

        cockpit_shader.use_shader();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap);
        glm::mat3 cockpit_normal_matrix = glm::transpose(glm::inverse(glm::mat3(plane_world * cockpit_transformation)));
        cockpit_shader.set_uniform("normal_matrix", cockpit_normal_matrix);
        cockpit_shader.set_uniform("hdr_env_map", 0);
        cockpit_shader.set_uniform("camera_position", camera.position);
        cockpit_shader.set_uniform("MVP", projection * view * plane_world * cockpit_transformation);
        cockpit_shader.set_uniform("model", plane_world * cockpit_transformation);
        cockpit_mesh.draw();

        fps_frame_count++;
        double fps_current = glfwGetTime();
        if (fps_current - fps_last_time >= 1.0) {
            double fps = fps_frame_count / (fps_current - fps_last_time);
            glfwSetWindowTitle(window, ("Terrain - FPS: " + std::to_string(static_cast<int>(fps))).c_str());
            fps_frame_count = 0;
            fps_last_time = fps_current;
        }

        glBindTexture(GL_TEXTURE_2D, hdr_texture);
        glGenerateMipmap(GL_TEXTURE_2D);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view_projection = projection * view;
        rain_system.update(delta_time, camera.position, view_projection, hdr_depth_buffer);

        tonemap_shader.use_shader();
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, hdr_texture);
        tonemap_shader.set_uniform("hdr_map", 0);
        env_quad.draw();

        //rain_system.draw(camera.position, projection, view);

        // render the ImGUI stuff
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);

    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
