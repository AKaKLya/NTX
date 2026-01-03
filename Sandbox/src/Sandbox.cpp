#include "NTX.h"
#include "NTX/Core/EntryPoint.h"

#include <iostream>
class Sandbox : public Application
{
public:
	Sandbox()
	{
		NTX_INFO("Launch");

	}

};



Application* CreateApplication()
{
	return new Sandbox();
}

