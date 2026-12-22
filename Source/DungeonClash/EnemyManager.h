#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyManager.generated.h"

class AEnemyCharacter;

UCLASS()
class DUNGEONCLASH_API AEnemyManager : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemyManager();

	UPROPERTY(EditAnywhere, Category = "Management")
	float waveIntervalDuration = 1.f;

	UPROPERTY(EditAnywhere, Category = "Management")
	float firstWaveStartTime = 1.f;
	
	UPROPERTY(EditAnywhere, Category = "Management")
	float allWavesFinishedTime = 1.f;

	UPROPERTY(EditAnywhere, Category = "Management")
	TArray<TSubclassOf<AEnemyCharacter>> EnemyBlueprints;

	// A container that stores containers that store already spawned enemy actors
	TArray<TArray<AEnemyCharacter*>> EnemyPools;
	
	// Enemy spawn sound
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_EnemySpawn;
	
	// Barrier sounds
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_BarrierOpen;
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_BarrierClose;

	// Enemy spawn particles
	UPROPERTY(EditAnywhere, Category = "VFX")
	UParticleSystem* ps_EnemySpawn;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// The enemy room that the player is currently in
	UPROPERTY()
	class AEnemyRoomManager* CurrentEnemyRoom;

	// The total number of all waves in the current enemy room
	int waveCount = 1;

	// The number of waves remaining in the current enemy room
	int wavesLeft = 1;

	// The index of the currently active wave
	int currentWaveIndex = 0;

	// The index of the enemy that's being spawned in the current wave
	int currentEnemyIndex = 0;

	// The number of enemies remaining in the current wave
	int enemiesLeftInWave = 0;

	// The handle for wave timers
	FTimerHandle WaveTimerHandle;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// A method to spawn a new enemy actor or get one from the enemy pool
	void SpawnEnemy();

	// Methods for managing enemy waves
	void StartWave(int waveIndex);
	void StartFirstWave();
	void StartNextWave();
	void FinishWave();
	void AllWavesFinished();

	// A method to play the barrier open/close sounds
	void PlayBarrierSound(AActor* Barrier, bool barrierActive);

	// A method to set the room that the player is in
	void SetCurrentEnemyRoom(AEnemyRoomManager* Room);

	// A method to react to an enemy's death
	void OnEnemyDied(AEnemyCharacter* DeadEnemy);
};
