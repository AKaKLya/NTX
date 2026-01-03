#include "ntxpch.h"
#include "Math.h"

static std::mt19937_64 s_Generator;


void RandomHelper::Initialize()
{
	std::random_device rd;
	s_Generator = std::mt19937_64(rd());
}

float RandomHelper::Float(float min, float max)
{
	std::uniform_real_distribution<float> dist(min, max);
	return dist(s_Generator);
}

int RandomHelper::Int(int min, int max)
{
	std::uniform_int_distribution<int> dist(min, max);
	return dist(s_Generator);
}

uint64_t RandomHelper::UInt64()
{
	std::uniform_int_distribution<uint64_t> dist;
	return dist(s_Generator);
}

bool RandomHelper::Bool()
{
	std::uniform_int_distribution<int> dist(0, 1);
	return dist(s_Generator) == 1;
}

bool RandomHelper::Chance(float probability)
{
	std::uniform_real_distribution<float> dist(0.0f, 1.0f);
	return dist(s_Generator) <= probability;
}

namespace Math
{
	DirectX::XMFLOAT4 XMFloat4Lerp(const DirectX::XMFLOAT4& a, const DirectX::XMFLOAT4& b, float t)
	{
		t = std::clamp(t, 0.0f, 1.0f); // ȷ�� t �� [0,1] ��Χ��

		return DirectX::XMFLOAT4{
			a.x + (b.x - a.x) * t,
			a.y + (b.y - a.y) * t,
			a.z + (b.z - a.z) * t,
			a.w + (b.w - a.w) * t
		};
	}
	float DegreesToRadians(float inV)
	{
		return inV * (PI / 180.0f);
	}
}

