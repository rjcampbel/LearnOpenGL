#include "DepthTest.h"

#include "shapes/floor.h"
#include "shapes/textured_cube.h"

DepthTest::DepthTest(Camera &camera, Window &window, Renderer &renderer) :
   camera(camera),
   window(window),
   renderer(renderer),
   cubeVBO(tex_cube::vertices, sizeof(tex_cube::vertices)),
   floorVBO(floor::vertices, sizeof(floor::vertices)),
   cubeTexture("./res/img/marble.jpg"),
   floorTexture("./res/img/metal.png"),
   shader("./res/shaders/depth_test.glsl")
{
   cubeBufferLayout.Push<float>(3);
   cubeBufferLayout.Push<float>(2);
   cubeBufferLayout.Push<float>(3);
   cubeVAO.AddBuffer(cubeVBO, cubeBufferLayout);

   floorBufferLayout.Push<float>(3);
   floorBufferLayout.Push<float>(2);
   floorVAO.AddBuffer(floorVBO, floorBufferLayout);
}

void DepthTest::Draw()
{
   shader.Bind();
   shader.SetUniformMatrix4fv("view", camera.GetView());
   shader.SetUniformMatrix4fv("projection", camera.GetProjection());

   glm::mat4 model = glm::mat4(1.0f);
   model = glm::translate(model, glm::vec3(-1.0f, 0.0f, -1.0f));
   shader.SetUniformMatrix4fv("model", model);
   cubeTexture.Bind();
   shader.SetUniform1i("texture1", 0);
   renderer.Draw(cubeVAO, shader, 0, 36);

   model = glm::mat4(1.0f);
   model = glm::translate(model, glm::vec3(2.0f, 0.0f, 0.0f));
   shader.SetUniformMatrix4fv("model", model);

   renderer.Draw(cubeVAO, shader, 0, 36);

   floorTexture.Bind();
   shader.SetUniform1i("texture1", 0);
   shader.SetUniformMatrix4fv("model", glm::mat4(1.0f));
   renderer.Draw(floorVAO, shader, 0, 36);
}

void DepthTest::ProcessInput(float deltaTime)
{
}
