#pragma once
#include "ComponentBase.h"
#include "Graphics/Drawable/Billboard.h"
#include <string>
#include <memory>

class BillboardComponent : public ComponentBase
{
public:
	FRIEND_BODY
	CLASS_BODY(BillboardComponent, ComponentBase)
	BillboardComponent(AActor* Owner,const std::string& texPath = "assets\\Resources\\S_Actor.PNG");
	virtual void OnRenderer(float DeltaTime) override;

	void SetScaleParm(float MinScale,float MaxScale,float MinDistance,float MaxDistance);
	
	std::string GetTexPath() { return TexturePath; }
	void SetTexPath(const std::string& texPath);

private:
	std::string TexturePath;
	void CalculateBillboardRotation();
	void CalculateBillboardScale();
	float CalculateScaleByDistance(float distance);
	class Camera* cam;
	std::unique_ptr<Billboard> m_Billboard;

	// 缩放参数
	float m_MinScale = 0.05f;     // 最小缩放
	float m_MaxScale = 3.0f;     // 最大缩放  
	float m_MinDistance = 1.0f;  // 开始缩小的最小距离
	float m_MaxDistance = 100.0f; // 达到最大缩放的距离
};

