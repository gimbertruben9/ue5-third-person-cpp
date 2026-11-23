#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PortalActor.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

/**
 * Portal actor with an animated material mesh that teleports overlapping characters to a target location.
 */
UCLASS()
class MYPROJECT_API APortalActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APortalActor();

protected:
	// Box trigger volume used to detect when a character enters the portal
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UBoxComponent* BoxComponent;

	// Visual mesh displaying the animated portal material
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* PortalMeshComponent;

	// Optional reference to an actor in the level (e.g., TargetPoint) marking the teleport destination
	UPROPERTY(EditInstanceOnly, Category = "Portal Settings")
	AActor* TeleportTargetActor;

	// Fallback world coordinates for teleportation if no TeleportTargetActor is assigned (includes a movable 3D gizmo)
	UPROPERTY(EditAnywhere, Category = "Portal Settings", meta = (MakeEditWidget = "true"))
	FVector TeleportOffset = FVector(500.0f, 0.0f, 100.0f);

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Callback executed when an actor overlaps the portal trigger box
	UFUNCTION()
	void BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResults);
};