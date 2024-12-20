#include "forms/WindowEventArgs.h"
#include "forms/Window.h"
using namespace core;
using namespace forms;

PrintClientEventArgs::PrintClientEventArgs(forms::Window& wnd, ::WPARAM wParam, ::LPARAM lParam)
  : PrintClientEventArgs{wnd, reinterpret_cast<::HDC>(wParam)}
{}

PrintClientEventArgs::PrintClientEventArgs(forms::Window& wnd, ::HDC dc) 
  : Area{wnd.clientRect()},
    Window(wnd),
    Graphics{SharedDeviceContext{dc, weakref}}
{}
