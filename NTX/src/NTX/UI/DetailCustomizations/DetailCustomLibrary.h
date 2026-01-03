#pragma once
#include <DirectXMath.h>
#include <string>


namespace DetailCustomLibrary
{
	void DrawVec3Control(const std::string& Label, DirectX::XMFLOAT3& Values,const char* Format = "%.2f", float ResetValue = 0.0f, float ColumnWidth = 80.f);
	void DrawFileSelector(const std::string& Folder,const std::string& Label,std::function<void(const std::string&)> Func);
	void OnDragTarget(const std::string& DragType,std::function<void(const std::string&)> Func);
};

