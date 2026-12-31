#pragma once

#include "Camera.h"
#include "Renderer.h"
#include "Shader.h"
#include "Model.h"
#include "Window.h"

class GuitarBackpack
{
public:
   GuitarBackpack(Window& window, Camera& camera, Renderer& renderer);
   virtual ~GuitarBackpack() = default;

   void Render();
   void ProcessInput(float deltaTime);

private:
   Camera& camera;
   Window& window;
   Model backpackModel;
   Shader shader;
};