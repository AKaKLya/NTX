#pragma once
#include <math.h>
#include <random>
#include <DirectXMath.h>

constexpr float PI = 3.14159265f;
constexpr double PI_D = 3.1415926535897932;

template <typename T>
constexpr auto sq(const T& x)
{
	return x * x;
}

template<typename T>
T wrap_angle(T theta)
{
	const T modded = fmod(theta, (T)2.0 * (T)PI_D);
	return (modded > (T)PI_D) ?
		(modded - (T)2.0 * (T)PI_D) :
		modded;
}

template<typename T>
constexpr T interpolate(const T& src, const T& dst, float alpha)
{
	return src + (dst - src) * alpha;
}

template<typename T>
constexpr T to_rad(T deg)
{
	return deg * PI / (T)180.0;
}


namespace RandomHelper
{
    void Initialize();

    float Float(float min, float max);

    int Int(int min, int max);
	uint64_t UInt64();
    bool Bool();

    bool Chance(float probability);
}

namespace Math
{
    DirectX::XMFLOAT4 XMFloat4Lerp(const DirectX::XMFLOAT4& a, const DirectX::XMFLOAT4& b, float t);

	float DegreesToRadians(float inV);
}
