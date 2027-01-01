// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMeshActor.h"
#include "InteractableInterface.h"
#include "ConsumablesMesh.generated.h"

/**
 * 
 */
class UCapsuleComponent;
UCLASS()
class ROGUE_API AConsumablesMesh : public AStaticMeshActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:
    AConsumablesMesh();
    void TryPickup(AActor* TargetActor);

    UPROPERTY(EditDefaultsOnly, Category = "Capsule")
    TObjectPtr<UCapsuleComponent> Capsule;

  

  
    virtual void Consumable_Implementation() override;
    virtual void DisplayMessagePromptOnScreen_Implementation() override;

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
