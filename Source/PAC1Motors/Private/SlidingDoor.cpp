#include "SlidingDoor.h"
#include "Characters/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameCollision.h"

ASlidingDoor::ASlidingDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    Root->SetMobility(EComponentMobility::Movable);
    SetRootComponent(Root);

    FrameMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrameMesh"));
    FrameMesh->SetupAttachment(Root);

    LeftDoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftDoorMesh"));
    LeftDoorMesh->SetupAttachment(Root);
    LeftDoorMesh->SetMobility(EComponentMobility::Movable);

    RightDoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightDoorMesh"));
    RightDoorMesh->SetupAttachment(Root);
    RightDoorMesh->SetMobility(EComponentMobility::Movable);

    OpenZone = CreateDefaultSubobject<USphereComponent>(TEXT("OpenZone"));
    OpenZone->SetupAttachment(Root);
    OpenZone->InitSphereRadius(OpenDistance);
    GameCollision::MakePawnSensor(OpenZone);

    CloseZone = CreateDefaultSubobject<USphereComponent>(TEXT("CloseZone"));
    CloseZone->SetupAttachment(Root);
    CloseZone->InitSphereRadius(CloseDistance);
    GameCollision::MakePawnSensor(CloseZone);
}

void ASlidingDoor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    OpenZone->SetSphereRadius(OpenDistance);
    CloseZone->SetSphereRadius(FMath::Max(CloseDistance, OpenDistance));
}

void ASlidingDoor::BeginPlay()
{
    Super::BeginPlay();

    LeftClosedLocation = LeftDoorMesh->GetRelativeLocation();
    RightClosedLocation = RightDoorMesh->GetRelativeLocation();

    OpenZone->OnComponentBeginOverlap.AddDynamic(this, &ASlidingDoor::OnOpenZoneBeginOverlap);
    CloseZone->OnComponentEndOverlap.AddDynamic(this, &ASlidingDoor::OnCloseZoneEndOverlap);
}

bool ASlidingDoor::IsPlayer(AActor* Actor, UPrimitiveComponent* Comp) const
{
    const APlayerCharacter* Player = Cast<APlayerCharacter>(Actor);
    return Player && Comp == Player->GetCapsuleComponent();
}

void ASlidingDoor::OnOpenZoneBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (Mode == EDoorMode::Automatic && IsPlayer(OtherActor, OtherComp))
    {
        Open();
    }
}

void ASlidingDoor::OnCloseZoneEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (IsPlayer(OtherActor, OtherComp))
    {
        Close();
    }
}

void ASlidingDoor::Interact(AActor* Interactor)
{
    if (Mode != EDoorMode::Interaction) return;

    if (bOpen)
    {
        Close();
    }
    else if (CloseZone->IsOverlappingActor(Interactor)) 
    {
        Open();
    }
}

void ASlidingDoor::Open()
{
    bOpen = true;
    SetActorTickEnabled(true);
}

void ASlidingDoor::Close()
{
    bOpen = false;
    SetActorTickEnabled(true);
}

void ASlidingDoor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    const float Target = bOpen ? 1.f : 0.f;
    Alpha = FMath::FInterpConstantTo(Alpha, Target, DeltaTime, 1.f / OpenDuration);

    const float Eased = FMath::InterpEaseInOut(0.f, 1.f, Alpha, 2.f);
    const FVector Offset = SlideAxis.GetSafeNormal() * SlideDistance * Eased;

    LeftDoorMesh->SetRelativeLocation(LeftClosedLocation - Offset);
    RightDoorMesh->SetRelativeLocation(RightClosedLocation + Offset);

    if (FMath::IsNearlyEqual(Alpha, Target))
    {
        SetActorTickEnabled(false);
    }
}

