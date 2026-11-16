#include "Portal.h"
#include "Characters/PlayerCharacter.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameCollision.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"

APortal::APortal()
{
    PrimaryActorTick.bCanEverTick = false;

    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);

    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    Trigger->SetupAttachment(Root);
    Trigger->SetBoxExtent(FVector(30.f, 100.f, 150.f));
    Trigger->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
    GameCollision::MakePawnSensor(Trigger);

    PortalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalMesh"));
    PortalMesh->SetupAttachment(Trigger);

    ExitPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("ExitPoint"));
    ExitPoint->SetupAttachment(Root);
    ExitPoint->SetRelativeLocation(FVector(180.f, 0.f, 0.f));
}

void APortal::BeginPlay()
{
    Super::BeginPlay();

    Trigger->OnComponentBeginOverlap.AddDynamic(this, &APortal::OnTriggerBeginOverlap);
    Trigger->OnComponentEndOverlap.AddDynamic(this, &APortal::OnTriggerEndOverlap);

    if (!LinkedPortal)
    {
        UE_LOG(LogTemp, Warning, TEXT("%s no té LinkedPortal assignat"), *GetName());
    }
}

void APortal::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!LinkedPortal) return;

    APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor);
    if (Player && OtherComp == Player->GetCapsuleComponent() && Player->CanUsePortal())
    {
        TeleportPlayer(Player);
    }
}

void APortal::OnTriggerEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor);
    if (Player && OtherComp == Player->GetCapsuleComponent())
    {
        Player->NotifyLeftPortal(this);
    }
}

void APortal::TeleportPlayer(APlayerCharacter* Player)
{
    const FTransform Exit = LinkedPortal->ExitPoint->GetComponentTransform();

    FVector Destination = Exit.GetLocation();
    Destination.Z += Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FRotator Facing(0.f, Exit.Rotator().Yaw, 0.f);

    Player->BlockPortalsUntilExit(LinkedPortal);
    Player->GetCharacterMovement()->StopMovementImmediately();

    if (!Player->TeleportTo(Destination, Facing))
    {
        Player->ClearPortalBlock();
        return;
    }

    if (AController* PC = Player->GetController())
    {
        PC->SetControlRotation(Facing);
    }

    if (!LinkedPortal->Trigger->IsOverlappingComponent(Player->GetCapsuleComponent()))
    {
        Player->ClearPortalBlock();
    }
}
