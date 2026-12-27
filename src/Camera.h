#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
   Camera();
   virtual ~Camera();

   void UpdateDirection(double xpos, double ypos);
   void UpdateFov(double yoffset);
   void MoveLeft(float speed);
   void MoveRight(float speed);
   void MoveForward(float speed);
   void MoveBackward(float speed);
   void SetInitialPosition(double xpos, double ypos);

   const glm::mat4& GetView() const { return view; };
   const glm::mat4& GetProjection() { return projection; }

private:
   void UpdateView();

   glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
   glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
   glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
   glm::vec3 cameraRight;
   glm::vec3 wordUp = cameraUp;
   glm::mat4 view;
   glm::mat4 projection;
};