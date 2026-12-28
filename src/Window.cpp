#include "Window.h"

#include "Renderer.h"

#include <iostream>

Window::Window(int width, int height) :
   window(nullptr)
{
   /* Initialize the library */
   if (!glfwInit())
      return;

   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
   glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
   glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

   /* Create a windowed mode window and its OpenGL context */
   GLFWwindow* window = glfwCreateWindow(width, height, "Learn OpenGL", NULL, NULL);
   if (!window)
   {
      glfwTerminate();
      return;
   }
   this->window = window;

   /* Make the window's context current */
   glfwMakeContextCurrent(window);
   glEnable(GL_DEPTH_TEST);
   glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

   GL_CALL(const GLubyte* version = glGetString(GL_VERSION));
   std::cout << version << std::endl;
}

Window::~Window()
{
   GL_CALL(glfwTerminate());
}

void Window::SetContext(Context *context)
{
   GL_CALL(glfwSetWindowUserPointer(window, context));
}
