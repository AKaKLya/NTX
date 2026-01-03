#include "ntxpch.h"
#include "Text.h"
#include <locale>
#include <codecvt>
#include "Core/GameFramework/RuntimeGlobalContext.h"

/** WString **/
Text::Text(const std::wstring& str, int fontSize, float x, float y, float width, float height)
	:text(str), FontSize(fontSize), X(x), Y(y), Width(width), Height(height)
{
	Gfx = RuntimeGlobalContext::GetInstance().m_Gfx;
}

Text::Text(const std::wstring& str, int fontSize, float x, float y, const Color& color, float width, float height)
	:text(str), FontSize(fontSize), X(x), Y(y), TextColor(color), Width(width), Height(height)
{
	Gfx = RuntimeGlobalContext::GetInstance().m_Gfx;
} 

Text::Text(const std::wstring& str, int fontSize, float x, float y, float width, float height,const Color& color, const Color& shadowColor, float shadowoffsetX, float shadowOffsetY)
	:text(str), FontSize(fontSize),X(x), Y(y), TextColor(color), ShadowColor(shadowColor), ShadowOffsetX(shadowoffsetX), ShadowOffsetY(shadowOffsetY), Width(width), Height(height)
{
	Gfx = RuntimeGlobalContext::GetInstance().m_Gfx;
}


void Text::Draw()
{
	if (Gfx == nullptr)
	{
		return;
	}
	if (ShadowColor != Color::Zero())
	{
		Gfx->Text(text, FontSize,X + ShadowOffsetX, Y + ShadowOffsetY, ShadowColor, Width, Height);
	}
	Gfx->Text(text, FontSize,X,Y, TextColor,Width,Height);
}

void Text::SetText(const std::string& str)
{
	std::wstring wstr(str.begin(),str.end());
	text = wstr;
}

void Text::SetText(const std::wstring& str)
{
	text = str;
}
