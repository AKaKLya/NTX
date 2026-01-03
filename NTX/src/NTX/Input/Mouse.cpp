#include "ntxpch.h"
#include "Mouse.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"


Mouse* Mouse::Get()
{
    return RuntimeGlobalContext::GetInstance().m_Mouse.get();
}

std::pair<int, int> Mouse::GetPos() const
{
    return {X, Y};
}

int Mouse::GetPosX() const
{
    return X;
}

int Mouse::GetPosY() const
{
    return Y;
}

void Mouse::SetPosition(int x, int y)
{
    // 转换为屏幕坐标
    POINT clientPoint = { x, y };
    ClientToScreen(GetActiveWindow(), &clientPoint);
    SetCursorPos(clientPoint.x, clientPoint.y);

    // 更新内部状态
    X = x;
    Y = y;
}

void Mouse::SetPositionToCenter()
{
    RECT rect;
    GetClientRect(GetActiveWindow(), &rect);
    int centerX = (rect.left + rect.right) / 2;
    int centerY = (rect.top + rect.bottom) / 2;
    SetPosition(centerX, centerY);
}

bool Mouse::IsInWindow() const
{
    return bIsInWindow;
}

bool Mouse::LeftIsPressed() const
{
    return bLeftIsPressed;
}

bool Mouse::RightIsPressed() const
{
    return bRightIsPressed;
}

Mouse::Event Mouse::Read()
{
    if (Buffer.size() > 0)
    {
        Event Rt = Buffer.front();
        Buffer.pop();
        return Rt;
    }
    return Event{};
}

void Mouse::Flush()
{
    Buffer = std::queue<Event>();
}

std::optional<RawDelta> Mouse::ReadRawDelta()
{
    if (rawDeltaBuffer.empty())
    {
        return std::nullopt;
    }
    const RawDelta d = rawDeltaBuffer.front();
    rawDeltaBuffer.pop();
    return d;
}

void Mouse::OnRawDelta(int dx, int dy)
{
    rawDeltaBuffer.push({ dx,dy });
    TrimRawInputBuffer();
}

void Mouse::TrimRawInputBuffer()
{
    while (rawDeltaBuffer.size() > 1)
    {
        rawDeltaBuffer.pop();
    }
}

void Mouse::EnableRaw()
{
    bRawEnabled = true;
}

void Mouse::DisableRaw()
{
    bRawEnabled = false;
}

bool Mouse::RawEnabled() const
{
    return bRawEnabled;
}


void Mouse::OnMouseMove(int x, int y)
{
    X = x;
    Y = y;
    Buffer.push(Event(Event::Type::Move, *this));
    TrimBuffer();
}

void Mouse::OnMouseLeave()
{
    bIsInWindow = false;
    Buffer.push(Event(Event::Type::Leave, *this));
    TrimBuffer();
}

void Mouse::OnMouseEnter()
{
    bIsInWindow = false;
    Buffer.push(Event(Event::Type::Enter, *this));
    TrimBuffer();
}

void Mouse::OnLeftPressed(int x, int y)
{
    Buffer.push(Event(Event::Type::LPress, *this));
    TrimBuffer();
    bLeftIsPressed = true;
    LeftPressedFuncs.Execute();
}

void Mouse::OnLeftReleased(int x, int y)
{
    Buffer.push(Event(Event::Type::LRelease, *this));
    TrimBuffer();
    bLeftIsPressed = false;
	LeftReleaseFuncs.Execute();
}

void Mouse::OnRightPressed(int x, int y)
{
    Buffer.push(Event(Event::Type::RPress, *this));
    TrimBuffer();
    bRightIsPressed = true;
	RightPressedFuncs.Execute();
}

void Mouse::OnRightReleased(int x, int y)
{
    Buffer.push(Event(Event::Type::RRelease, *this));
    TrimBuffer();
	bRightIsPressed = false;
	RightReleaseFuncs.Execute();
}

void Mouse::OnWheelUp(int x, int y)
{
    Buffer.push(Event(Event::Type::WheelUp, *this));
    TrimBuffer();
}

void Mouse::OnWheelDown(int x, int y)
{
    Buffer.push(Event(Event::Type::WheelDown, *this));
    TrimBuffer();
}

void Mouse::OnWheelDelta(int x, int y, int Delta)
{
    WheelDeltaCarry += Delta;
    while (WheelDeltaCarry >= WHEEL_DELTA)
    {
        WheelDeltaCarry -= WHEEL_DELTA;
        OnWheelUp(x, y);
    }
    while (WheelDeltaCarry <= -WHEEL_DELTA)
    {
        WheelDeltaCarry += WHEEL_DELTA;
        OnWheelDown(x, y);
    }
}

void Mouse::TrimBuffer()
{
    while (Buffer.size() > BufferSize)
    {
        Buffer.pop();
    }
}
