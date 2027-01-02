#pragma once

#include "iApplication.h"

#include "Camera.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "Window.h"

class DepthTest : public iApplication
{
public:
   DepthTest(Camera& camera, Window& window, Renderer& renderer);
   virtual ~DepthTest() = default;

   void Draw();
   void ProcessInput(float deltaTime);

private:
   Camera& camera;
   Window& window;
   Renderer& renderer;
   VertexArray cubeVAO;
   VertexArray floorVAO;
   VertexBuffer cubeVBO;
   VertexBuffer floorVBO;
   Texture cubeTexture;
   Texture floorTexture;
   VertexBufferLayout cubeBufferLayout;
   VertexBufferLayout floorBufferLayout;
   Shader shader;
};