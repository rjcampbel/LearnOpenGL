#include "SmileyCubeApp.h"

#include "shapes/textured_cube.h"

#include <GLFW/glfw3.h>

SmileyCubeApp::SmileyCubeApp(Window& window, Camera& camera) :
   camera(camera),
   window(window),
   vb(tex_cube::vertices, sizeof(tex_cube::vertices))
{
   layout.Push<float>(3);
   layout.Push<float>(2);

   va.AddBuffer(vb, layout);
}

SmileyCubeApp::~SmileyCubeApp()
{
}

void SmileyCubeApp::Render(Renderer& renderer)
{
   float currentFrame = glfwGetTime();
   deltaTime = currentFrame - lastFrame;
   lastFrame = currentFrame;

   renderer.Clear(0.2f, 0.3f, 0.3f, 1.0f);
   texture1.Bind();
   texture2.Bind();
   shader.Bind();
   shader.SetUniform1f("mix_ratio", mix_ratio);
   shader.SetUniformMatrix4fv("projection", camera.GetProjection());
   shader.SetUniformMatrix4fv("view", camera.GetView());
   va.Bind();

   for (int i = 0; i < 10; i++) {
      glm::mat4 model = glm::mat4(1.0f);
      model = glm::translate(model, cubePositions[i]);
      float angle = 10.0f * (i + 1);
      if ((i % 3) == 0) {
         model = glm::rotate(model, (float)glfwGetTime() * glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
      } else {
         model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
      }
      shader.SetUniformMatrix4fv("model", model);
      renderer.Draw(va, shader, 0, 36);
   }

}

void SmileyCubeApp::ProcessInput()
{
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
   if (glfwGetKey(window.GetWindow(), GLFW_KEY_UP) == GLFW_PRESS) {
      mix_ratio += 0.001;
      if (mix_ratio >= 1.0f) {
         mix_ratio = 1.0f;
      }
   }
   if (glfwGetKey(window.GetWindow(), GLFW_KEY_DOWN) == GLFW_PRESS) {
      mix_ratio -= 0.001;
      if (mix_ratio <= 0.0f) {
         mix_ratio = 0.0f;
      }
   }
}
