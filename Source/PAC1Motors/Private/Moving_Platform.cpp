#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetMobility(EComponentMobility::Movable);
	SetRootComponent(Root);

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	PlatformMesh->SetupAttachment(Root);
	PlatformMesh->SetMobility(EComponentMobility::Movable);
}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	StartLocation = GetActorLocation();
	EndLocation = GetActorTransform().TransformPosition(TargetOffset);
}

void AMovingPlatform::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (WaitRemaining > 0.f)
    {
        WaitRemaining -= DeltaTime;
        return;
    }

    const FVector Goal = bGoingToEnd ? EndLocation : StartLocation;
    const FVector NewLocation = FMath::VInterpConstantTo(GetActorLocation(), Goal, DeltaTime, Speed);
    SetActorLocation(NewLocation);

    if (NewLocation.Equals(Goal, 0.1f))
    {
        bGoingToEnd = !bGoingToEnd;
        WaitRemaining = WaitTime;
    }
}

