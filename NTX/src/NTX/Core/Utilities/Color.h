#pragma once
#include <initializer_list>


class Color
{
public:
	Color() = default;
	Color(float r,float g,float b,float a): R(r),G(g),B(b),A(a) {}
	Color(const Color& other) : R(other.R), G(other.G), B(other.B), A(other.A) {}

	static const Color& Zero()
	{
		static Color zero{ 0,0,0,0 };
		return zero;
	}

	bool operator==(const Color& other) const
	{
		return R == other.R && G == other.G && B == other.B && A == other.A;
	}

	float R;
	float G;
	float B;
	float A;
};

