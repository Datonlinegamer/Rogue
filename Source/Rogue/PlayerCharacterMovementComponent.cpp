// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacterMovementComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "PlayerCharacter.h"



UPlayerCharacterMovementComponent::UPlayerCharacterMovementComponent()
{
	GravityScale = 0.0f;
	Buoyancy = 1.0f;
	MaxSwimSpeed = 1.0f;
	BrakingDecelerationSwimming = 150.0f;
	bOrientRotationToMovement = false;
	bUseControllerDesiredRotation = false;
	RotationRate = FRotator(240.0f, 300.0f, 240.0f);

}


APlayerCharacter* UPlayerCharacterMovementComponent::ResolvePlayer()
{
	if (!IsValid(Player))
	{
		Player = Cast<APlayerCharacter>(GetCharacterOwner());
		if (!IsValid(Player))
		{
			Player = Cast<APlayerCharacter>(GetOwner());
		}
	}
	return Player;
}

void UPlayerCharacterMovementComponent::InitializeComponent()
{
	Super::InitializeComponent();
	SetMovementMode(MOVE_Swimming);
	ResolvePlayer();
}

void UPlayerCharacterMovementComponent::HandleCharacterMovement(const FInputActionValue& Value)
{
	APlayerCharacter* ResolvedPlayer = ResolvePlayer();
	if (!IsValid(ResolvedPlayer) || !ResolvedPlayer->GetController())
	{
		return;
	}

	const FVector2D RawInput = Value.Get<FVector2D>();
	bMoveInputActive = !RawInput.IsNearlyZero();
	 UpdateMovmentInputState();

	if (!bMoveInputActive)
	{
		return;
	}

	FVector2D Input = RawInput;
	if (Input.SizeSquared() > 1.0f)
	{
		Input.Normalize();
	}

	const bool bInAir = IsInAir();

	if (!FMath::IsNearlyZero(Input.X))
	{
		if (!bInAir)
		{
			const float DeltaTime = GetWorld() ? GetWorld()->GetDeltaSeconds() : 0.0f;
			ResolvedPlayer->AddActorLocalRotation(FRotator(0.0f, Input.X * MovementSpeed * DeltaTime, 0.0f));
		}
		else
		{
			ResolvedPlayer->AddMovementInput(ResolvedPlayer->GetActorRightVector().GetSafeNormal(), Input.X);
		}
	}
	if (!FMath::IsNearlyZero(Input.Y))
	{
		const FVector MoveForward = bUseCameraPitchForForward? ResolvedPlayer-> GetActorForwardVector().GetSafeNormal(): FVector(Player-> GetActorForwardVector().X,Player-> GetActorForwardVector().Y, 0.0f).GetSafeNormal();

		Player->AddMovementInput(MoveForward, Input.Y);
	}
}
void UPlayerCharacterMovementComponent::HandleLook(const FInputActionValue& Value)
{
	APlayerCharacter* ResolvedPlayer = ResolvePlayer();
	if (!IsValid(ResolvedPlayer))
	{
		return;
	}

	const FVector2D Look = Value.Get<FVector2D>();
	ResolvedPlayer->AddControllerYawInput(Look.X);
	ResolvedPlayer->AddControllerPitchInput(Look.Y);
}
void UPlayerCharacterMovementComponent::UpdateMovmentInputState()
{
	bHasSwimInput = bMoveInputActive || bVerticalInputActive;
}
bool UPlayerCharacterMovementComponent::IsInAir() const
{
	if (bVerticalInputActive || IsFalling())
	{
		return true;
	}

	const ACharacter* Character = GetCharacterOwner();
	const UWorld* World = GetWorld();
	const UCapsuleComponent* Capsule = Character ? Character->GetCapsuleComponent() : nullptr;
	if (!World || !Character || !Capsule)
	{
		return false;
	}

	const FVector Start = GetActorLocation();
	const FVector End = Start - FVector(0.0f, 0.0f, Capsule->GetScaledCapsuleHalfHeight() + 8.0f);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SwimFloorTrace), false);
	QueryParams.AddIgnoredActor(Character);
	FHitResult Hit;
	const bool bHitFloor = World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams);

	const float MinFloorNormalZ = GetWalkableFloorZ(); 
	return !bHitFloor || Hit.ImpactNormal.Z < MinFloorNormalZ;
}
void UPlayerCharacterMovementComponent::UpdateCameraRecenterOnTurn(const FVector& MoveDir)
{
	if (!Player->Controller || MoveDir.IsNearlyZero()) return;

	const float MoveYaw = MoveDir.Rotation().Yaw;
	const float ControlYaw =Player-> Controller->GetControlRotation().Yaw;
	const float ActorYaw =Player-> GetActorRotation().Yaw;

	const float DeltaFromCamera = FMath::Abs(FMath::FindDeltaAngleDegrees(ControlYaw, MoveYaw));const float DeltaFromLastMove = bHasLastMovementYaw? FMath::Abs(FMath::FindDeltaAngleDegrees(LastMovementYaw, MoveYaw)): 0.0f;

	const bool bReversedInput = bHasLastMovementYaw && (DeltaFromLastMove > 135.0f);
	const bool bMovingAwayFromCamera = DeltaFromCamera > 110.0f;

	if (bReversedInput || bMovingAwayFromCamera)
	{
		
		TargetCameraYaw = ActorYaw;
		bRecenteringCamera = true;
	}

	LastMovementYaw = MoveYaw;
	bHasLastMovementYaw = true;
}
void UPlayerCharacterMovementComponent::PhysSwimming(float deltaTime, int32 Iterations)
{
	if (MovementMode != MOVE_Swimming)
	{
		SetMovementMode(MOVE_Swimming);
	}

	const bool bActivelyInputting = bHasSwimInput || !GetPendingInputVector().IsNearlyZero();

	if (!bActivelyInputting && !FMath::IsNearlyZero(NeutralBuoyancyAccel) && UpdatedComponent)
	{
		Velocity.Z += NeutralBuoyancyAccel * deltaTime;
	}

	const float SavedBraking = BrakingDecelerationSwimming;

	if (!bActivelyInputting && bLerpToStop)
	{
		BrakingDecelerationSwimming = 0.0f;


		Velocity = FMath::VInterpTo(Velocity, FVector::ZeroVector, deltaTime, StopLerpSpeed);

		if (Velocity.SizeSquared() <= FMath::Square(MinCrawlSpeed))
		{
			Velocity = FVector::ZeroVector;
		}
	}
	else if (!bActivelyInputting)
	{
		BrakingDecelerationSwimming = StopBrakingDeceleration;
	}

	Super::PhysSwimming(deltaTime, Iterations);

	BrakingDecelerationSwimming = SavedBraking;


	if (bClampToWaterSurface && UpdatedComponent)
	{
		FVector Location = UpdatedComponent->GetComponentLocation();
		if (Location.Z > WaterSurfaceZ)
		{
			Location.Z = WaterSurfaceZ;
			FHitResult Hit;
			SafeMoveUpdatedComponent(Location - UpdatedComponent->GetComponentLocation(), UpdatedComponent->GetComponentQuat(), true, Hit);
			if (Velocity.Z > 0.0f)
			{
				Velocity.Z = 0.0f;
			}
		}
	}
}

void UPlayerCharacterMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (MovementMode != MOVE_Swimming)
	{
		SetMovementMode(MOVE_Swimming);
	}

	if ( !FMath::IsNearlyZero(NeutralBuoyancyForce))
	{
		AddForce(FVector(0.0f, 0.0f, NeutralBuoyancyForce));
	}
	const bool bInAir = IsInAir();
	
	
		if (bInAir)
		{
			if (SavedSwimYawRate < 0.0f && !FMath::IsNearlyZero(RotationRate.Yaw))
			{
				SavedSwimYawRate = RotationRate.Yaw;
			}
			RotationRate.Yaw = 0.0f;
		}
		else if (SavedSwimYawRate >= 0.0f)
		{
			RotationRate.Yaw = SavedSwimYawRate;
			SavedSwimYawRate = -1.0f;
		}
	
	if ( MovementMode == MOVE_Swimming)
	{
		FVector Location = GetActorLocation();
		const float PrevZ = Location.Z;

		if (bVerticalInputActive && bHasTargetSwimZ)
		{
			
			const float ClampedTargetZ = FMath::Min(TargetSwimZ, MaxSwimHeight);
			Location.Z = FMath::FInterpTo(Location.Z, ClampedTargetZ, DeltaTime, VerticalLerpSpeedUp);
		}
		else
		{
		
			Location.Z = FMath::FInterpTo(Location.Z, Location.Z - VerticalSinkSpeedDown * 100.0f, DeltaTime, VerticalSinkSpeedDown);
		}

	
		if (Location.Z > MaxSwimHeight)
		{
			Location.Z = MaxSwimHeight;
			if (Velocity.Z > 0.0f)
			{
				Velocity.Z = 0.0f;
			}
		}

		const float DeltaZ = Location.Z - PrevZ;
		if (!FMath::IsNearlyZero(DeltaZ))
		{

			FHitResult Hit;
			const FVector MoveDelta(0.0f, 0.0f, DeltaZ);
			SafeMoveUpdatedComponent(MoveDelta, Player->GetActorRotation(), true, Hit);

			if (Hit.bBlockingHit)
			{
				const FVector Remaining = MoveDelta * (1.0f - Hit.Time);
				const FVector SlideDelta = FVector::VectorPlaneProject(Remaining, Hit.Normal);
				if (!SlideDelta.IsNearlyZero())
				{
					FHitResult SlideHit;
					SafeMoveUpdatedComponent(SlideDelta,Player-> GetActorRotation(), true, SlideHit);
				}
			}
		}
	}
}

