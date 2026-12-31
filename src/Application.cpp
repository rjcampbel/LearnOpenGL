#include "Application.h"

#include "Camera.h"
#include "Renderer.h"
#include "SmileyCubeApp.h"
#include "Model.h"
#include "VertexArray.h"

#include <GLFW/glfw3.h>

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

static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

Application::Application(int windowWidth, int windowHeight) :
   window(windowWidth, windowHeight),
   camera(windowWidth, windowHeight, {0.0f, 0.0f, 3.0f}),
   ctx(this),
   // smileyCube(window, camera),
   // lightingCube(window, camera)
   guitarBackpack(window, camera, renderer)
{
   window.SetContext(&ctx);
}

void Application::run()
{
   glEnable(GL_DEPTH_TEST);
   glfwSetInputMode(window.GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
   glfwSetCursorPosCallback(window.GetWindow(), mouse_callback);
   glfwSetScrollCallback(window.GetWindow(), scroll_callback);
   glfwSetFramebufferSizeCallback(window.GetWindow(), framebuffer_size_callback);

   while (!glfwWindowShouldClose(window.GetWindow())) {
      float currentFrame = glfwGetTime();
      deltaTime = currentFrame - lastFrame;
      lastFrame = currentFrame;

      processInput();

      renderer.Clear(0.05f, 0.05f, 0.05f, 1.0f);

      // smileyCube.Render(renderer);
      // lightingCube.Render(renderer);
      guitarBackpack.Render();

       /* Swap front and back buffers */
      GL_CALL(glfwSwapBuffers(window.GetWindow()));

      /* Poll for and process events */
      GL_CALL(glfwPollEvents());
   }
}

void Application::processInput()
{
   if (glfwGetKey(window.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(window.GetWindow(), true);
   }

   const float cameraSpeed = 2.5 * deltaTime;

   if (glfwGetKey(window.GetWindow(), GLFW_KEY_W) == GLFW_PRESS) {
      camera.MoveForward(cameraSpeed);
   }
   if (glfwGetKey(window.GetWindow(), GLFW_KEY_S) == GLFW_PRESS) {
      camera.MoveBackward(cameraSpeed);
   }
   if (glfwGetKey(window.GetWindow(), GLFW_KEY_A) == GLFW_PRESS) {
      camera.MoveLeft(cameraSpeed);
   }
   if (glfwGetKey(window.GetWindow(), GLFW_KEY_D) == GLFW_PRESS) {
      camera.MoveRight(cameraSpeed);
   }
   // smileyCube.ProcessInput(deltaTime);
   // lightingCube.ProcessInput(deltaTime);
   guitarBackpack.ProcessInput(deltaTime);
}
