#pragma once

#pragma once

#include "Camera.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "Window.h"

class LightingCube
{
public:
   LightingCube(Window& window, Camera& camera);
   virtual ~LightingCube() = default;

   void Render(Renderer& renderer);
   void ProcessInput();

private:
   Shader cubeShader{"res/shaders/lighted_cube.glsl"};
   Shader lightingShader{"res/shaders/lighting_cube.glsl"};
   Texture texture;
   Texture texture_spec;
   Texture texture_emit;
   Camera& camera;
   Window& window;
   VertexArray va_cube;
   VertexArray va_light;
   VertexBuffer vb;
   VertexBufferLayout layout;

   glm::vec3 cubePositions[1] = {
      glm::vec3(0.0f,  0.0f,  0.0f),
   };

   float deltaTime;
   float lastFrame;
   float mix_ratio = 0.0f;
};