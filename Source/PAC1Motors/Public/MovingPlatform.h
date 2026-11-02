// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class PAC1MOTORS_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	AMovingPlatform();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform")
    TObjectPtr<USceneComponent> Root;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Platform")
    TObjectPtr<UStaticMeshComponent> PlatformMesh;

    // Destí, relatiu a la posició i rotació de la plataforma (espai local).
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Platform", meta = (MakeEditWidget = "true"))
    FVector TargetOffset = FVector(0.f, 0.f, 400.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Platform", meta = (ClampMin = "1.0"))
    float Speed = 200.f;

    // Segons d'espera a cada extrem.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Platform", meta = (ClampMin = "0.0"))
    float WaitTime = 1.5f;

private:	
    FVector StartLocation;
    FVector EndLocation;
	bool bGoingToEnd = true;
	float WaitRemaining = 0.f;

};
