#pragma once
#include "NTXWin.h"
#include "../Input/Keyboard.h"
#include "../Input/Mouse.h"
#include "Graphics/Graphics.h"
#include <memory>
#include "Core/Delegate.h"

class Window
{
    class WindowClass
    {
    public:
        static const wchar_t* GetName();
        static HINSTANCE GetInstance();

    private:
        WindowClass();
        ~WindowClass();

        WindowClass(const WindowClass&) = delete;
        WindowClass& operator=(const WindowClass&) = delete;
        static constexpr auto wndClassName = L"NTX Window";
        static WindowClass wndClass;
        HINSTANCE hInst;
    };

public:
    Window() = delete;
    Window(int width, int height, const wchar_t* name);
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    Graphics* Gfx();
    Keyboard* Kbd;
    Mouse* Mouse;

    int GetWidth() const { return Width; }
    int GetHeight() const { return Height; }

    void EnableCursor();
    void DisableCursor();
    bool CursorEnabled() const { return bCursorEnabled; }
    void ConfineCursor();
    void FreeCursor();

    
    std::function<void()> OnWindowClose;
private:
    void HideCursor();
    void ShowCursor();
    void EnableImGuiMouse();
    void DisableImGuiMouse();
    bool bCursorEnabled = true;
    std::vector<BYTE> rawBuffer;
    static LRESULT CALLBACK HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
	LRESULT HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

    int Width{};
    int Height{};
    HWND hWnd{};
    std::unique_ptr<Graphics> pGfx;
};
