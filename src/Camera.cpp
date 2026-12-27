#include "Camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

Camera::Camera()
{
}

Camera::~Camera()
{
}

void Camera::UpdateDirection(double xpos, double ypos)
{
   static float pitch = 0.0f;
   static float yaw = -90.0;
   static float lastX = 400;
   static float lastY = 300;
   static bool firstMouse = true;

   if (firstMouse) {
      lastX = xpos;
      lastY = ypos;
      firstMouse = false;
   }

   float xoffset = xpos - lastX;
   float yoffset = lastY- ypos;
   lastX = xpos;
   lastY = ypos;

   const float sensitivity = 0.1f;
   xoffset *= sensitivity;
   yoffset *= sensitivity;

   yaw += xoffset;
   pitch += yoffset;

   if (pitch > 89.0f) {
      pitch = 89.0f;
   }
   if (pitch < -89.0f) {
      pitch = -89.0f;
   }

   glm::vec3 direction;
   direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
   direction.y = sin(glm::radians(pitch));
   direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
   cameraFront = glm::normalize(direction);
   UpdateView();
}

void Camera::UpdateFov(double yoffset)
{
   static float fov = 45.0f;

   fov -= (float)yoffset;
   if (fov < 1.0f) {
      fov = 1.0f;
   }
   if (fov > 45.0f) {
      fov = 45.0f;
   }
   projection = glm::perspective(glm::radians(fov), 800.0f / 600.0f, 0.1f, 100.0f);
}

void Camera::MoveLeft(float speed)
{
   cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
   UpdateView();
}

void Camera::MoveRight(float speed)
{
   cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
   UpdateView();
}

void Camera::MoveForward(float speed)
{
   cameraPos += speed * cameraFront;
   UpdateView();
}

void Camera::MoveBackward(float speed)
{
   cameraPos -= speed * cameraFront;
   UpdateView();
}

void Camera::SetInitialPosition(double xpos, double ypos)
{
   UpdateDirection(xpos, ypos);
   UpdateFov(0.0);
}

void Camera::UpdateView()
{
   cameraPos.y = 0.0f;
   view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}
