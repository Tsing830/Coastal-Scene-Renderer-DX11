# Kelingking Beach Recreation

A real-time rendering project built with **C++**, **DirectX 11**, and **HLSL**, recreating a stylized coastal scene inspired by Kelingking Beach.  
The project focuses on shader-driven environment rendering and implements a compact **multi-pass rendering pipeline** with dynamic water, heightmap terrain, shadow mapping, multiple lights, post-processing, and ImGui-based live debugging.

## Highlights

- Built a real-time coastal scene renderer with **DirectX 11 + HLSL**
- Implemented **vertex-displaced animated water** using layered sine waves
- Recalculated water normals in the vertex shader for correct dynamic lighting
- Generated cliff-like terrain from a **heightmap**
- Added **height-based texture blending** for sand, rock, and grass
- Implemented **shadow mapping** with directional light and depth bias handling
- Added a controllable **point light** with distance attenuation
- Built a **render-to-texture + fullscreen quad** post-processing pass
- Integrated **ImGui** for live tuning of lighting, wave, and blur parameters

## Tech Stack

- **Language:** C++
- **Graphics API:** DirectX 11
- **Shaders:** HLSL (Shader Model 5.0)
- **UI / Debugging:** ImGui
- **Platform:** Windows

## Core Features

### Dynamic Water
- vertex displacement driven by layered sine waves
- runtime control of wave height, frequency, and speed
- normal reconstruction after displacement for correct lighting

### Heightmap Terrain
- terrain generated from a grayscale heightmap in the vertex shader
- plane mesh displaced into a cliff-like landform
- world transform adjustment to fit terrain cleanly with the water surface

### Texture Splatting
- sand / rock / grass terrain shading
- smooth blending using `lerp`
- UV tiling for improved close-range detail

### Shadow Mapping
- directional light used as the sun light source
- depth rendered into a shadow map
- light-space shadow lookup in the pixel shader
- depth bias applied to reduce shadow acne

### Multi-Light Shading
- directional light for scene lighting
- point light with editable position, color, and range
- distance-based attenuation
- animated orbit mode and manual placement mode

### Post-Processing
- render-to-texture scene pass
- fullscreen quad screen-space blur
- runtime blur toggle and strength control

### Debug Tools
- ImGui controls for wave parameters, lights, blur, and wireframe mode
- live tuning for faster debugging and visual iteration

## Rendering Pipeline

The renderer is organised into three passes:

1. **Shadow Pass**  
   Render terrain depth from the directional light into a shadow map.

2. **Scene Pass**  
   Render water and terrain either directly to the back buffer or into a render texture.

3. **Post-Process Pass**  
   Render a fullscreen quad and apply horizontal blur in screen space.

## Project Structure

### Custom project code

- `Coursework/Coursework/App1.*`  
  Main application logic, render loop, pass ordering, and ImGui controls

- `Coursework/Coursework/WaterShader.*`  
  Water shader setup and GPU buffer management

- `Coursework/Coursework/Water_vs.hlsl`  
  Wave displacement, normal reconstruction, world/light-space transforms

- `Coursework/Coursework/Water_ps.hlsl`  
  Directional light, point light, and shadow lookup

- `Coursework/Coursework/TerrainShader.*`  
  Terrain shader setup and texture binding

- `Coursework/Coursework/Terrain_vs.hlsl`  
  Heightmap-based terrain displacement

- `Coursework/Coursework/Terrain_ps.hlsl`  
  Height-based texture blending for sand, rock, and grass

- `Coursework/Coursework/DepthShader.*`  
  Shadow depth pass wrapper

- `Coursework/Coursework/HorizontalBlurShader.*`  
  Screen-space blur shader wrapper

### Framework support

- `Coursework/DXFramework/`  
  Provided DirectX framework, meshes, render textures, shadow map utilities, camera, and base shader/application classes

## Build and Run

### Requirements
- Windows 10 / 11
- Visual Studio 2022
- Windows SDK
- DirectX 11 compatible GPU

### Setup
1. Clone the repository
2. Run:

```bat
Coursework\GetLibraries.bat
