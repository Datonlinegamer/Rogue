// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"
class UPlayerCharacterMovementComponent;
class UCameraComponent;
class USpringArmComponent;
class PlayerCharacterMovementComponent;
UCLASS()
class ROGUE_API APlayerCharacter : public ACharacter
{

	GENERATED_BODY()
public:
	// Sets default values for this character's properties
	
	APlayerCharacter(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	UPROPERTY(EditDefaultsOnly, Category = "PlayerProperties")
	TObjectPtr< UPlayerCharacterMovementComponent> PlayerCharacterMovementComponent;

	UPROPERTY(EditDefaultsOnly, Category = "CameraProperties")
	TObjectPtr<UCameraComponent>CameraComponent;
	
	
	UPROPERTY(EditDefaultsOnly, Category = "CameraProperties")
	TObjectPtr<USpringArmComponent>SpringArmComponent;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	

};
