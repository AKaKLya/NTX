#include "ntxpch.h"
#include "Camera.h"
#include "imgui.h"
#include "Input/Keyboard.h"
#include "Graphics.h"
#include "Core/Utilities/Math/Math.h"
#include "Input/Mouse.h"
#include "Windows/Window.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"


Camera::Camera()
{
    Name = "Camera";
    ClassName = "Camera";
    Reset();
    Kbd = Keyboard::Get();
    Mse = Mouse::Get();

    RightPressedHandle = Mse->OnRightPressedDelegate().Bind(this, [this]()
    {
		if (bMouseInEditor == false)
		{
			return;  // 不在场景窗口内，不处理
		}
        OriginalMousePos = Mse->GetPos();

        RuntimeGlobalContext::GetInstance().m_Window->ConfineCursor();
        RuntimeGlobalContext::GetInstance().m_Window->DisableCursor();
        bRightClick = true;

        Mse->SetPositionToCenter();
	});

    RightReleasedHandle = Mse->OnRightReleasedDelegate().Bind(this, [this]()
    {
        if (!bRightClick) return;
        RuntimeGlobalContext::GetInstance().m_Window->FreeCursor();
        RuntimeGlobalContext::GetInstance().m_Window->EnableCursor();

        Mse->SetPosition(OriginalMousePos.first, OriginalMousePos.second);

        bRightClick = false;
    });

    KeyHeldHandle = Kbd->OnKeyHeldDelegate().Bind(this, [this](UCHAR keycode)
    {
        if (bRightClick)
        {
            Move(keycode);
        }
    });
}

Camera::~Camera()
{
    Mse->OnRightPressedDelegate().UnBind(this);
    Mse->OnRightReleasedDelegate().UnBind(this);
    Kbd->OnKeyHeldDelegate().UnBind(this);
}

void Camera::Tick(float DeltaTime)
{
    if(bRightClick)
    {
        const auto delta = Mse->ReadRawDelta();
        if (delta)
        {
            Rotate(DeltaTime * 30 * delta->x, DeltaTime * 30 * delta->y);
            Mse->SetPosition(OriginalMousePos.first, OriginalMousePos.second);
        }
    }
}


DirectX::XMMATRIX Camera::GetMatrix()
{
    using namespace DirectX;

    const XMVECTOR forwardBaseVector = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
    DirectX::XMFLOAT3 Rotation = GetRotation();
    const auto lookVector = XMVector3Transform(forwardBaseVector,XMMatrixRotationRollPitchYaw(Rotation.y, Rotation.z, 0.0f) );

    const auto camPosition = XMLoadFloat3(&GetLocationRef());
    const auto camTarget = camPosition + lookVector;
    return XMMatrixLookAtLH(camPosition, camTarget, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

    /*
    * camPosition：相机在世界空间中的位置 - camTarget：相机看向的目标点  - (0,1,0)：上方向向量 - 世界空间的 +Y 轴
    */
}

void Camera::Reset()
{
    SetLocation({ 0.0f,7.5f,-18.0f });
    SetRotation({0.0f,0.0f,0.0f});
}

void Camera::Rotate(float dx, float dy)
{
    DirectX::XMFLOAT3 Rotation = GetRotation();
    float Rotationx = Rotation.x;
    float Rotationz = wrap_angle(Rotation.z + dx * rotationSpeed);
    float Rotationy = std::clamp(Rotation.y + dy * rotationSpeed, 0.995f * -PI / 2.0f, 0.995f * PI / 2.0f);
    SetRotation(DirectX::XMFLOAT3(Rotationx, Rotationy, Rotationz));
}

void Camera::Translate(DirectX::XMFLOAT3 translation)
{
    using namespace DirectX;
    XMFLOAT3 Rotation = GetRotation();
    XMFLOAT3 Position = GetLocation();
    XMStoreFloat3(&translation, XMVector3Transform(XMLoadFloat3(&translation),
        XMMatrixRotationRollPitchYaw(Rotation.y, Rotation.z, 0.0f) *XMMatrixScaling(travelSpeed, travelSpeed, travelSpeed)));
    Position = { Position.x + translation.x, Position.y + translation.y, Position.z + translation.z };
    SetLocation(Position);
}

void Camera::Move(UCHAR keycode)
{
    if (bRightClick)
    {
        float DeltaTime = RuntimeGlobalContext::GetInstance().DeltaTime;
        float Offset = CameraSpeed * DeltaTime;

        switch (keycode)
        {
            case 'W': Translate({ 0.0f, 0.0f, Offset }); break;
            case 'S': Translate({ 0.0f, 0.0f, -Offset }); break;
            case 'A': Translate({ -Offset, 0.0f, 0.0f }); break;
            case 'D': Translate({ Offset, 0.0f, 0.0f }); break;
            case 'Q': Translate({ 0.0f, -Offset, 0.0f }); break;
            case 'E': Translate({ 0.0f, Offset, 0.0f }); break;
        }
    }
}
