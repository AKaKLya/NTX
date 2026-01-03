#pragma once
#include "Actor.h"

class APlayerController : public AActor
{
public:
	Actor_FRIEND_BODY
public:
	APlayerController();
	virtual ~APlayerController();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	static const char* GetStaticClassName() { return "APlayerController"; }
	virtual std::string _GetClassName() override { return "APlayerController"; }

protected:
	std::string ClassName{ "APlayerController" };
	std::string Name{ "PlayerController" };

private:

};

