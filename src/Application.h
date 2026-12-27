#pragma once

#include "Window.h"

#include "Camera.h"
#include "Context.h"
#include "LightingCube.h"
#include "SmileyCubeApp.h"
class Application
{
public:
   Application();
   virtual ~Application() = default;

   void run();

   Camera& GetCamera() { return m_Camera; }

private:
   void processInput();

   Window m_Window;
   Camera m_Camera;
   Context ctx;
   // SmileyCubeApp smileyCube;
   LightingCube lightingCube;
};
