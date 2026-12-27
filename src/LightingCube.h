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
   virtual ~LightingCube();

   void Render(Renderer& renderer);
   void ProcessInput();

private:
   Shader shader{"res/shaders/smiley_cubes.glsl"};
   Texture texture1{"res/img/container.jpg", GL_RGB};
   Texture texture2{"res/img/awesomeface.png", GL_RGBA};
   Camera& camera;
   Window& window;
   VertexArray va;
   VertexBuffer vb;
   VertexBufferLayout layout;

   glm::vec3 cubePositions[1] = {
      glm::vec3(0.0f,  0.0f,  0.0f),
   };

   float deltaTime;
   float lastFrame;
   float mix_ratio = 0.0f;
};