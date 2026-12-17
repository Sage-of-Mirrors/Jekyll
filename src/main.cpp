#include "app/JekyllApp.hpp"

#include <Windows.h>
#include <iostream>

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PSTR lpCmdLine, _In_ int nCmdShow)
{
    jekyll::JekyllApp app;
    return app.Run();
}
