#include "LightingCube.h"

#include "shapes/textured_cube.h"

#include <GLFW/glfw3.h>


LightingCube::LightingCube(Window& window, Camera& camera) :
   texture("res/img/container2.png", GL_RGBA),
   texture_spec("res/img/container2_specular.png", GL_RGBA),
   texture_emit("res/img/matrix.jpg", GL_RGB),
   camera(camera),
   window(window),
   vb(tex_cube::vertices, sizeof(tex_cube::vertices))
{
   layout.Push<float>(3);
   layout.Push<float>(2);
   layout.Push<float>(3);
   va_cube.AddBuffer(vb, layout);
   va_light.AddBuffer(vb, layout);
}

void LightingCube::Render(Renderer& renderer)
{
   float currentFrame = glfwGetTime();
   deltaTime = currentFrame - lastFrame;
   lastFrame = currentFrame;

   glm::vec3 lightPos(1.2f, 1.0f, 1.2f);
   lightPos.x = sin(glfwGetTime());
   lightPos.z = sin(glfwGetTime());

   renderer.Clear(0.2f, 0.3f, 0.3f, 1.0f);

   glm::vec3 lightColor;
   lightColor.x = sin(glfwGetTime() * 2.0f);
   lightColor.y = sin(glfwGetTime() * 0.7f);
   lightColor.z = sin(glfwGetTime() * 1.3f);

   glm::vec3 diffuseColor = lightColor * glm::vec3(0.5f);
   glm::vec3 ambientColor = diffuseColor * glm::vec3(0.2f);

   // Draw the cube
   texture.Bind();
   texture_spec.Bind();
   texture_emit.Bind();
   cubeShader.Bind();
   cubeShader.SetUniformMatrix4fv("projection", camera.GetProjection());
   cubeShader.SetUniformMatrix4fv("view", camera.GetView());
   cubeShader.SetUniform3f("viewPos", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
   cubeShader.SetUniform1i("material.diffuse", 0);
   cubeShader.SetUniform1i("material.specular", 1);
   cubeShader.SetUniform1f("material.shininess", 32);
   cubeShader.SetUniform1i("material.emission", 2);
   cubeShader.SetUniform3f("light.ambient", ambientColor.x, ambientColor.y, ambientColor.z);
   cubeShader.SetUniform3f("light.diffuse", diffuseColor.x, diffuseColor.y, diffuseColor.z);
   cubeShader.SetUniform3f("light.specular", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform3f("light.position", lightPos.x, lightPos.y, lightPos.z);

   glm::mat4 model = glm::mat4(1.0f);
   cubeShader.SetUniformMatrix4fv("model", model);
   renderer.Draw(va_cube, cubeShader, 0, 36);

   // Draw the light source (also a cube)
   model = glm::mat4(1.0f);
   model = glm::translate(model, lightPos);
   model = glm::scale(model, glm::vec3(0.2f));

   lightingShader.Bind();
   lightingShader.SetUniformMatrix4fv("projection", camera.GetProjection());
   lightingShader.SetUniformMatrix4fv("view", camera.GetView());
   lightingShader.SetUniformMatrix4fv("model", model);
   lightingShader.SetUniform3f("lightColor", lightColor.x, lightColor.y, lightColor.z);
   renderer.Draw(va_light, lightingShader, 0, 36);
}

void LightingCube::ProcessInput()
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
