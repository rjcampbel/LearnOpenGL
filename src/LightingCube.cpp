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

   renderer.Clear(0.1f, 0.1f, 0.1f, 1.0f);

   glm::vec3 lightPos(1.2f, 1.0f, 2.0f);

   // Draw the cube
   texture.Bind();
   texture_spec.Bind();
   cubeShader.Bind();

   cubeShader.SetUniformMatrix4fv("projection", camera.GetProjection());
   cubeShader.SetUniformMatrix4fv("view", camera.GetView());

   cubeShader.SetUniform1i("material.diffuse", 0);
   cubeShader.SetUniform1i("material.specular", 1);
   cubeShader.SetUniform1f("material.shininess", 32);

   // Directional lighting
   cubeShader.SetUniform3f("dirLight.direction", -0.2f, -1.0f, -0.3f);
   cubeShader.SetUniform3f("dirLight.ambient", 0.05f, 0.05f, 0.05f);
   cubeShader.SetUniform3f("dirLight.diffuse", 0.4f, 0.4f, 0.4f);
   cubeShader.SetUniform3f("dirLight.specular", 0.5f, 0.5f, 0.5f);

   // Point lighting
   cubeShader.SetUniform3f("pointLights[0].position", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
   cubeShader.SetUniform3f("pointLights[0].ambient", 0.05f, 0.05f, 0.05f);
   cubeShader.SetUniform3f("pointLights[0].diffuse", 0.8f, 0.8f, 0.8f);
   cubeShader.SetUniform3f("pointLights[0].specular", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform1f("pointLights[0].constant", 1.0f);
   cubeShader.SetUniform1f("pointLights[0].linear", 0.09f);
   cubeShader.SetUniform1f("pointLights[0].quadratic", 0.032f);

   cubeShader.SetUniform3f("pointLights[1].position", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
   cubeShader.SetUniform3f("pointLights[1].ambient", 0.05f, 0.05f, 0.05f);
   cubeShader.SetUniform3f("pointLights[1].diffuse", 0.8f, 0.8f, 0.8f);
   cubeShader.SetUniform3f("pointLights[1].specular", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform1f("pointLights[1].constant", 1.0f);
   cubeShader.SetUniform1f("pointLights[1].linear", 0.09f);
   cubeShader.SetUniform1f("pointLights[1].quadratic", 0.032f);

   cubeShader.SetUniform3f("pointLights[2].position", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
   cubeShader.SetUniform3f("pointLights[2].ambient", 0.05f, 0.05f, 0.05f);
   cubeShader.SetUniform3f("pointLights[2].diffuse", 0.8f, 0.8f, 0.8f);
   cubeShader.SetUniform3f("pointLights[2].specular", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform1f("pointLights[2].constant", 1.0f);
   cubeShader.SetUniform1f("pointLights[2].linear", 0.09f);
   cubeShader.SetUniform1f("pointLights[2].quadratic", 0.032f);

   cubeShader.SetUniform3f("pointLights[3].position", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
   cubeShader.SetUniform3f("pointLights[3].ambient", 0.05f, 0.05f, 0.05f);
   cubeShader.SetUniform3f("pointLights[3].diffuse", 0.8f, 0.8f, 0.8f);
   cubeShader.SetUniform3f("pointLights[3].specular", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform1f("pointLights[3].constant", 1.0f);
   cubeShader.SetUniform1f("pointLights[3].linear", 0.09f);
   cubeShader.SetUniform1f("pointLights[3].quadratic", 0.032f);

   // Spotlight lighting
   cubeShader.SetUniform3f("spotLight.position", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
   cubeShader.SetUniform3f("spotLight.direction", camera.GetFront().x, camera.GetFront().y, camera.GetFront().z);
   cubeShader.SetUniform1f("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
   cubeShader.SetUniform1f("spotLight.outerCutOff", glm::cos(glm::radians(15.0)));
   cubeShader.SetUniform3f("spotLight.ambient", 0.0f, 0.0f, 0.0f);
   cubeShader.SetUniform3f("spotLight.diffuse", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform3f("spotLight.specular", 1.0f, 1.0f, 1.0f);
   cubeShader.SetUniform1f("spotLight.constant", 1.0f);
   cubeShader.SetUniform1f("spotLight.linear", 0.09f);
   cubeShader.SetUniform1f("spotLight.quadratic", 0.032f);

   cubeShader.SetUniform3f("viewPos", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

   for (unsigned int i = 0; i < 10; i++) {
      glm::mat4 model = glm::mat4(1.0f);
      model = glm::translate(model, cubePositions[i]);
      float angle = 20.0f * i;
      model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
      cubeShader.SetUniformMatrix4fv("model", model);
      renderer.Draw(va_cube, cubeShader, 0, 36);
   }

   // Draw the light source (also a cube)
   glm::mat4 model = glm::mat4(1.0f);
   model = glm::translate(model, lightPos);
   model = glm::scale(model, glm::vec3(0.2f));

   lightingShader.Bind();
   lightingShader.SetUniformMatrix4fv("projection", camera.GetProjection());
   lightingShader.SetUniformMatrix4fv("view", camera.GetView());
   for (unsigned int i = 0; i < 4; i++)
   {
         model = glm::mat4(1.0f);
         model = glm::translate(model, pointLightPositions[i]);
         model = glm::scale(model, glm::vec3(0.2f)); // Make it a smaller cube
         lightingShader.SetUniformMatrix4fv("model", model);
         renderer.Draw(va_light, lightingShader, 0, 36);
   }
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
