
#include "Characters/PlayerCharacter.h"

#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Animation/AnimMontage.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameCollision.h"
#include "Camera/PlayerCameraManager.h"
#include "Interfaces/Interactable.h"
#include "Kismet/GameplayStatics.h"

APlayerCharacter::APlayerCharacter()
{
    
    //He suprimido a proposito los mensajes debug para mantener la pantalla y el log limpios
    PrimaryActorTick.bCanEverTick = true;

    /*
    // Mensaje en pantalla
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Hola des de C++"));
    }

    // Mensaje en el log de Unreal
    UE_LOG(LogTemp, Warning, TEXT("Hola des del log d'Unreal"));
    */

    GetCapsuleComponent()->InitCapsuleSize(42.f, 90.f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    WeaponMesh->SetupAttachment(GetMesh(), TEXT("WeaponSocket"));
    WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    UCharacterMovementComponent* MoveComp = GetCharacterMovement();
    MoveComp->bOrientRotationToMovement = true;
    MoveComp->RotationRate = FRotator(0.f, 540.f, 0.f);
    MoveComp->MaxWalkSpeed = WALKSPEED;
    MoveComp->JumpZVelocity = JUMPZVELOCITY;
    MoveComp->AirControl = 0.35f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 400.f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APlayerCharacter::NotifyControllerChanged()
{
    Super::NotifyControllerChanged();

    if (APlayerController* PC = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }


        if (PC->PlayerCameraManager)
        {
            PC->PlayerCameraManager->ViewPitchMin = -60.f;
            PC->PlayerCameraManager->ViewPitchMax = 30.f;
        }
    }
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction)
        {
            EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
        }
        if (LookAction)
        {
            EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
        }
        if (JumpAction)
        {
            EIC->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }
		if (RunAction)
		{
			EIC->BindAction(RunAction, ETriggerEvent::Started, this, &APlayerCharacter::Run);
			EIC->BindAction(RunAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopRun);
		}
        if (ShootAction)
        {
            EIC->BindAction(ShootAction, ETriggerEvent::Started, this, &APlayerCharacter::Shoot);
        }
        if (InteractAction)
        {
            EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &APlayerCharacter::Interact);
        }
    }
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D Input = Value.Get<FVector2D>();
    if (Controller == nullptr) return;

    const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
    const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(Forward, Input.Y);
    AddMovementInput(Right, Input.X);
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookAxis = Value.Get<FVector2D>();

    AddControllerYawInput(LookAxis.X);
    AddControllerPitchInput(LookAxis.Y);
}


void APlayerCharacter::Run()
{
	GetCharacterMovement()->MaxWalkSpeed = RUNSPEED;
}

void APlayerCharacter::StopRun()
{
    GetCharacterMovement()->MaxWalkSpeed = WALKSPEED;
}

void APlayerCharacter::Shoot()
{
    if (FireMontage)
    {
        PlayAnimMontage(FireMontage);
    }

    const FVector CamLocation = FollowCamera->GetComponentLocation();
    const FVector CamForward = FollowCamera->GetForwardVector();
    const float DistToCharacter = FVector::DotProduct(GetActorLocation() - CamLocation, CamForward);
    const FVector Start = CamLocation + CamForward * FMath::Max(DistToCharacter, 0.f);
    const FVector End = Start + CamForward * ShootRange;

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Weapon, Params);

    DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End,
        bHit ? FColor::Red : FColor::Green, false, 1.f, 0, 2.f);

    if (bHit && Hit.GetActor())
    {
        UE_LOG(LogTemp, Log, TEXT("Impacte a %s (os: %s)"),
            *GetNameSafe(Hit.GetActor()), *Hit.BoneName.ToString());

        UGameplayStatics::ApplyPointDamage(Hit.GetActor(), ShootDamage, CamForward, Hit,
            GetController(), this, UDamageType::StaticClass());
    }
}

void APlayerCharacter::Interact()
{
    const FVector Start = GetActorLocation();
    const FVector End = Start + FollowCamera->GetForwardVector() * InteractRange;

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

    if (bHit)
    {
        AActor* HitActor = Hit.GetActor();
        if (HitActor && HitActor->Implements<UInteractable>())
        {
            Cast<IInteractable>(HitActor)->Interact(this);
        }
    }
}