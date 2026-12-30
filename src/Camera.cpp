#include "Camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>
#include <iostream>

Camera::Camera(int windowWidth, int windowHeight, glm::vec3 position) :
   cameraPos(position),
   cameraFront(0.0f, 0.0f, -1.0f),
   cameraUp(),
   cameraRight(),
   worldUp(0.0f, 1.0f, 0.0f),
   pitch(0.0f),
   yaw(-90.0f),
   lastX(windowWidth / 2),
   lastY(windowHeight / 2),
   firstMouse(true),
   sensitivity(0.1f),
   fov(45.0f)
{
   UpdateCameraVectors();
}

void Camera::UpdateDirection(double xpos, double ypos)
{
   if (firstMouse) {
      lastX = static_cast<float>(xpos);
      lastY = static_cast<float>(ypos);
      firstMouse = false;
   }

   float xoffset = xpos - lastX;
   float yoffset = lastY - ypos;
   lastX = xpos;
   lastY = ypos;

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

   UpdateCameraVectors();
}

void Camera::UpdateFov(double yoffset)
{
   fov -= (float)yoffset;
   if (fov < 1.0f) {
      fov = 1.0f;
   }
   if (fov > 45.0f) {
      fov = 45.0f;
   }
}

void Camera::MoveLeft(float speed)
{
   cameraPos -= cameraRight * speed;
}

void Camera::MoveRight(float speed)
{
   cameraPos += cameraRight * speed;
}

void Camera::MoveForward(float speed)
{
   cameraPos += cameraFront * speed;
}

void Camera::MoveBackward(float speed)
{
   cameraPos -= cameraFront * speed;
}

const glm::mat4 Camera::GetView() const
{
   return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

const glm::mat4 Camera::GetProjection() const
{
   return glm::perspective(glm::radians(fov), 800.0f / 600.0f, 0.1f, 100.0f);
}

void Camera::UpdateCameraVectors()
{
   glm::vec3 front;
   front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
   front.y = sin(glm::radians(pitch));
   front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
   cameraFront = glm::normalize(front);
   cameraRight = glm::normalize(glm::cross(cameraFront, worldUp));
   cameraUp = glm::normalize(glm::cross(cameraRight, cameraFront));

   std::cout << "Front: " << cameraFront.x << ", " << cameraFront.y << ", " << cameraFront.z  << std::endl;
   std::cout << "Pos: " << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << std::endl;
   std::cout << "Yaw: " << yaw << std::endl;
   std::cout << "Pitch: " << pitch << std::endl;
   std::cout << "LastX: " << lastX << std::endl;
   std::cout << "LastY: " << lastY << std::endl;
   std::cout << "FOV: " << fov << std::endl;
}
