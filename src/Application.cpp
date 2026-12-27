#include "Application.h"

#include "Camera.h"
#include "IndexBuffer.h"
#include "Renderer.h"
#include "Shader.h"
#include "SmileyCubeApp.h"
#include "Texture.h"
#include "VertexArray.h"
#include "VertexBuffer.h"

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

static void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
   Context* ctx = static_cast<Context*>(glfwGetWindowUserPointer(window));
   ctx->app->GetCamera().UpdateDirection(xpos, ypos);
}

static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
   Context* ctx = static_cast<Context*>(glfwGetWindowUserPointer(window));
   ctx->app->GetCamera().UpdateFov(yoffset);
}

Application::Application() :
   ctx(this),
   // smileyCube(m_Window, m_Camera),
   lightingCube(m_Window, m_Camera)
{
   double xpos, ypos;
   glfwGetCursorPos(m_Window.GetWindow(), &xpos, &ypos);
   m_Camera.SetInitialPosition(xpos, ypos);
   m_Window.SetContext(&ctx);
}

void Application::run()
{
   Renderer renderer;

   glEnable(GL_DEPTH_TEST);
   glfwSetInputMode(m_Window.GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
   glfwSetCursorPosCallback(m_Window.GetWindow(), mouse_callback);
   glfwSetScrollCallback(m_Window.GetWindow(), scroll_callback);

   while (!glfwWindowShouldClose(m_Window.GetWindow())) {
      processInput();

      // smileyCube.Render(renderer);
      lightingCube.Render(renderer);

       /* Swap front and back buffers */
      GL_CALL(glfwSwapBuffers(m_Window.GetWindow()));

      /* Poll for and process events */
      GL_CALL(glfwPollEvents());
   }
}

void Application::processInput()
{
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(m_Window.GetWindow(), true);
   }

   // smileyCube.ProcessInput();
   lightingCube.ProcessInput();
}
