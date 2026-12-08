#include "pch.h" // Удалите, если предкомпилированные заголовки отключены

#define WIN32_LEAN_AND_MEAN
#define LUA_LIB
#include <windows.h>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <fstream>

extern "C" {
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}

std::vector<std::string> keyEvents;
bool hasNewClipboardImage = false;
std::string targetImagePath = "";

std::mutex queueMutex;
std::thread hookThread;
HHOOK hKeyboardHook = NULL;
HHOOK hMouseHook = NULL;
HWND hClipWnd = NULL;
bool isRunning = false;

bool SaveClipboardImageToBMP(const std::string& filePath) {
    if (!IsClipboardFormatAvailable(CF_DIB)) return false;
    if (!OpenClipboard(NULL)) return false;

    bool saved = false;
    HANDLE hData = GetClipboardData(CF_DIB);
    if (hData != NULL) {
        BITMAPINFOHEADER* pBmi = (BITMAPINFOHEADER*)GlobalLock(hData);
        if (pBmi != NULL) {
            DWORD dataSize = GlobalSize(hData);

            DWORD colorTableSize = 0;
            if (pBmi->biBitCount <= 8) {
                colorTableSize = (pBmi->biClrUsed ? pBmi->biClrUsed : (1 << pBmi->biBitCount)) * sizeof(RGBQUAD);
            }
            else if (pBmi->biCompression == BI_BITFIELDS) {
                colorTableSize = 3 * sizeof(DWORD);
            }

            BITMAPFILEHEADER bmfHeader = { 0 };
            bmfHeader.bfType = 0x4D42;
            bmfHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + pBmi->biSize + colorTableSize;
            bmfHeader.bfSize = sizeof(BITMAPFILEHEADER) + dataSize;

            int wlen = MultiByteToWideChar(CP_UTF8, 0, filePath.c_str(), -1, NULL, 0);
            if (wlen > 0) {
                std::wstring wPath(wlen, L'\0');
                MultiByteToWideChar(CP_UTF8, 0, filePath.c_str(), -1, &wPath[0], wlen);

                std::ofstream file(wPath.c_str(), std::ios::binary);
                if (file.is_open()) {
                    file.write((char*)&bmfHeader, sizeof(BITMAPFILEHEADER));
                    file.write((char*)pBmi, dataSize);
                    file.close();
                    saved = true;
                }
            }
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return saved;
}

LRESULT CALLBACK ClipWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_CLIPBOARDUPDATE) {
        Sleep(50);
        std::string pathCopy;
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            pathCopy = targetImagePath;
        }

        if (!pathCopy.empty() && SaveClipboardImageToBMP(pathCopy)) {
            std::lock_guard<std::mutex> lock(queueMutex);
            hasNewClipboardImage = true;
        }
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

std::string AppendModifiers(const std::string& baseName) {
    std::string fullCombo = "";
    if (GetAsyncKeyState(VK_CONTROL) & 0x8000) fullCombo += "Ctrl+";
    if (GetAsyncKeyState(VK_MENU) & 0x8000)    fullCombo += "Alt+";
    if (GetAsyncKeyState(VK_SHIFT) & 0x8000)   fullCombo += "Shift+";
    return fullCombo + baseName;
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_KEYUP || wParam == WM_SYSKEYUP)) {
        KBDLLHOOKSTRUCT* pKeyStruct = (KBDLLHOOKSTRUCT*)lParam;
        DWORD vkCode = pKeyStruct->vkCode;
        if (vkCode != VK_CONTROL && vkCode != VK_LCONTROL && vkCode != VK_RCONTROL &&
            vkCode != VK_MENU && vkCode != VK_LMENU && vkCode != VK_RMENU &&
            vkCode != VK_SHIFT && vkCode != VK_LSHIFT && vkCode != VK_RSHIFT) {
            LONG scan = (pKeyStruct->scanCode << 16);
            if (pKeyStruct->flags & LLKHF_EXTENDED) scan |= (1 << 24);
            char buf[256] = { 0 };
            std::string name = (GetKeyNameTextA(scan, buf, sizeof(buf)) > 0) ? buf : ("VK_" + std::to_string(vkCode));
            std::lock_guard<std::mutex> lock(queueMutex);
            keyEvents.push_back(AppendModifiers(name));
        }
    }
    return CallNextHookEx(hKeyboardHook, nCode, wParam, lParam);
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        std::string mouseBtn = "";
        if (wParam == WM_MBUTTONUP) mouseBtn = "MouseMiddle";
        else if (wParam == WM_XBUTTONUP) {
            WORD xButton = HIWORD(((MSLLHOOKSTRUCT*)lParam)->mouseData);
            if (xButton == XBUTTON1) mouseBtn = "Mouse4";
            if (xButton == XBUTTON2) mouseBtn = "Mouse5";
        }
        if (!mouseBtn.empty()) {
            std::lock_guard<std::mutex> lock(queueMutex);
            keyEvents.push_back(AppendModifiers(mouseBtn));
        }
    }
    return CallNextHookEx(hMouseHook, nCode, wParam, lParam);
}

