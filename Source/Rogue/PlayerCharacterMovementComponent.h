// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "PlayerCharacterMovementComponent.generated.h"

/**
 * 
 */
class APlayerCharacter;
struct FInputActionValue;
UCLASS()
class ROGUE_API UPlayerCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()
public:
	UPlayerCharacterMovementComponent();

	APlayerCharacter* ResolvePlayer();


#pragma region PlayerMovmentProperties

	TObjectPtr<APlayerCharacter> Player = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Buoyancy")
	float NeutralBuoyancyAccel = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movment")
	float MovementSpeed = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thrusters")
	float VerticalSwimScale = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface")
	bool bClampToWaterSurface = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Surface", meta = (EditCondition = "bClampToWaterSurface"))
	float WaterSurfaceZ = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Thrusters")
	float DashImpulse = 650.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Braking")
	float StopBrakingDeceleration = 1800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Braking")
	bool bZeroVelocityWhenStopped = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Braking", meta = (EditCondition = "bZeroVelocityWhenStopped"))
	float StopVelocityThreshold = 15.0f;

	UPROPERTY(BlueprintReadWrite, Category = "Braking")
	bool bHasSwimInput = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Braking")
	bool bLerpToStop = true;

	bool bMoveInputActive = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Swimming")
	float NeutralBuoyancyForce = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Braking", meta = (EditCondition = "bLerpToStop"))
	float StopLerpSpeed = 2.5f;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Braking", meta = (EditCondition = "bLerpToStop"))
	float MinCrawlSpeed = 2.0f;

	bool bVerticalInputActive =false;

	bool bUseCameraPitchForForward;
	UPROPERTY(EditAnywhere, Category = "Swimming")
	float MaxSwimHeight = 2000.0f;

	UPROPERTY(EditAnywhere, Category = "Swimming")
	float VerticalLerpSpeedUp = 4.0f;

	UPROPERTY(EditAnywhere, Category = "Swimming")
	float VerticalSinkSpeedDown = 1.75f;

	UPROPERTY(EditAnywhere, Category = "Swimming")
	float VerticalClimbRate = 450.0f; 

	float SwimTurnSpeed = 120.0f;
	float SavedSwimYawRate = -1.0f;


	bool bHasLockedMoveYaw = false;
	float LockedMoveYaw = 0.0f;
	FVector2D LastRawInput = FVector2D::ZeroVector;

	float VerticalAxisInput = 0.0f;
	bool bHasLastMovementYaw = false;
	float LastMovementYaw = 0.0f;

	bool bRecenteringCamera = false;
	float TargetCameraYaw = 0.0f;
	bool bCameraYieldedToManualLook = false;

	double LastCameraRecenterTime = -10.0;
	double LastManualLookTime = -10.0;

	float TargetSwimZ = 0.0f;
	bool bHasTargetSwimZ = false;
#pragma endregion 

	
#pragma region Boost

	float BoostCooldown = 2.0f;

	UFUNCTION(BlueprintCallable, Category = "SwimSuit|Thrusters")
	void HandleBoost(const FVector& Direction);

	UFUNCTION(BlueprintPure, Category = "SwimSuit|Thrusters")
	bool CanBoost() const;

	UFUNCTION(BlueprintPure, Category = "SwimSuit|Thrusters")
	float GetRemainingBoostCooldown() const;



	void HandleVertical(const FInputActionValue& Value);

	void HandleVerticalStopped(const FInputActionValue& Value);

	void HandleCharacterMovement(const FInputActionValue& Value);

	void HandleLook(const FInputActionValue& Value);

	
#pragma endregion

private:
	float LastBoostTime = -BIG_NUMBER;
#pragma endregion






	void UpdateMovmentInputState();

	bool IsInAir() const;

protected:
	virtual void InitializeComponent() override;
	void UpdateCameraRecenterOnTurn(const FVector& MoveDir);
	virtual void PhysSwimming(float deltaTime, int32 Iterations) override;

	virtual void TickComponent(float DeltaTime,ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;

};
