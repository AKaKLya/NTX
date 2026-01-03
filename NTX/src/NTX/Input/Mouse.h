#pragma once
#include <utility>
#include <queue>
#include <memory>
#include <optional>
#include "Core/Delegate.h"
#include <vector>
/*
    鼠标消息 → 更新状态(X,Y,按钮状态) → 生成对应Event → 存入Buffer → 应用程序读取
    窗口内/外跟踪：通过SetCapture()/ReleaseCapture()实现
    滚轮累积：WheelDeltaCarry累积小幅度滚动
    事件上下文：每个事件包含发生时的完整鼠标状态
*/
DECLARE_DELEGATE(MouseClick);
struct RawDelta
{
    int x, y;
};

class Mouse
{
    friend class Window;

public:
    using MouseFuncType = void(*)();

    class Event
    {
    public:
        enum class Type : std::uint8_t
        {
            LPress, LRelease,
            RPress, RRelease,
            WheelUp, WheelDown,
            Move, Enter, Leave,
            Invalid
        };

        Event() : Type(Type::Invalid), bLeftIsPressed(false), bRightIsPressed(false), X(0), Y(0)
        {
        }

        Event(Type type, const Mouse& parent) :
            Type(type), bLeftIsPressed(parent.bLeftIsPressed), bRightIsPressed(parent.bRightIsPressed), X(parent.X),
            Y(parent.Y)
        {
        }

        bool IsValid() const { return Type != Type::Invalid; }
        Type GetType() const { return Type; }
        std::pair<int, int> GetPos() const { return {X, Y}; }
        int GetPosX() const { return X; }
        int GetPosY() const { return Y; }
        bool LeftIsPressed() const { return bLeftIsPressed; }
        bool RightIsPressed() const { return bRightIsPressed; }

    private:
        Type Type;
        bool bLeftIsPressed;
        bool bRightIsPressed;
        int X;
        int Y;
    };

    static Mouse* Get();
    Mouse() = default;
    Mouse(const Mouse&) = delete;
    Mouse& operator=(const Mouse&) = delete;

    std::pair<int, int> GetPos() const;
    int GetPosX() const;
    int GetPosY() const;
    void SetPosition(int x, int y);
    void SetPositionToCenter();

    bool IsInWindow() const;
    bool LeftIsPressed() const;
    bool RightIsPressed() const;
    Event Read();
    bool IsEmpty() const { return Buffer.empty(); }
    void Flush();
    std::optional<RawDelta> ReadRawDelta();
    void OnRawDelta(int dx, int dy);
    void TrimRawInputBuffer();

    void EnableRaw();
    void DisableRaw();
    bool RawEnabled() const;

	MouseClick& OnLeftPressedDelegate() { return LeftPressedFuncs; }
	MouseClick& OnLeftReleasedDelegate() { return LeftReleaseFuncs; }
	MouseClick& OnRightPressedDelegate() { return RightPressedFuncs; }
	MouseClick& OnRightReleasedDelegate() { return RightReleaseFuncs; }

private:
    void OnMouseMove(int x, int y);
    void OnMouseLeave();
    void OnMouseEnter();

    void OnLeftPressed(int x, int y);
    void OnLeftReleased(int x, int y);
    void OnRightPressed(int x, int y);
    void OnRightReleased(int x, int y);

    void OnWheelUp(int x, int y);
    void OnWheelDown(int x, int y);
    void OnWheelDelta(int x, int y, int Delta);
    void TrimBuffer();

    static constexpr unsigned int BufferSize = 16u;
    int X{};
    int Y{};
    bool bIsInWindow = false;
    bool bLeftIsPressed = false;
    bool bRightIsPressed = false;
    bool bRawEnabled = false;
    std::queue<Event> Buffer;
    std::queue<RawDelta> rawDeltaBuffer;
    int WheelDeltaCarry = 0;

private:
    MouseClick LeftPressedFuncs;
    MouseClick LeftReleaseFuncs;
    MouseClick RightPressedFuncs;
    MouseClick RightReleaseFuncs;
};
