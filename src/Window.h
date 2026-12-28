#pragma once

#include <GLFW/glfw3.h>

#include "Context.h"

class Window
{
public:
   Window(int width, int height);
   virtual ~Window();

   GLFWwindow* GetWindow() { return window; }
   void SetContext(Context* context);

private:
   GLFWwindow* window;
};