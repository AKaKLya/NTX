#pragma once

#include "Bindable.h"
#include "BindableCodex.h"
#include <memory>
#include <unordered_map>
#include <type_traits>

class Codex
{
public:
	template<class T, typename...Params>
	static std::shared_ptr<T> Resolve(Params&&...p)
	{
		static_assert(std::is_base_of<Bindable, T>::value, "Can only resolve classes derived from Bindable");
		return Get().Resolve_<T>(std::forward<Params>(p)...);
	}
private:
	template<class T, typename...Params>
	std::shared_ptr<T> Resolve_(Params&&...p)
	{
		const auto key = T::GenerateUID(std::forward<Params>(p)...);
		const auto i = binds.find(key);
		if (i == binds.end())
		{
			auto bind = std::make_shared<T>(std::forward<Params>(p)...);
			binds[key] = bind;
			return bind;
		}
		else
		{
			return std::static_pointer_cast<T>(i->second);
		}
	}
	static Codex& Get()
	{
		static Codex codex;
		return codex;
	}
private:
	std::unordered_map<std::string, std::shared_ptr<Bindable>> binds;
};