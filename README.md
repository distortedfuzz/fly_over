# FlyOver

A real-time OpenGL terrain renderer and flight demo built in three parts for the **Computer Graphics II (CENG469)** course at METU. Reconstructs real-world terrain from DTED height maps using B-splines, and lets you fly a propeller aircraft over it — through procedural volumetric clouds and GPU-driven rain.

This repository accompanies my three-part blog series:

| Part | Topics | Post |
|------|--------|------|
| **Part 1** | Terrain reconstruction from DTED, B-spline fitting, quaternion camera | [FlyOver: Part 1](https://medium.com/p/ec66491c0623) |
| **Part 2** | HDR environment mapping, Reinhard tonemapping, texturing, water, aircraft | [FlyOver: Part 2](https://medium.com/p/512fdde1f314) |
| **Part 3** | Procedural volumetric clouds, ray marching, rain particle system | [FlyOver: Part 3]((https://medium.com/@Ksatese/flyover-part-3-3f9f77f95e64)](https://medium.com/@Ksatese/flyover-part-3-3f9f77f95e64)) |

Screenshots and video demos of every feature are in the posts.

---

## Features

### Terrain (Part 1)
- **DTED height map parsing** — real elevation data (Dalaman, Turkey), mapped to world space via equirectangular projection.
- **Uniform non-rational B-spline surface fitting** — splines fit per-row over down-sampled height samples, then across corresponding samples per column, giving a smooth, resolution-independent surface.
- **Dynamic tessellation** — segment sample frequency adjustable at runtime (1–10); re-sampling, triangulation, and normal recomputation all run in parallel with OpenMP, so resolution changes are near-instant.
- **Height scaling** — terrain height scale adjustable in [1, 100], with normals corrected via the inverse-transpose normal matrix.
- **Shading modes** — Lambertian (directional sun light), Albedo, and Normal visualization, plus a wireframe toggle and a rotatable light direction.
- **Height-based coloring** — percentile-based color ramp (dark green → green → brown → dark brown → grey → white) with smooth linear interpolation.

### Rendering & Environment (Part 2)
- **HDR pipeline** — scene renders into a 16-bit floating point FBO; log-luminance is stored in the alpha channel and averaged via mipmaps for auto-exposure.
- **Reinhard tonemapping** — luminance mapping, sigmoidal compression, and gamma correction.
- **HDR environment map** — equirectangular `.hdr` sky sampled on a full-screen quad, and used for environment shading on the terrain, water, and aircraft.
- **Texture layers** — shore, grass, rock, and snow textures tiled over the terrain and blended by height with `mix()` / `smoothstep()`.
- **Water plane** — flat tessellated plane displaced in the vertex shader by three combined cosine waves; normals from finite differences; reflections sampled from the environment map.
- **Aircraft** — multi-mesh OBJ model (body, propeller, cables, cockpit) with time-based propeller rotation and a reflective cockpit shaded purely by the environment map.
- **Third-person orbit camera** — quaternion-based flight controls on the plane (no gimbal lock), with a spherical-coordinate orbit camera and scroll zoom.

### Atmosphere (Part 3)
- **Procedural volumetric clouds** — the equirectangular HDR map is projected onto a 1024×1024 cubemap in a compute shader, with multi-octave Perlin noise clouds ray-marched into it. Single scattering uses nested view/light-ray marching with Beer–Lambert transmittance. Only re-computed when cloud parameters change.
- **ImGui control panel** — live tweaking of noise scale, octaves, coverage, density, march steps, sun color, and more.
- **GPU rain particle system** — 20,000 raindrops stored in an SSBO and updated by a compute-shader state machine (falling → splashing → recycled).
- **Screen-space collisions** — particles test against the HDR framebuffer's depth attachment, so rain splashes dynamically against the terrain, the water, and the moving aircraft — including the cockpit glass.
- **Geometry-shader billboards** — each particle expands into a camera-facing quad on the GPU, animated through a 4-frame splash sprite sheet on impact.

---

## Controls

| Input | Action |
|-------|--------|
| `W` / `S` | Increase / decrease plane forward speed |
| `Q` / `E` | Yaw left / right |
| `LeftAlt` + `LMB` drag | Pitch and yaw |
| `RMB` drag | Orbit camera around the plane |
| Scroll wheel | Zoom in / out |
| `O` / `P` | Cycle shading modes (Lambertian / Albedo / Normal) |
| `L` | Toggle wireframe mode |
| `J` / `K` | Decrease / increase terrain tessellation |
| `U` / `I` | Decrease / increase terrain height scale |
| `←` / `→` | Rotate sun light direction around the Y axis |

---

## Building

### Requirements
- CMake ≥ 4.1, a C++23 compiler
- OpenGL 4.3+ (compute shaders and SSBOs are used)
- GLEW, GLFW3, GLM, OpenMP (system packages)
- Dear ImGui is vendored in `deps/`

On Ubuntu/Debian:

```bash
sudo apt install libglew-dev libglfw3-dev libglm-dev
```

### Build & run

```bash
mkdir build && cd build
cmake ..
cmake --build . -j
./terrain_generator
```

The `models/` and `textures/` directories contain the aircraft meshes, terrain textures, HDR environment map, and height map data used by the app.

---

## Performance

On a Ryzen 7 9800X3D + RTX 5070 Ti, the renderer stays at very high frame rates across all tessellation levels — see Part 1 of the blog series for triangle counts and FPS tables, and Part 3 for the cloud/rain workloads.

---

## References

- Akyüz, A. O. (2025–2026). *CENG469 Computer Graphics II course notes.* Middle East Technical University.
- Perlin, K. (2002). *Improving noise.* ACM SIGGRAPH 2002. https://doi.org/10.1145/566570.566636
- [Equirectangular projection — Wikipedia](https://en.wikipedia.org/wiki/Equirectangular_projection)
- [LearnOpenGL — Basic Lighting](https://learnopengl.com/Lighting/Basic-Lighting)
- [Scratchapixel — Volume Rendering of a 3D Density Field](https://www.scratchapixel.com/lessons/3d-basic-rendering/volume-rendering-for-developers/volume-rendering-3D-density-field.html)
- Reinhard, E., et al. (2002). *Photographic tone reproduction for digital images.* ACM SIGGRAPH 2002.
