#pragma once

class Application;

class Context
{
public:
   Context(Application* app) : app(app)
   {}
   Application* app;
};