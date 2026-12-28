#pragma once

#include "Window.h"

#include "Camera.h"
#include "Context.h"
#include "LightingCube.h"
#include "SmileyCubeApp.h"
class Application
{
public:
   Application(int windowWidth, int windowHeight);
   virtual ~Application() = default;

   void run();

   Camera& GetCamera() { return camera; }

private:
   void processInput();

   Window window;
   Camera camera;
   Context ctx;
   // SmileyCubeApp smileyCube;
   LightingCube lightingCube;
};
