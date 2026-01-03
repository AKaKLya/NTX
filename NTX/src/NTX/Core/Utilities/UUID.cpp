#include "ntxpch.h"
#include "UUID.h"
#include "Core/Utilities/Math/Math.h"
#include <unordered_map>

UID::UID() 
{
	m_UUID = RandomHelper::UInt64();
}

UID::UID(uint64_t uid)
{
	m_UUID = uid;
}
