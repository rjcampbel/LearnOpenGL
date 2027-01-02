#pragma once

class iApplication
{
public:
   virtual ~iApplication() = default;

   virtual void Draw() = 0;
   virtual void ProcessInput(float deltaTime) = 0;
};