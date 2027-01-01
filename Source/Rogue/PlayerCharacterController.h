// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PlayerCharacterController.generated.h"

/**
 * 
 */
class UInputMappingContext;
class UInputAction;
class UPlayerCharacterMovementComponent;
struct FInputActionValue;

UCLASS()
class ROGUE_API APlayerCharacterController : public APlayerController
{
	GENERATED_BODY()
public:
	APlayerCharacterController();



protected:
	virtual void BeginPlay() override;

private:

	TObjectPtr<ACharacter> Character = nullptr;
#pragma region Input

	UPROPERTY(EditDefaultsOnly, Category = "MovementProperies")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "MovementProperies")
	TObjectPtr<UInputAction> LookAction; 

	UPROPERTY(EditDefaultsOnly, Category = "MovementProperies")
	TObjectPtr<UInputAction> VerticalAction; 
	UPROPERTY(EditDefaultsOnly, Category = "MovementProperies")
	TObjectPtr<UInputAction> PickUpAction; 

	UPROPERTY(EditDefaultsOnly, Category = "MovementProperies")
	TObjectPtr<UInputMappingContext> IMC;

#pragma endregion


#pragma region PlayerProperties
	
	
	virtual void OnPossess(APawn* InPawn) override;

#pragma endregion

	TObjectPtr<	UPlayerCharacterMovementComponent >MoveComponent;
	void UpdateMovmentInputState();



	UFUNCTION(BlueprintCallable, Category = "Input")
	void AttemptLook2D(const FVector2D& Value);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void AttemptVerticalMovement(const float& Value);

	UFUNCTION(BlueprintCallable, Category = "Input", meta = (DisplayName = "Attempt Movement 2D"))
	void AttemptMovment2D(const FVector2D& Value);

	UFUNCTION(BlueprintCallable, Category = "Input", meta = (DisplayName = "Pickup"))
	void AttemptPickUp(bool bValue);
	
	

};
