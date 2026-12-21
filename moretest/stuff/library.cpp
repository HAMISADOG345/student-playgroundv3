#include "library.h"
#include <windows.h>

#include <iostream>

test::test() {

}

void test::hello() {
    MessageBoxA(0, "hi", "hi", MB_OK | MB_TOPMOST | MB_SETFOREGROUND);
}

extern "C" __declspec(dllexport) void CALLBACK Start (
    HWND hwnd,
    HINSTANCE hinst,
    LPSTR lpszCmdLine,
    int nCmdShow
)
{
    test h;
    h.hello();
}
