#include "ntxpch.h"
#include "Window.h"
#include "Application.h"
#include "backends/imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);


Window::WindowClass Window::WindowClass::wndClass;

Window::WindowClass::WindowClass()
{
    WNDCLASSEX WC = {0};
    WC.cbSize = sizeof(WC);
    WC.style = CS_OWNDC;
    WC.lpfnWndProc = HandleMsgSetup;
    WC.cbClsExtra = 0;
    WC.cbWndExtra = 0;
    WC.hInstance = GetInstance();
    WC.hbrBackground = nullptr;
    WC.lpszMenuName = nullptr;
    WC.lpszClassName = GetName();
    RegisterClassEx(&WC);
}

Window::WindowClass::~WindowClass()
{
    UnregisterClass(wndClassName, GetInstance());
}

const wchar_t* Window::WindowClass::GetName()
{
    return wndClassName;
}

HINSTANCE Window::WindowClass::GetInstance()
{
    return wndClass.hInst;
}

//---------------Window----------------//

Window::Window(int width, int height, const wchar_t* name) : Width(width), Height(height)
{
    Kbd = Keyboard::Get();
    Mouse = Mouse::Get();
    RECT WR;
    WR.left = 100;
    WR.right = width + WR.left;
    WR.top = 100;
    WR.bottom = height + WR.top;
    AdjustWindowRect(&WR, WS_CAPTION | WS_MINIMIZEBOX | WS_SYSMENU, FALSE);

    hWnd = CreateWindow(WindowClass::GetName(), name,
                        WS_CAPTION|WS_MINIMIZEBOX|WS_SYSMENU, CW_USEDEFAULT, CW_USEDEFAULT,
                        WR.right - WR.left, WR.bottom - WR.top, nullptr, nullptr, WindowClass::GetInstance(), this);

    ShowWindow(hWnd,SW_SHOWDEFAULT);
    ImGui_ImplWin32_Init(hWnd);

    pGfx = std::make_unique<Graphics>(hWnd, width, height);

    // register mouse raw input device
    RAWINPUTDEVICE rid;
    rid.usUsagePage = 0x01; // mouse page
    rid.usUsage = 0x02; // mouse usage
    rid.dwFlags = 0;
    rid.hwndTarget = nullptr;
    if (RegisterRawInputDevices(&rid, 1, sizeof(rid)) == FALSE)
    {
        NTX_CORE_INFO("Register Raw Input False.");
    }
}

Window::~Window()
{
   
    DestroyWindow(hWnd);
}

Graphics* Window::Gfx()
{
    return pGfx.get();
}

void Window::EnableCursor()
{
    bCursorEnabled = true;
    ShowCursor();
    EnableImGuiMouse();
}

void Window::DisableCursor()
{
    bCursorEnabled = false;
    HideCursor();
    DisableImGuiMouse();
}

void Window::ConfineCursor()
{
    RECT rect;
    GetClientRect(hWnd, &rect);
    MapWindowPoints(hWnd, nullptr, reinterpret_cast<POINT*>(&rect), 2);
    ClipCursor(&rect);
}

void Window::FreeCursor()
{
    ClipCursor(nullptr);
}

void Window::HideCursor()
{
    while (::ShowCursor(FALSE) >= 0);
}

void Window::ShowCursor()
{
    while (::ShowCursor(TRUE) < 0);
}

void Window::EnableImGuiMouse()
{
    ImGui::GetIO().ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
}

void Window::DisableImGuiMouse()
{
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouse;
}

LRESULT Window::HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NCCREATE)
    {
        const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
        const auto pWnd = static_cast<Window*>(pCreate->lpCreateParams);

        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));
        SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::HandleMsgThunk));
        return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

LRESULT Window::HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    const auto pWnd = reinterpret_cast<Window*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
}


