// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacterController.h"
#include "GameFrameWork/Character.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerCharacterMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "LineTraceComponent.h"

APlayerCharacterController::APlayerCharacterController()
{}

void APlayerCharacterController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (IMC)
		{
			Subsystem->AddMappingContext(IMC, 0);
		}
	}

	if (APawn* ControlledPawn = GetPawn())
	{
		Character = Cast<ACharacter>(ControlledPawn);
		if (Character)
		{
			MoveComponent = Cast<UPlayerCharacterMovementComponent>(Character->GetCharacterMovement());
		}
	}
}

void APlayerCharacterController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	Character = Cast<ACharacter>(InPawn);
	MoveComponent = Character? Cast<UPlayerCharacterMovementComponent>(Character->GetCharacterMovement()): nullptr;
}

void APlayerCharacterController::AttemptMovment2D(const FVector2D& Value)
{
	if (!IsValid(MoveComponent))
	{
		return;
	}

	MoveComponent->HandleCharacterMovement(FInputActionValue(Value));
}
void APlayerCharacterController::AttemptPickUp(bool bValue)
{
	if (!bValue)
	{
		return;
	}

 
	if (!Character)
	{
		return;
	}

	ULineTraceComponent* Line = Character->FindComponentByClass<ULineTraceComponent>();
	if (!Line)
	{
		return;
	}

	Line->Interact();
}
void APlayerCharacterController::AttemptLook2D(const FVector2D& Value)
{
	if (IsValid(MoveComponent))
	{
		MoveComponent->HandleLook(FInputActionValue(Value));
	}
}
void APlayerCharacterController::AttemptVerticalMovement(const float& Value)
{
	if (IsValid(MoveComponent))
	{
		MoveComponent->HandleVertical(Value);

	}
}


