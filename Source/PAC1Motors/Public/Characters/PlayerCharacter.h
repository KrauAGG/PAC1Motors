#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "PlayerCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;
class UAnimMontage;

UCLASS()
class PAC1MOTORS_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();
    bool CanUsePortal() const { return !PortalToLeave.IsValid(); }
    void BlockPortalsUntilExit(const AActor* Portal) { PortalToLeave = Portal; }
    void NotifyLeftPortal(const AActor* Portal) { if (PortalToLeave.Get() == Portal) PortalToLeave.Reset(); }
    void ClearPortalBlock() { PortalToLeave.Reset(); }

protected:

    static constexpr float WALKSPEED = 250.f;
    static constexpr float RUNSPEED = 800.f;
    static constexpr float JUMPZVELOCITY = 200.f;

	virtual void BeginPlay() override;
    virtual void NotifyControllerChanged() override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> ShootAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> RunAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> InteractAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> AimAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    float ShootDamage = 25.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    float ShootRange = 5000.f;

    UPROPERTY(EditDefaultsOnly, Category = "Combat")
    FName MuzzleSocketName = TEXT("Muzzle");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
    TObjectPtr<UAnimMontage> FireMontage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Aim")
    float AimArmLength = 150.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Aim")
    FVector AimSocketOffset = FVector(0.f, 60.f, 60.f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Aim")
    float AimFOV = 70.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Aim", meta = (ClampMin = "0.1"))
    float AimInterpSpeed = 10.f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Camera|Aim")
    bool bIsAiming = false;

    float DefaultArmLength = 400.f;
    FVector DefaultSocketOffset = FVector::ZeroVector;
    float DefaultFOV = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction")
    float InteractRange = 300.f;

    //DEBUG
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Debug")
    bool bDrawInteractDebug = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interaction|Debug", meta = (ClampMin = "0.0"))
    float InteractDebugDrawTime = 3.f;
    //END DEBUG

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
    TObjectPtr<UStaticMeshComponent> WeaponMesh;


    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    TWeakObjectPtr<const AActor> PortalToLeave;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
	void Run();
	void StopRun();
    void Shoot();
    void Interact();
    void StartAim();
    void StopAim();

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
