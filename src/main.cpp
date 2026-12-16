#include "app/JekyllApp.hpp"

#include <Windows.h>
#include <iostream>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)
{
    jekyll::JekyllApp app;
    return app.Run();
}
