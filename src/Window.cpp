#include "Window.h"

#include "Renderer.h"

#include <iostream>

Window::Window() :
   m_Window(nullptr)
{
   /* Initialize the library */
   if (!glfwInit())
      return;

   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
   glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

   /* Create a windowed mode window and its OpenGL context */
   GLFWwindow* window = glfwCreateWindow(800, 600, "Hello World", NULL, NULL);
   if (!window)
   {
      glfwTerminate();
      return;
   }
   m_Window = window;

   /* Make the window's context current */
   glfwMakeContextCurrent(window);
   glfwSwapInterval(1);
   glEnable(GL_DEPTH_TEST);
   glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

   GL_CALL(const GLubyte* version = glGetString(GL_VERSION));
   std::cout << glGetString(GL_VERSION) << std::endl;
}

Window::~Window()
{
   GL_CALL(glfwTerminate());
}

void Window::SetContext(Context *context)
{
   GL_CALL(glfwSetWindowUserPointer(m_Window, context));
}
