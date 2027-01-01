// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LineTraceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ROGUE_API ULineTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULineTraceComponent();
	
	TObjectPtr<UPrimitiveComponent> TraceItem(APlayerController* Controller);


	UFUNCTION(BlueprintCallable, Category = "Interaction")

	bool Interact();
protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "LineTrace")
	bool bHit;
	AActor* GetHoveredActor() const { return Hit.GetActor(); }
private:

	UPROPERTY(EditAnywhere, Category = "LineTrace")
	double TraceLength = 450.0;
	FHitResult Hit;
	UPROPERTY(EditDefaultsOnly)
	TEnumAsByte<ECollisionChannel> ItemTraceChannel;

	UPROPERTY(EditDefaultsOnly)
	TWeakObjectPtr<AActor>ThisActor;

	TWeakObjectPtr <AActor>LastiActor;

		
};
