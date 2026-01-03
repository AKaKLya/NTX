#pragma once

extern Application* CreateApplication();

int main()
{
	Logger::Initialize();
	auto App = CreateApplication();
	App->Run();
	delete App;
}