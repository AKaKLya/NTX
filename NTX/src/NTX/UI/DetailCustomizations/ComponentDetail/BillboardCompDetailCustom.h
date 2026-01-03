#pragma once
#include "UI/DetailCustomizations/DetailCustomization.h"


class BillboardCompDetailCustom : public IDetailCustomization
{
	virtual void Register(ComponentBase* component) override;
	virtual std::string _GetClassName() override;
};