void UPlayerCharacterMovementComponent::HandleBoost(const FVector& Direction)
{
}

bool UPlayerCharacterMovementComponent::CanBoost() const
{
	return false;
}

float UPlayerCharacterMovementComponent::GetRemainingBoostCooldown() const
{
	return 0.0f;
}

void UPlayerCharacterMovementComponent::HandleVertical(const FInputActionValue& Value)
{
	const float Axis = Value.Get<float>();
	APlayerCharacter* ResolvedPlayer = ResolvePlayer();
	VerticalAxisInput = FMath::Clamp(Axis, -1.0f, 1.0f);
	bVerticalInputActive = !FMath::IsNearlyZero(VerticalAxisInput);
	UpdateMovmentInputState();

	UCharacterMovementComponent* MoveComp = ResolvedPlayer-> GetCharacterMovement();
	if (MoveComp && SavedSwimYawRate < 0.0f && !FMath::IsNearlyZero(MoveComp->RotationRate.Yaw))
	{
		SavedSwimYawRate = MoveComp->RotationRate.Yaw;
	}

	if (!bVerticalInputActive)
	{
		return;
	}

	const float CurrentZ = GetActorLocation().Z;
	if (!bHasTargetSwimZ)
	{
		TargetSwimZ = CurrentZ;
		bHasTargetSwimZ = true;
	}

	const float DeltaTime = GetWorld() ? GetWorld()->GetDeltaSeconds() : 0.0f;TargetSwimZ = FMath::Clamp(TargetSwimZ + VerticalAxisInput * VerticalClimbRate * DeltaTime,-UE_LARGE_WORLD_MAX,MaxSwimHeight);

	
	
	ResolvedPlayer->AddMovementInput(FVector::UpVector, VerticalAxisInput *VerticalSwimScale);
	
}

void UPlayerCharacterMovementComponent::HandleVerticalStopped(const FInputActionValue& Value)
{
	VerticalAxisInput = 0.0f;
	bVerticalInputActive = false;
	bHasTargetSwimZ = false;
	UpdateMovmentInputState();

	
		if (SavedSwimYawRate >= 0.0f)
		{
			RotationRate.Yaw = SavedSwimYawRate;
			SavedSwimYawRate = -1.0f;
		}
	
}