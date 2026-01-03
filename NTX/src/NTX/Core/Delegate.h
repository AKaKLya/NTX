#pragma once
#include <vector>
#include <functional>
#include <algorithm>
class UObject;
class AActor;

template<typename... ParamTypes>
class TDelegate
{
public:
	using FuncType = std::function<void(ParamTypes...)>;
	using FDelegateHandle = unsigned int;

	FDelegateHandle Bind(AActor* Object, FuncType Func)
	{
		if (Object && Func)
		{
			FDelegateHandle handle = ++NextHandleID;
			Bindings.emplace_back(Binding{ handle, Object, std::move(Func) });
			return handle;
		}
		return 0;
	}

	void UnBind(FDelegateHandle Handle)
	{
		std::erase_if(Bindings, [Handle](const Binding& b)
		{
			return b.handle == Handle;
		});
	}

	void UnBind(AActor* Object)
	{
		if (!Object) return;

		std::erase_if(Bindings, [Object](const Binding& b)
		{
			return b.object == Object;
		});
	}

	void Execute(ParamTypes... Params)
	{
		// 执行时创建一个副本，避免迭代器失效
		auto bindingsCopy = Bindings;

		for (auto& binding : bindingsCopy)
		{
			if (binding.object != nullptr && binding.func)
			{
				binding.func(std::forward<ParamTypes>(Params)...);
			}
		}
	}

private:
	struct Binding
	{
		FDelegateHandle handle;
		AActor* object;
		FuncType func;
	};

	std::vector<Binding> Bindings;
	static inline int NextHandleID = 1;
};

#define DECLARE_DELEGATE(DelegateName) using DelegateName = TDelegate<>;
#define DECLARE_DELEGATE_OneParam(DelegateName, Param1) using DelegateName = TDelegate<Param1>;
#define DECLARE_DELEGATE_TwoParams(DelegateName, Param1, Param2) using DelegateName = TDelegate<Param1, Param2>;