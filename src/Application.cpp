#include "Application.h"

#include "Camera.h"
#include "IndexBuffer.h"
#include "Renderer.h"
#include "Shader.h"
#include "SmileyCubeApp.h"
#include "Model.h"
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

static void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

Application::Application(int windowWidth, int windowHeight) :
   window(windowWidth, windowHeight),
   camera(windowWidth, windowHeight, {0.0f, 0.0f, 3.0f}),
   ctx(this)
   // smileyCube(window, camera),
   // lightingCube(window, camera)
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

   Renderer renderer;
   Model model(renderer, "./res/models/backpack/backpack.obj");
   Shader shader("./res/shaders/simple_model.glsl");

   shader.Bind();
   glm::mat4 modelt = glm::mat4(1.0f);
   modelt = glm::translate(modelt, glm::vec3(0.0f, 0.0f, 0.0f)); // translate it down so it's at the center of the scene
   modelt = glm::scale(modelt, glm::vec3(1.0f, 1.0f, 1.0f));	// it's a bit too big for our scene, so scale it down
   shader.SetUniformMatrix4fv("model", modelt);

   while (!glfwWindowShouldClose(window.GetWindow())) {
      float currentFrame = glfwGetTime();
      deltaTime = currentFrame - lastFrame;
      lastFrame = currentFrame;

      processInput();

      // smileyCube.Render(renderer);
      // lightingCube.Render(renderer);
      renderer.Clear(0.05f, 0.05f, 0.05f, 1.0f);

      shader.Bind();
      shader.SetUniformMatrix4fv("projection", camera.GetProjection());
      shader.SetUniformMatrix4fv("view", camera.GetView());
      model.Draw(shader);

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
   // smileyCube.ProcessInput();
   // lightingCube.ProcessInput();
}
