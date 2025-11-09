#pragma once
#include <SFML/Graphics.hpp>
#include "Tests.h"

// Since SFML 3.0 doesn't seem to have win-main-d.lib,
    // define it here.
#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#include <iostream>
int main(); // Prototype
int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow) {
    return main();
}
#endif

int main() {
    runAllTests();
}