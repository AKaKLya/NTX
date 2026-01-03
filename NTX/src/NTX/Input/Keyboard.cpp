#include "ntxpch.h"
#include "Keyboard.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"

Keyboard* Keyboard::Get()
{
    return RuntimeGlobalContext::GetInstance().m_Keyboard.get();
}

void Keyboard::Flush()
{
    FlushKey();
    FlushChar();
}

bool Keyboard::KeyIsPressed(UCHAR keycode) const
{
    return keystates[keycode];
}

std::optional<Keyboard::Event> Keyboard::ReadKey()
{
    if (keybuffer.size() > 0u)
    {
        Keyboard::Event e = keybuffer.front();
        keybuffer.pop();
        return e;
    }
    return {};
}

bool Keyboard::KeyIsEmpty() const
{
    return keybuffer.empty();
}

void Keyboard::FlushKey()
{
    keybuffer = std::queue<Event>();
}

char Keyboard::ReadChar()
{
    if (charbuffer.size() > 0u)
    {
        UCHAR charcode = charbuffer.front();
        charbuffer.pop();
        return charcode;
    }
    return 0;
}

bool Keyboard::CharIsEmpty() const
{
    return charbuffer.empty();
}

void Keyboard::FlushChar()
{
    charbuffer = std::queue<char>();
}

void Keyboard::EnableAutorepeat()
{
    bAutorepeatEnabled = true;
}

void Keyboard::DisableAutorepeat()
{
    bAutorepeatEnabled = false;
}

bool Keyboard::AutorepeatIsEnabled() const
{
    return bAutorepeatEnabled;
}

void Keyboard::ProcessHeldKeys()
{
    for (int keycode = 0; keycode < nKeys; ++keycode)
    {
        if (keystates[keycode])
        {
            OnKeyHeldFuncs.Execute(static_cast<UCHAR>(keycode));
        }
    }
}

void Keyboard::OnKeyPressed(UCHAR keycode)
{
    keystates[keycode] = true;
    keybuffer.push(Event(Event::Type::Press, keycode));
    TrimBuffer(keybuffer);
    OnKeyPressedFuncs.Execute(keycode);
}

void Keyboard::OnKeyReleased(UCHAR keycode)
{
    keystates[keycode] = false;
    keybuffer.push(Event(Event::Type::Release, keycode));
    TrimBuffer(keybuffer);
    OnKeyReleasedFuncs.Execute(keycode);
}

void Keyboard::OnChar(char character)
{
    charbuffer.push(character);
    TrimBuffer(charbuffer);
}

void Keyboard::ClearState()
{
    keystates.reset();
}
