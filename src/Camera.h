#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
   Camera(int windowWidth, int windowHeight, glm::vec3 position);
   virtual ~Camera() = default;

   void UpdateDirection(double xpos, double ypos);
   void UpdateFov(double yoffset);
   void MoveLeft(float speed);
   void MoveRight(float speed);
   void MoveForward(float speed);
   void MoveBackward(float speed);

   glm::mat4 GetView() const;
   glm::mat4 GetProjection() const;
   const glm::vec3& GetPosition() const { return cameraPos; }
   const glm::vec3& GetFront() const { return cameraFront; }

private:
   void UpdateCameraVectors();

   // Camera vectors
   glm::vec3 cameraPos;
   glm::vec3 cameraFront;
   glm::vec3 cameraUp;
   glm::vec3 cameraRight;
   glm::vec3 worldUp;

   int windowWidth;
   int windowHeight;
   float pitch;
   float yaw;
   float lastX;
   float lastY;
   bool firstMouse;
   const float sensitivity;
   float fov;
};