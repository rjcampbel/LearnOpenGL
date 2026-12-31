#include "GuitarBackpackApp.h"

#include <GLFW/glfw3.h>

GuitarBackpack::GuitarBackpack(Window& window, Camera& camera, Renderer& renderer) :
   camera(camera),
   window(window),
   backpackModel(renderer, "./res/models/backpack/backpack.obj"),
   shader("./res/shaders/simple_model.glsl")
{
   shader.Bind();
   glm::mat4 model = glm::mat4(1.0f);
   model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f)); // translate it down so it's at the center of the scene
   model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));	// it's a bit too big for our scene, so scale it down
   shader.SetUniformMatrix4fv("model", model);
}

void GuitarBackpack::Render()
{
   shader.Bind();
   shader.SetUniformMatrix4fv("projection", camera.GetProjection());
   shader.SetUniformMatrix4fv("view", camera.GetView());
   backpackModel.Draw(shader);
}

void GuitarBackpack::ProcessInput(float deltaTime)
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
}
