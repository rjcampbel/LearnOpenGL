#pragma once

#include "Window.h"

#include "Camera.h"
#include "Context.h"
#include "LightingCube.h"
#include "SmileyCubeApp.h"
#include "GuitarBackpackApp.h"
#include "iApplication.h"

#include <memory>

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
   Renderer renderer;
   Context ctx;
   float deltaTime;
   float lastFrame;
   iApplication* activeApp;

   std::unique_ptr<SmileyCubeApp> smileyCube;
   std::unique_ptr<LightingCube> lightingCube;
   std::unique_ptr<GuitarBackpack> guitarBackpack;
};
