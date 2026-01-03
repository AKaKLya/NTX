#pragma once
#include "UI/DetailCustomizations/DetailCustomization.h"

class StaticMeshCompDetailCustom : public IDetailCustomization
{
public:
	StaticMeshCompDetailCustom();
	virtual void Register(ComponentBase* component) override;
	virtual std::string _GetClassName() override;
};

