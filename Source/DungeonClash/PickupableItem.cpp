#include "PickupableItem.h"
#include "Components/BoxComponent.h"
#include "DungeonClashCharacter.h"
#include "Components/CapsuleComponent.h"
#include "NiagaraFunctionLibrary.h"

// Sets default values
APickupableItem::APickupableItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the item mesh
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>("ItemMesh");

	// Create the pickup trigger collision component
	PickupTrigger = CreateDefaultSubobject<UBoxComponent>("PickupTrigger");
	PickupTrigger->SetupAttachment(ItemMesh);

	// Bind the pickup trigger overlap method
	PickupTrigger->OnComponentBeginOverlap.AddDynamic(this, &APickupableItem::OnPickupTriggerOverlapBegin);
}

// Called when the game starts or when spawned
void APickupableItem::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void APickupableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// rotate constantly
	AddActorWorldRotation(FRotator(pitch, yaw, roll));
}

void APickupableItem::PickedUp()
{
	if (!IsValid(GetWorld())) return;

	// play the picked up sound
	if (IsValid(sb_PickedUp))
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), sb_PickedUp, GetActorLocation());
	}

	// spawn the pick up particles
	if (ns_PickUpParticles != NULL)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			ns_PickUpParticles,
			PickupTrigger->GetComponentLocation()
		);
	}
}

void APickupableItem::OnPickupTriggerOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!IsValid(OtherActor)) return;
	
	ADungeonClashCharacter* PlayerCharacter = Cast<ADungeonClashCharacter>(OtherActor);
	if (!IsValid(PlayerCharacter)) return;
	
	UCapsuleComponent* CapsuleComp = Cast<UCapsuleComponent>(OtherComp);
	if (!IsValid(CapsuleComp)) return;
	
	if (CapsuleComp != PlayerCharacter->GetCapsuleComponent()) return;
	// if player's capsule component overlapped with the trigger:

	PickedUp();

	// destroy the item
	Destroy();
}

