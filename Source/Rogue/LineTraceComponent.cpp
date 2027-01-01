// Fill out your copyright notice in the Description page of Project Settings.

#include "LineTraceComponent.h"
#include "GameFramework/PlayerController.h"
#include "InteractableInterface.h"

constexpr ECollisionChannel ECC_Interactable = ECC_GameTraceChannel1;

ULineTraceComponent::ULineTraceComponent()
{
    PrimaryComponentTick.bCanEverTick = true;

    TraceLength = 50.0f;
}

TObjectPtr<UPrimitiveComponent> ULineTraceComponent::TraceItem(APlayerController* Controller)
{


    AActor* OwnerActor = GetOwner();
    if (!OwnerActor)
    {
        return nullptr;
    }


    FVector CharacterForward = OwnerActor->GetActorForwardVector();
    CharacterForward.Z = 0.0f;
    CharacterForward.Normalize();

    if (CharacterForward.IsNearlyZero())
    {
        CharacterForward = FVector::ForwardVector;
    }

 
    FVector TiltedForward = (CharacterForward + FVector(0.0f, 0.0f, -0.1f)).GetSafeNormal();

    FVector StartTrace = OwnerActor->GetActorLocation() + FVector(0.0f, 0.0f, 2.0f);

    float ActiveTraceLength = TraceLength; 
    float TraceRadius = 55.0f;
    float CapsuleHalfHeight = 65.0f;

    const FVector TraceEnd = StartTrace + (TiltedForward * ActiveTraceLength);

    FRotator TraceRotation = TiltedForward.Rotation();
    FQuat CapsuleOrientation = TraceRotation.Quaternion();

    FCollisionObjectQueryParams ObjectParams;
  
    ObjectParams.AddObjectTypesToQuery(ECC_Interactable);
    ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
  
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(OwnerActor);

    bHit = GetWorld()->SweepSingleByObjectType(Hit, StartTrace, TraceEnd, CapsuleOrientation, ObjectParams, FCollisionShape::MakeCapsule(TraceRadius, CapsuleHalfHeight), QueryParams);

    FColor DebugColor = bHit ? FColor::Green : FColor::Red;
    FVector VisualEndLocation = bHit ? Hit.Location : TraceEnd;

    DrawDebugCapsule(GetWorld(), StartTrace, CapsuleHalfHeight, TraceRadius, CapsuleOrientation, DebugColor, false, 0.0f, 0, 1.0f);
    DrawDebugCapsule(GetWorld(), VisualEndLocation, CapsuleHalfHeight, TraceRadius, CapsuleOrientation, DebugColor, false, 0.0f, 0, 1.0f);
    DrawDebugLine(GetWorld(), StartTrace, VisualEndLocation, DebugColor, false, 0.0f, 0, 2.0f);

    if (bHit)
    {
        FVector NudgedImpactPoint = Hit.ImpactPoint + (Hit.ImpactNormal * 2.0f);
        DrawDebugSphere(GetWorld(), NudgedImpactPoint, 10.0f,12, FColor::Yellow, false, 0.0f);

        AActor* HitActor = Hit.GetActor();
        if (HitActor && HitActor->Implements<UInteractableInterface>())
        {
            FVector TextLocation = Hit.ImpactPoint;
            if (UPrimitiveComponent* HitMesh = Hit.GetComponent())
            {
                TextLocation = HitMesh->Bounds.Origin + FVector(0.0f, 0.0f, HitMesh->Bounds.BoxExtent.Z +40.0f);
            }

            DrawDebugString(GetWorld(), TextLocation, TEXT("Press E to interact"), nullptr, FColor::Blue, 0.0f, true,3.0f);
        }
    }

    return Hit.GetComponent();
}
bool ULineTraceComponent::Interact()
{
    if (bHit)
    {
        AActor* HitActor = Hit.GetActor();
        if (HitActor && HitActor->Implements<UInteractableInterface>())
        {
            HitActor->Destroy();
          
            return true;
        }
    }
    return false;
}
void ULineTraceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (AActor* Owner = GetOwner())
    {
        if (APlayerController* PC = Cast<APlayerController>(Owner->GetInstigatorController()))
        {
            TraceItem(PC);
        }
        else if (UWorld* World = GetWorld())
        {
            APlayerController* LocalPC = World->GetFirstPlayerController();
            if (LocalPC)
            {
                TraceItem(LocalPC);
            }
        }
    }
}