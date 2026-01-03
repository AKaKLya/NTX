#pragma once
#include "Core/GameFramework.h"
#include <DirectXCollision.h>


class Camera : public AActor
{
public:
    Camera();
    virtual ~Camera();
    CLASS_BODY(Camera, AActor)
    virtual void Tick(float DeltaTime) override;

    void Reset();
    void Rotate(float dx, float dy);
    void Translate(DirectX::XMFLOAT3 translation);

    DirectX::XMMATRIX GetMatrix();
    virtual bool ShouldSerialize() override { return false; }

    bool bRightClick = false;
    bool bMouseInEditor = false;
private:
    void Move(UCHAR keycode);
    class Keyboard* Kbd;
    class Mouse* Mse;
    float CameraSpeed = 1;
    static constexpr float travelSpeed = 12.0f;
    static constexpr float rotationSpeed = 0.004f;
    std::pair<int, int> OriginalMousePos;  // 按下右键时的原始位置

    unsigned int RightPressedHandle = 0;
    unsigned int RightReleasedHandle = 0;
    unsigned int KeyHeldHandle = 0;;
};
