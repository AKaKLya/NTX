#pragma once
#include <queue>
#include <bitset>
#include <memory>
#include <optional>
#include "Core/Delegate.h"

/*
    Windows消息 → 更新keystates(实时状态) → 生成Event → 存入keybuffer → 应用程序读取
    自动重复控制：通过lParam & 0x40000000检测重复按键
    状态跟踪：std::bitset<256>跟踪256个键的实时状态
    事件缓冲：std::queue<Event>保存按键历史
    字符输入：单独的charbuffer处理文本输入
    -----------------------------------
    if (keyboard.KeyIsPressed('W'))
    {
        // 持续向前移动
        character.MoveForward();
    }

    while (!keyboard.CharIsEmpty())
    {
        char ch = keyboard.ReadChar();
        textInput += ch;
    }
*/

using UCHAR = unsigned char;

DECLARE_DELEGATE_OneParam(KeyboardEvent,UCHAR)

class Keyboard
{
   
    friend class Window;
public:
    //-----------//
    class Event
    {
    public:
        enum class Type
        {
            Press,
            Release,
            Invalid
        };

        Event() : type(Type::Invalid), code(0)
        {
        }

        Event(Type t, UCHAR c) : type(t), code(c)
        {
        }

        bool IsPress() const { return type == Type::Press; }
        bool IsRelease() const { return type == Type::Release; }
        bool IsValid() const { return type != Type::Invalid; }
        UCHAR GetCode() const { return code; }

    private:
        Type type;
        UCHAR code;
    };

    //-----------//
    static Keyboard* Get();
    Keyboard() = default;
    Keyboard(const Keyboard&) = delete;
    Keyboard& operator=(const Keyboard&) = delete;

    // Flush Key and Char Buffers
    void Flush();

    //---Key Event---//
    bool KeyIsPressed(UCHAR keycode) const;
    std::optional<Event> ReadKey();
    bool KeyIsEmpty() const;
    void FlushKey();

    //---Char Event---//
    char ReadChar();
    bool CharIsEmpty() const;
    void FlushChar();

    //---Autorepeat Control---//
    void EnableAutorepeat();
    void DisableAutorepeat();
    bool AutorepeatIsEnabled() const;
    void ProcessHeldKeys();
	KeyboardEvent& OnKeyPressedDelegate() { return OnKeyPressedFuncs; }
	KeyboardEvent& OnKeyReleasedDelegate() { return OnKeyReleasedFuncs; }
    KeyboardEvent& OnKeyHeldDelegate() { return OnKeyHeldFuncs; }
private:
    void OnKeyPressed(UCHAR keycode);
    void OnKeyReleased(UCHAR keycode);
    void OnChar(char character);
    void ClearState();

    template <class T>
    static void TrimBuffer(std::queue<T>& buffer)
    {
        while (buffer.size() > bufferSize)
        {
            buffer.pop();
        }
    }

    static constexpr unsigned int nKeys = 256;
    static constexpr unsigned int bufferSize = 16;
    bool bAutorepeatEnabled = false;
    std::bitset<nKeys> keystates;
    std::queue<Event> keybuffer;
    std::queue<char> charbuffer;

   KeyboardEvent OnKeyPressedFuncs;
   KeyboardEvent OnKeyReleasedFuncs;
   KeyboardEvent OnKeyHeldFuncs;
};
