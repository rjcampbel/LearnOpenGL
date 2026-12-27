#pragma once

#include "Window.h"

#include "Camera.h"
#include "Context.h"

class Application
{
public:
   Application();
   virtual ~Application();

   void run();

   Camera& GetCamera() { return m_Camera; }

private:
   void processInput();

   Window m_Window;
   Camera m_Camera;
   Context ctx;
   float deltaTime;
   float lastFrame;
   float mix_ratio = 0.0f;
};
