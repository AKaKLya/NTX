#pragma once
#include "Tickable.h"


#define CLASS_BODY(ThisName, ParentName) \
public:\
    static std::string GetStaticClassName() { return std::string(#ThisName); } \
    virtual std::string _GetClassName() override { return std::string(#ThisName); };

class UObject : public Tickable
{
public:
    UObject() = default;
    virtual ~UObject() = default;
    virtual void Tick(float DeltaTime) {};

public:
    static const char* GetStaticClassName() { return "UObject"; }
    virtual std::string _GetClassName() { return "UObject"; } ;
	virtual UObject* _GetParentObject() {return nullptr;}
};


template<class To, class From>
inline To* Cast(From* ThisClass)
{
	static_assert(std::is_base_of<To, From>::value || std::is_base_of<From, To>::value,
		"To and From must be in the same inheritance hierarchy.");
    if (ThisClass == nullptr)
    {
        return nullptr;
    }

    if (ThisClass->_GetClassName() == To::GetStaticClassName())
    {
        return static_cast<To*>(ThisClass);
    }
    else
    {
		return dynamic_cast<To*>(ThisClass);
    }
    return nullptr;
}