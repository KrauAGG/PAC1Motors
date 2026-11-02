#include "EnemyCharacter.h"
#include "Animation/AnimMontage.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameCollision.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"

AEnemyCharacter::AEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Weapon, ECR_Ignore);

    USkeletalMeshComponent* MeshComp = GetMesh();
    MeshComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    MeshComp->SetCollisionResponseToAllChannels(ECR_Ignore);
    MeshComp->SetCollisionResponseToChannel(ECC_Weapon, ECR_Block);
}

void AEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

    Health = MaxHealth;
    OnTakePointDamage.AddDynamic(this, &AEnemyCharacter::HandlePointDamage);

    const int32 NumMaterials = GetMesh()->GetNumMaterials();
    for (int32 i = 0; i < NumMaterials; ++i)
    {
        if (UMaterialInstanceDynamic* MID = GetMesh()->CreateAndSetMaterialInstanceDynamic(i))
        {
            FadeMaterials.Add(MID);
        }
    }
}

void AEnemyCharacter::HandlePointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy,
    FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName,
    FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser)
{
    if (bIsDead) return;

    const float* Found = BoneDamageMultipliers.Find(BoneName);
    const float Multiplier = Found ? *Found : 1.f;
    const float FinalDamage = Damage * Multiplier;
    Health -= FinalDamage;

    UE_LOG(LogTemp, Log, TEXT("%s: os '%s' x%.2f -> dany %.1f, vida %.1f"),
        *GetName(), *BoneName.ToString(), Multiplier, FinalDamage, Health);

    if (Health <= 0.f)
    {
        Die();
    }
    else if (HitMontage)
    {
        PlayAnimMontage(HitMontage);
    }
}

void AEnemyCharacter::Die()
{
    bIsDead = true;

    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetCharacterMovement()->DisableMovement();

    float Duration = 0.f;
    if (DeathMontage)
    {
        Duration = PlayAnimMontage(DeathMontage);
    }

    GetWorldTimerManager().SetTimer(FadeTimerHandle, this, &AEnemyCharacter::StartFade,
        FMath::Max(Duration + DelayBeforeFade, 0.01f), false);
}

void AEnemyCharacter::StartFade()
{
    bFading = true;
    FadeElapsed = 0.f;
    SetActorTickEnabled(true);
}

void AEnemyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bFading) return;

    FadeElapsed += DeltaTime;
    const float Alpha = FMath::Clamp(FadeElapsed / FadeDuration, 0.f, 1.f);

    for (UMaterialInstanceDynamic* MID : FadeMaterials)
    {
        if (MID)
        {
            MID->SetScalarParameterValue(TEXT("Fade"), 1.f - Alpha);
        }
    }

    if (Alpha >= 1.f)
    {
        Destroy();
    }
}