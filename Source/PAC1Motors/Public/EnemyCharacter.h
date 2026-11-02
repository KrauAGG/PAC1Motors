#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class UAnimMontage;
class UMaterialInstanceDynamic;
class UDamageType;
class AController;
class UPrimitiveComponent;

UCLASS()
class PAC1MOTORS_API AEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AEnemyCharacter();
    virtual void Tick(float DeltaTime) override;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health", meta = (ClampMin = "1.0"))
    float MaxHealth = 100.f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Health")
    float Health = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
    TMap<FName, float> BoneDamageMultipliers;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UAnimMontage> HitMontage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
    TObjectPtr<UAnimMontage> DeathMontage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Death", meta = (ClampMin = "0.0"))
    float DelayBeforeFade = 1.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Death", meta = (ClampMin = "0.1"))
    float FadeDuration = 1.5f;

    UFUNCTION()
    void HandlePointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy,
        FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName,
        FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser);

    void Die();
    void StartFade();

private:
    bool bIsDead = false;
    bool bFading = false;
    float FadeElapsed = 0.f;
    FTimerHandle FadeTimerHandle;

    UPROPERTY()
    TArray<TObjectPtr<UMaterialInstanceDynamic>> FadeMaterials;
};
