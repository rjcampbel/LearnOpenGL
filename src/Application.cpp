#include "Application.h"

#include "Camera.h"
#include "IndexBuffer.h"
#include "Renderer.h"
#include "Shader.h"
#include "Texture.h"
#include "VertexArray.h"
#include "VertexBuffer.h"

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Application::Application() :
   m_Window(),
   ctx(this)
{
   double xpos, ypos;
   glfwGetCursorPos(m_Window.GetWindow(), &xpos, &ypos);
   m_Camera.SetInitialPosition(xpos, ypos);
   m_Window.SetContext(&ctx);
}

Application::~Application()
{
}

static float mix_ratio = 0.0f;

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
   Context* ctx = static_cast<Context*>(glfwGetWindowUserPointer(window));
   ctx->app->GetCamera().UpdateDirection(xpos, ypos);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
   Context* ctx = static_cast<Context*>(glfwGetWindowUserPointer(window));
   ctx->app->GetCamera().UpdateFov(yoffset);
}

void Application::run()
{
   Renderer renderer;
   Shader shader1("res/shaders/basic_shader.glsl");
   Texture texture1("res/img/container.jpg", GL_RGB);
   Texture texture2("res/img/awesomeface.png", GL_RGBA);

   glEnable(GL_DEPTH_TEST);
   glfwSetInputMode(m_Window.GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
   glfwSetCursorPosCallback(m_Window.GetWindow(), mouse_callback);
   glfwSetScrollCallback(m_Window.GetWindow(), scroll_callback);

   VertexBufferLayout layout;
   layout.Push<float>(3);
   layout.Push<float>(2);

   float vertices1[] = {
     -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
      0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
      0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
      0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

     -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
      0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
      0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
      0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
     -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
     -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

     -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
     -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

      0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
      0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
      0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
      0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
      0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

     -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
      0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
      0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
      0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
     -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
     -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

     -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
      0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
      0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
      0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
     -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
     -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
   };

   // world space positions of our cubes
   glm::vec3 cubePositions[] = {
      glm::vec3( 0.0f,  0.0f,  0.0f),
      glm::vec3( 2.0f,  5.0f, -15.0f),
      glm::vec3(-1.5f, -2.2f, -2.5f),
      glm::vec3(-3.8f, -2.0f, -12.3f),
      glm::vec3( 2.4f, -0.4f, -3.5f),
      glm::vec3(-1.7f,  3.0f, -7.5f),
      glm::vec3( 1.3f, -2.0f, -2.5f),
      glm::vec3( 1.5f,  2.0f, -2.5f),
      glm::vec3( 1.5f,  0.2f, -1.5f),
      glm::vec3(-1.3f,  1.0f, -1.5f)
   };

   VertexArray va1;
   VertexBuffer vb1(vertices1, 5*36*sizeof(float));
   va1.AddBuffer(vb1, layout);
   GLuint indices1 [] = {
      // 0, 1, 3,
      // 1, 2, 3,
   };
   IndexBuffer ib1(indices1, 6);

   const float radius = 10.0f;
   while (!glfwWindowShouldClose(m_Window.GetWindow())) {
      float currentFrame = glfwGetTime();
      deltaTime = currentFrame - lastFrame;
      lastFrame = currentFrame;

      processInput();

      glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
      renderer.Clear();

      texture1.Bind();
      texture2.Bind();

      shader1.Bind();
      shader1.SetUniform1f("mix_ratio", mix_ratio);
      shader1.SetUniformMatrix4fv("projection", m_Camera.GetProjection());
      shader1.SetUniformMatrix4fv("view", m_Camera.GetView());

      va1.Bind();

      for (int i = 0; i < 10; i++) {
         glm::mat4 model = glm::mat4(1.0f);
         model = glm::translate(model, cubePositions[i]);
         float angle = 10.0f * (i + 1);
         if ((i % 3) == 0) {
            model = glm::rotate(model, (float)glfwGetTime() * glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
         } else {
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
         }
         shader1.SetUniformMatrix4fv("model", model);
         glDrawArrays(GL_TRIANGLES, 0, 36);
      }
      // renderer.Draw(va1, ib1, shader1);


       /* Swap front and back buffers */
      GL_CALL(glfwSwapBuffers(m_Window.GetWindow()));

      /* Poll for and process events */
      GL_CALL(glfwPollEvents());
   }
}

void Application::processInput()
{
   const float cameraSpeed = 2.5 * deltaTime;

   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      glfwSetWindowShouldClose(m_Window.GetWindow(), true);
   }
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_W) == GLFW_PRESS) {
      m_Camera.MoveForward(cameraSpeed);
   }
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_S) == GLFW_PRESS) {
      m_Camera.MoveBackward(cameraSpeed);
   }
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_A) == GLFW_PRESS) {
      m_Camera.MoveLeft(cameraSpeed);
   }
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_D) == GLFW_PRESS) {
      m_Camera.MoveRight(cameraSpeed);
   }
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_UP) == GLFW_PRESS) {
      mix_ratio += 0.001;
      if (mix_ratio >= 1.0f) {
         mix_ratio = 1.0f;
      }
   }
   if (glfwGetKey(m_Window.GetWindow(), GLFW_KEY_DOWN) == GLFW_PRESS) {
      mix_ratio -= 0.001;
      if (mix_ratio <= 0.0f) {
         mix_ratio = 0.0f;
      }
   }
}