void HookThreadFunc() {
    HINSTANCE hInst = GetModuleHandle(NULL);
    hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, hInst, 0);
    hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, hInst, 0);

    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = ClipWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "Solar2DClipListenerClass";
    RegisterClassA(&wc);

    hClipWnd = CreateWindowA("Solar2DClipListenerClass", "", 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, hInst, NULL);
    if (hClipWnd) {
        AddClipboardFormatListener(hClipWnd);
    }

    MSG msg;
    while (isRunning && GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (hClipWnd) {
        RemoveClipboardFormatListener(hClipWnd);
        DestroyWindow(hClipWnd);
        hClipWnd = NULL;
    }
    if (hKeyboardHook) { UnhookWindowsHookEx(hKeyboardHook); hKeyboardHook = NULL; }
    if (hMouseHook) { UnhookWindowsHookEx(hMouseHook);    hMouseHook = NULL; }
}

static int l_init(lua_State* L) {
    if (lua_isstring(L, 1)) {
        std::lock_guard<std::mutex> lock(queueMutex);
        targetImagePath = lua_tostring(L, 1);
    }

    if (!isRunning) {
        isRunning = true;
        hookThread = std::thread(HookThreadFunc);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    lua_pushboolean(L, isRunning);
    return 1;
}

static int l_getPressedKeys(lua_State* L) {
    std::lock_guard<std::mutex> lock(queueMutex);
    lua_newtable(L);
    for (size_t i = 0; i < keyEvents.size(); ++i) {
        lua_pushinteger(L, i + 1);
        lua_pushstring(L, keyEvents[i].c_str());
        lua_settable(L, -3);
    }
    keyEvents.clear();
    return 1;
}

static int l_checkClipboardImage(lua_State* L) {
    std::lock_guard<std::mutex> lock(queueMutex);
    bool result = hasNewClipboardImage;
    hasNewClipboardImage = false;
    lua_pushboolean(L, result);
    return 1;
}

static int l_stop(lua_State* L) {
    if (isRunning) {
        isRunning = false;
        PostThreadMessage(GetThreadId(hookThread.native_handle()), WM_USER, 0, 0);
        if (hookThread.joinable()) hookThread.join();
    }
    return 0;
}

extern "C" __declspec(dllexport) int luaopen_plugin_globalHotkey(lua_State* L) {
    lua_newtable(L);
    lua_pushcfunction(L, l_init);                lua_setfield(L, -2, "init");
    lua_pushcfunction(L, l_getPressedKeys);      lua_setfield(L, -2, "getPressedKeys");
    lua_pushcfunction(L, l_checkClipboardImage); lua_setfield(L, -2, "checkClipboardImage");
    lua_pushcfunction(L, l_stop);                lua_setfield(L, -2, "stop");
    return 1;
}
