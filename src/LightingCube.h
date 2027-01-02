#pragma once

#pragma once

#include "Camera.h"
#include "iApplication.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "Window.h"

class LightingCube : public iApplication
{
public:
   LightingCube(Window& window, Camera& camera, Renderer& renderer);
   virtual ~LightingCube() = default;

   void Draw();
   void ProcessInput(float deltaTime);

private:
   Shader cubeShader{"res/shaders/lighted_cube.glsl"};
   Shader lightingShader{"res/shaders/lighting_cube.glsl"};
   Texture texture;
   Texture texture_spec;
   Texture texture_emit;
   Camera& camera;
   Window& window;
   Renderer& renderer;
   VertexArray va_cube;
   VertexArray va_light;
   VertexBuffer vb;
   VertexBufferLayout layout;

   glm::vec3 cubePositions[10] = {
      glm::vec3( 0.0f,  0.0f,  0.0f),
      glm::vec3( 2.0f,  5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3( 2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f,  3.0f, -7.5f),
      glm::vec3( 1.3f, -2.0f, -2.5f),
      glm::vec3( 1.5f,  2.0f, -2.5f),
      glm::vec3( 1.5f,  0.2f, -1.5f),
      glm::vec3(-1.3f,  1.0f, -1.5f)
   };

   glm::vec3 pointLightPositions[4] = {
      glm::vec3( 0.7f,  0.2f,  2.0f),
      glm::vec3( 2.3f, -3.3f, -4.0f),
      glm::vec3(-4.0f,  2.0f, -12.0f),
      glm::vec3( 0.0f,  0.0f, -3.0f)
   };

   float mix_ratio = 0.0f;
};