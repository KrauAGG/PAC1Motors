

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/Interactable.h"
#include "SlidingDoor.generated.h"

class UStaticMeshComponent;
class USphereComponent;

UENUM(BlueprintType)
enum class EDoorMode : uint8
{
	Automatic,
	Interaction
};

UCLASS()
class PAC1MOTORS_API ASlidingDoor : public AActor, public IInteractable
{
	GENERATED_BODY()
	
public:	
	ASlidingDoor();

	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

	virtual void Interact(AActor* Interactor) override;

	UFUNCTION(BlueprintCallable, Category = "Door")
	void Open();

	UFUNCTION(BlueprintCallable, Category = "Door")
	void Close();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<UStaticMeshComponent> FrameMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<UStaticMeshComponent> LeftDoorMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door")
	TObjectPtr<UStaticMeshComponent> RightDoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "OpenSettings")
	EDoorMode Mode = EDoorMode::Automatic;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OpenSettings")
	TObjectPtr<USphereComponent> OpenZone;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OpenSettings")
	TObjectPtr<USphereComponent> CloseZone;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "OpenSettings", meta = (ClampMin = "0.0"))
	float SlideDistance = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "OpenSettings", meta = (ClampMin = "0.1"))
	float OpenDuration = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door")
	FVector SlideAxis = FVector(0.f, 1.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door", meta = (ClampMin = "0.0"))
	float OpenDistance = 250.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Door", meta = (ClampMin = "0.0"))
	float CloseDistance = 450.f;

	UFUNCTION()
	void OnOpenZoneBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnCloseZoneEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);


private:
	bool IsPlayer(AActor* Actor, UPrimitiveComponent* Comp) const;

	bool bOpen = false;
	float Alpha = 0.f;
	FVector LeftClosedLocation;
	FVector RightClosedLocation;
	
	
};
