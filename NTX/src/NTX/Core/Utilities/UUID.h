#pragma once
#include <xhash>

class UID
{
public:
	UID();
	UID(uint64_t uuid);
	UID(const UID&) = default;

	operator uint64_t() const { return m_UUID; }
private:
	uint64_t m_UUID;
};


namespace std
{
	template<>
	struct hash<UID>
	{
		size_t operator()(const UID& uid) const
		{
			return hash<uint64_t>()((uint64_t)uid);
		}
	};
}
