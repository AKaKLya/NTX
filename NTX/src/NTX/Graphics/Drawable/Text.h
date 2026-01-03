#pragma once
#include <string>
#include <d2d1.h>
#include "NTX/Graphics/Graphics.h"
#include "Core/Utilities/Color.h"


class Text
{
public:
	Text(const std::wstring& str, int fontSize,float x, float y, float width = 200, float height = 10);
	Text(const std::wstring& str, int fontSize,float x, float y, const Color& color, float width = 200, float height = 10);
	Text(const std::wstring& str, int fontSize, float x, float y, float width = 200, float height = 10, const Color& color = {1.0f,1.0f,1.0f,1.0f}, const Color& shadowColor = { 0.0f,0.0f,0.0f,1.0f }, float shadowoffsetX = 3, float shadowOffsetY = 3);

	virtual void Draw();
	void SetText(const std::string& str);
	void SetText(const std::wstring& str);
protected:
	Graphics* Gfx;
	std::wstring text;
	float X;
	float Y;
	Color TextColor{1,1,1,1};
	float Width;
	float Height;
	int FontSize;

	Color ShadowColor{0,0,0,0};
	float ShadowOffsetX{0};
	float ShadowOffsetY{0};
};
