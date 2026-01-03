#pragma once
#include <functional>
#include <string>

/*
Fast Copy this:

.h
#include "UI/DetailCustomizations/DetailCustomization.h"
: public IDetailCustomization
virtual void Register(ComponentBase* component) override;
virtual std::string _GetClassName() override;

.cpp
#include "imgui.h"
#include "imgui_internal.h"
#include "UI/DetailCustomizations/DetailCustomLibrary.h"
#include "Core/GameFramework/Component/"
*/

class IDetailCustomization
{
public:
	IDetailCustomization();
	virtual ~IDetailCustomization();
	virtual void Register(class ComponentBase* component) {};
	virtual std::string _GetClassName() { return ""; };
};

