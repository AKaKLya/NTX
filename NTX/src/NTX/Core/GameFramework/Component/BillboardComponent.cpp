#include "ntxpch.h"
#include "BillboardComponent.h"
#include "Core/GameFramework/Actor.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"
#include "Graphics/Camera.h"
#include <cmath>
BillboardComponent::BillboardComponent(AActor* Owner, const std::string& texPath) : ComponentBase(Owner), TexturePath(texPath)
{
	m_Billboard = std::make_unique<Billboard>(texPath);
	cam = RuntimeGlobalContext::GetInstance().m_camera;
}

void BillboardComponent::OnRenderer(float DeltaTime)
{
	if (m_Owner == nullptr)
	{
		return;
	}
	m_Billboard->SetPosition(m_Owner->GetLocation());
	CalculateBillboardScale();
	CalculateBillboardRotation();
	m_Billboard->Draw();
}

void BillboardComponent::SetScaleParm(float MinScale, float MaxScale, float MinDistance, float MaxDistance)
{
	m_MinScale = MinScale;
	m_MaxScale = MaxScale;
	m_MinDistance = MinDistance;
	m_MaxDistance = MaxDistance;
}

void BillboardComponent::SetTexPath(const std::string& texPath)
{
	TexturePath = texPath;
	m_Billboard->SetTexture(TexturePath);
}

void BillboardComponent::CalculateBillboardRotation()
{
	using namespace DirectX;

	// 获取Billboard位置和摄像机位置
	XMFLOAT3 billboardPos = m_Owner->GetLocation();
	XMFLOAT3 cameraPos = cam->GetLocation();

	// 计算从Billboard指向摄像机的方向
	XMVECTOR billboardPosVec = XMLoadFloat3(&billboardPos);
	XMVECTOR cameraPosVec = XMLoadFloat3(&cameraPos);
	XMVECTOR toCameraVec = XMVectorSubtract(cameraPosVec, billboardPosVec);

	// 标准化方向向量
	toCameraVec = XMVector3Normalize(toCameraVec);

	// 计算Yaw（绕Y轴旋转）
	float yaw = atan2f(XMVectorGetX(toCameraVec), XMVectorGetZ(toCameraVec));

	// 计算Pitch（绕X轴旋转）
	float horizontalDistance = sqrtf(
		XMVectorGetX(toCameraVec) * XMVectorGetX(toCameraVec) +
		XMVectorGetZ(toCameraVec) * XMVectorGetZ(toCameraVec)
	);
	float pitch = -atan2f(XMVectorGetY(toCameraVec), horizontalDistance);

	// 设置旋转（Roll保持为0）
	m_Billboard->SetRotation({ pitch, yaw, 0.0f });
}

void BillboardComponent::CalculateBillboardScale()
{
	using namespace DirectX;

	// 获取摄像机位置和Billboard位置
	XMFLOAT3 camLocation = cam->GetLocation();
	XMFLOAT3 selfLocation = m_Owner->GetLocation();

	// 计算距离
	XMVECTOR camVec = XMLoadFloat3(&camLocation);
	XMVECTOR selfVec = XMLoadFloat3(&selfLocation);
	XMVECTOR distanceVec = XMVector3Length(camVec - selfVec);

	float distance;
	XMStoreFloat(&distance, distanceVec);

	// 根据距离计算缩放
	// 距离越远，缩放越大；距离越近，缩放越小
	float scale = CalculateScaleByDistance(distance);

	// 设置统一的缩放（保持比例）
	m_Billboard->SetScale({ scale, scale, scale });

}

float BillboardComponent::CalculateScaleByDistance(float distance)
{
	// 确保距离在有效范围内
	distance = std::max(distance, m_MinDistance);
	distance = std::min(distance, m_MaxDistance);

	// 使用线性插值计算缩放
	// 距离越远，缩放越大（从最小缩放到最大缩放）
	float t = (distance - m_MinDistance) / (m_MaxDistance - m_MinDistance);
	float scale = m_MinScale + t * (m_MaxScale - m_MinScale);

	return scale;
}
