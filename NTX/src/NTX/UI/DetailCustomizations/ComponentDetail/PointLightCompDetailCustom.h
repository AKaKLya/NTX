#pragma once
#include "UI/DetailCustomizations/DetailCustomization.h"


class PointLightCompDetailCustom : public IDetailCustomization
{
public:
	PointLightCompDetailCustom();
	virtual void Register(ComponentBase* component) override;
	virtual std::string _GetClassName() override;
};