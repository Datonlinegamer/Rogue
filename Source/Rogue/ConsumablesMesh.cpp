// Fill out your copyright notice in the Description page of Project Settings.


#include "ConsumablesMesh.h"
#include "Components/CapsuleComponent.h"
AConsumablesMesh::AConsumablesMesh()
{
    PrimaryActorTick.bCanEverTick = false;

 
    Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
    Capsule->SetupAttachment(GetStaticMeshComponent());
    Capsule->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

    
    Capsule->OnComponentBeginOverlap.AddDynamic(this, &AConsumablesMesh::OnOverlapBegin);
}


void AConsumablesMesh::Consumable_Implementation()
{}

void AConsumablesMesh::DisplayMessagePromptOnScreen_Implementation()
{}

void AConsumablesMesh::OnOverlapBegin(UPrimitiveComponent* OverlappedComp,AActor* OtherActor,UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,bool bFromSweep,const FHitResult& SweepResult)
{
   
    if (OtherActor && OtherActor != this && OtherActor->IsA(APawn::StaticClass()))
    {
        //DisplayMessagePromptOnScreen();
    }
}
