#include "Actors/PortalActor.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Engine/Engine.h"

// Sets default values
APortalActor::APortalActor()
{
	PrimaryActorTick.bCanEverTick = false;

	// 1. Create the trigger box as the root component, overlapping only Pawns
	BoxComponent = CreateDefaultSubobject<UBoxComponent>("BoxComponent");
	RootComponent = BoxComponent;
	BoxComponent->SetBoxExtent(FVector(60.0f, 120.0f, 150.0f));
	BoxComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// 2. Create the visual mesh for the portal surface with collision disabled
	PortalMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("PortalMeshComponent");
	PortalMeshComponent->SetupAttachment(RootComponent);
	PortalMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void APortalActor::BeginPlay()
{
	Super::BeginPlay();

	BoxComponent->OnComponentBeginOverlap.AddUniqueDynamic(this, &APortalActor::BeginOverlap);
}

void APortalActor::BeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResults)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!IsValid(Character)) return;

	// Determine destination: use TeleportTargetActor if assigned, otherwise transform the local TeleportOffset to world space
	const FVector Destination = IsValid(TeleportTargetActor)
		? TeleportTargetActor->GetActorLocation()
		: GetActorTransform().TransformPosition(TeleportOffset);

	Character->SetActorLocation(Destination);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.0f,
			FColor::Magenta,
			FString::Printf(TEXT("Teleported %s to %s"), *Character->GetName(), *Destination.ToString())
		);
	}
}