LRESULT Window::HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
	{
		return true;
	}
	const auto& imio = ImGui::GetIO();
	switch (msg)
	{
		case WM_CLOSE:
		{
			OnWindowClose();
			PostQuitMessage(30);
			break;
		}

		case WM_KILLFOCUS:
		{
			Kbd->ClearState();
			break;
		}

		case WM_ACTIVATE:
		{
			// confine/free cursor on window to foreground/background if cursor disabled
			if (!bCursorEnabled)
			{
				if (wParam & WA_ACTIVE)
				{
					HideCursor();
				}
				else
				{
					FreeCursor();
					ShowCursor();
				}
			}
			break;
		}

		//------BEGIN  Keyboard Messages  BEGIN------//
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
		{
			if (imio.WantCaptureKeyboard)
			{
				break;
			}

			/* 检查第30位是否为0:如果为0，表示这是首次按键 - 如果为1，表示这是重复按键*/
			if (!(lParam & 0x40000000) || Kbd->AutorepeatIsEnabled())
			{
				Kbd->OnKeyPressed(static_cast<UCHAR>(wParam));
			}

			break;
		}

		case WM_KEYUP:
		case WM_SYSKEYUP:
		{
			if (imio.WantCaptureKeyboard)
			{
				break;
			}

			Kbd->OnKeyReleased(static_cast<UCHAR>(wParam));
			break;
		}

		case WM_CHAR:
		{
			if (imio.WantCaptureKeyboard)
			{
				break;
			}

			Kbd->OnChar(static_cast<UCHAR>(wParam));
			break;
		}
		//------END  Keyboard Messages  END------//

		//------BEGIN  Mouse Messages  BEGIN------//

		case WM_MOUSEMOVE:
		{
			if (!bCursorEnabled)
			{
				if (!Mouse->IsInWindow())
				{
					SetCapture(hWnd);
					Mouse->OnMouseEnter();
					HideCursor();
				}
				break;
			}
			POINTS P = MAKEPOINTS(lParam);
			if (P.x >= 0 && P.x < Width && P.y >= 0 && P.y < Height)
			{
				Mouse->OnMouseMove(P.x, P.y);
				if (!Mouse->IsInWindow())
				{
					SetCapture(hWnd);
					Mouse->OnMouseEnter();
				}
			}
			else
			{
				if (wParam & (MK_LBUTTON | MK_RBUTTON))
				{
					Mouse->OnMouseMove(P.x, P.y);
				}
				else
				{
					ReleaseCapture();
					Mouse->OnMouseLeave();
				}
			}
			break;
		}

		case WM_LBUTTONDOWN:
		{
			SetForegroundWindow(hWnd);
			if (!bCursorEnabled)
			{
				HideCursor();
			}
			// stifle this mouse message if imgui wants to capture

			SetFocus(hWnd);
			POINTS P = MAKEPOINTS(lParam);
			Mouse->OnLeftPressed(P.x, P.y);
			break;
		}
		case WM_RBUTTONDOWN:
		{
			SetFocus(hWnd);
			POINTS P = MAKEPOINTS(lParam);
			Mouse->OnRightPressed(P.x, P.y);
			break;
		}

		case WM_LBUTTONUP:
		{
			POINTS P = MAKEPOINTS(lParam);
			Mouse->OnLeftReleased(P.x, P.y);
			break;
		}
		case WM_RBUTTONUP:
		{
			POINTS P = MAKEPOINTS(lParam);
			Mouse->OnRightReleased(P.x, P.y);
			break;
		}

		case WM_MOUSEWHEEL:
		{
			if (imio.WantCaptureMouse)
			{
				break;
			}

			const POINTS P = MAKEPOINTS(lParam);
			const int Delta = GET_WHEEL_DELTA_WPARAM(wParam);
			Mouse->OnWheelDelta(P.x, P.y, Delta);
			break;
		}

		//------END  Mouse Messages  END------//

		/************** RAW MOUSE MESSAGES **************/
		case WM_INPUT:
		{
			if (false)//!Mouse->RawEnabled())
			{
				break;
			}
			UINT size;
			// first get the size of the input data
			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER)) == -1)
			{
				// bail msg processing if error
				break;
			}
			rawBuffer.resize(size);
			// read in the input data
			if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, rawBuffer.data(), &size, sizeof(RAWINPUTHEADER)) != size)
			{
				// bail msg processing if error
				break;
			}
			// process the raw input data
			auto& ri = reinterpret_cast<const RAWINPUT&>(*rawBuffer.data());
			if (ri.header.dwType == RIM_TYPEMOUSE && (ri.data.mouse.lLastX != 0 || ri.data.mouse.lLastY != 0))
			{
				Mouse->OnRawDelta(ri.data.mouse.lLastX, ri.data.mouse.lLastY);
			}
			break;
		}
		/************** END RAW MOUSE MESSAGES **************/
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}