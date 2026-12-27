#pragma once

#include "Camera.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "Window.h"

class SmileyCubeApp
{
public:
   SmileyCubeApp(Window& window, Camera& camera);
   virtual ~SmileyCubeApp();

   void Render(Renderer& renderer);
   void ProcessInput();

private:
   Shader shader{"res/shaders/textured_cube.glsl"};
   Texture texture1{"res/img/container.jpg", GL_RGB};
   Texture texture2{"res/img/awesomeface.png", GL_RGBA};
   Camera& camera;
   Window& window;
   VertexArray va;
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

   float deltaTime;
   float lastFrame;
   float mix_ratio = 0.0f;
};