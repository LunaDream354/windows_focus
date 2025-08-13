#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <thread>

bool isWindowForeground(const std::wstring& windowTitle) {
    HWND hwnd = FindWindowW(NULL, windowTitle.c_str());
    if (!hwnd) return false;

    HWND foreground = GetForegroundWindow();
    return hwnd == foreground;
}

int wmain(int argc, wchar_t* argv[]) {
    if (argc < 2) {
        std::wcerr << L"Usage: monitor_window.exe <input_file>" << std::endl;
        return 1;
    }

    std::wifstream infile(argv[1]);
    if (!infile) {
        std::wcerr << L"Failed to open file: " << argv[1] << std::endl;
        return 1;
    }

    std::wstring targetWindowTitle;
    std::getline(infile, targetWindowTitle);
    infile.close();

    if (targetWindowTitle.empty()) {
        std::wcerr << L"File is empty or invalid window title." << std::endl;
        return 1;
    }

    std::wcout << L"Monitoring window: " << targetWindowTitle << std::endl;
    
    bool wasForeground = false;
    while (true) {
        bool isForeground = isWindowForeground(targetWindowTitle);

        if (wasForeground && !isForeground) {
            MessageBoxW(NULL, L"The target window lost focus!", L"Window Monitor", MB_OK | MB_ICONINFORMATION);
            break;
        }

        wasForeground = isForeground;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    return 0;
}