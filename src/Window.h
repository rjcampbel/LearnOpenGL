#pragma once

#include <GLFW/glfw3.h>

#include "Context.h"

class Window
{
public:
   Window();
   virtual ~Window();

   GLFWwindow* GetWindow() { return m_Window; }
   void SetContext(Context* context);

private:
   GLFWwindow* m_Window;
};