#include "EnemyRoomManager.h"
#include "Components/BoxComponent.h"
#include "DungeonClashCharacter.h"
#include "EnemyManager.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "ActorSequenceComponent.h"
#include "ActorSequencePlayer.h"

// Sets default values
AEnemyRoomManager::AEnemyRoomManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create the entrance trigger collision component
	EntranceTrigger = CreateDefaultSubobject<UBoxComponent>("EntranceTrigger");

	// Bind the entrance trigger overlap method
	EntranceTrigger->OnComponentEndOverlap.AddDynamic(this, &AEnemyRoomManager::OnEntranceTriggerOverlapEnd);
}

// Called when the game starts or when spawned
void AEnemyRoomManager::BeginPlay()
{
	Super::BeginPlay();

	// deactivate the barriers at the start to let the player in
	SetBarriersActive(false, false, false);
}

// Called every frame
void AEnemyRoomManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEnemyRoomManager::SetBarriersActive(bool active, bool playAnim, bool playSound)
{
	for (AActor* Barrier : GatewayBarriers)
	{ // iterate through all gateway barriers

		// enable/disable barrier collision
		Barrier->SetActorEnableCollision(active);
		
		// play the barrier open/close sound
		if (playSound && IsValid(EnemyManager))
			EnemyManager->PlayBarrierSound(Barrier, active);
		
		if (playAnim)
		{
			UActorSequenceComponent* BarrierCloseAnimSeq = Barrier->GetComponentByClass<UActorSequenceComponent>();
			if (IsValid(BarrierCloseAnimSeq))
			{
				if (active)
				{ // close

					// play the barrier close animation
					BarrierCloseAnimSeq->PlaySequence();
				}
				else
				{ // open

					UActorSequencePlayer* SeqPlayer = BarrierCloseAnimSeq->GetSequencePlayer();
					if (IsValid(SeqPlayer))
					{
						// play the barrier close animation in reverse
						SeqPlayer->PlayReverse();
					}
				}
			}
		}
	}
}

void AEnemyRoomManager::OnEntranceTriggerOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (bIsEnemyRoomActive || bIsEnemyRoomFinished) return;
	// if the room is not active already and not finished yet:

	if (!IsValid(OtherActor)) return;

	ADungeonClashCharacter* PlayerCharacter = Cast<ADungeonClashCharacter>(OtherActor);
	if (!IsValid(PlayerCharacter)) return;

	UCapsuleComponent* CapsuleComp = Cast<UCapsuleComponent>(OtherComp);
	if (!IsValid(CapsuleComp)) return;

	if (CapsuleComp != PlayerCharacter->GetCapsuleComponent()) return;
	// if player's capsule component finished overlapping with the trigger:

	bIsEnemyRoomActive = true;

	// activate the barriers to lock the player inside the room
	SetBarriersActive(true);

	if (IsValid(EnemyManager))
	{
		// set this room as the current enemy room
		EnemyManager->SetCurrentEnemyRoom(this);
	}
}

void AEnemyRoomManager::OnAllWavesFinished()
{
	bIsEnemyRoomFinished = true;
	bIsEnemyRoomActive = false;

	// deactivate the barriers to let the player out
	SetBarriersActive(false);
}

int AEnemyRoomManager::GetWaveCount()
{
	return WaveDataArray.Num();
}

int AEnemyRoomManager::GetEnemySpawnCountInWave(int waveIndex)
{
	if (waveIndex < 0 || waveIndex >= GetWaveCount()) return 0;

	return WaveDataArray[waveIndex].EnemySpawnDataArray.Num();
}

AActor* AEnemyRoomManager::GetEnemySpawnPoint(int waveIndex, int enemyIndex)
{
	if (waveIndex < 0 || waveIndex >= GetWaveCount()) return nullptr;
	if (enemyIndex < 0 || enemyIndex >= GetEnemySpawnCountInWave(waveIndex)) return nullptr;

	int spawnPointIndex = WaveDataArray[waveIndex].EnemySpawnDataArray[enemyIndex].spawnPointIndex;
	if (spawnPointIndex < 0 || spawnPointIndex >= SpawnPoints.Num()) return nullptr;

	return SpawnPoints[spawnPointIndex];
}

int AEnemyRoomManager::GetEnemyTypeIndex(int waveIndex, int enemyIndex)
{
	if (waveIndex < 0 || waveIndex >= GetWaveCount()) return 0;
	if (enemyIndex < 0 || enemyIndex >= GetEnemySpawnCountInWave(waveIndex)) return 0;

	return WaveDataArray[waveIndex].EnemySpawnDataArray[enemyIndex].enemyTypeIndex;
}
