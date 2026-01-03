#pragma once
#include "UI/DetailCustomizations/DetailCustomization.h"

class SceneCompDetailCustom : public IDetailCustomization
{
public:
	SceneCompDetailCustom();
	virtual void Register(ComponentBase* component) override;
	virtual std::string _GetClassName() override;
};

