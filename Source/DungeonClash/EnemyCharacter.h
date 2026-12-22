#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class DUNGEONCLASH_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Health component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UHealthComponent* HealthComp;

	// Health bar widget component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class UWidgetComponent* HealthBarWidgetComp;
	
	UPROPERTY()
	class UHealthBar* HealthBar;

	// Weapon mesh
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* WeaponMesh;

	// Attack collision component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class USphereComponent* AttackCol;

	// Attack animation montage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimMontage* am_Attack;

	// Death animation montages
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	TArray<UAnimMontage*> am_Death;

	// The death animation durations
	UPROPERTY(EditAnywhere, Category = "Animation")
	TArray<float> deathAnimDurations;

	// Enemy attack damage value
	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackDamage = 1.f;

	// Attack sound
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_Attack;

	// Death particles
	UPROPERTY(EditAnywhere, Category = "VFX")
	UParticleSystem* ps_Death;

	UPROPERTY(EditAnywhere, Category = "Skeleton")
	FName centerBoneName;

	void Attack();

	void OnSlashBegin(); // Anim Notify State Start
	void OnSlashEnd();  // Anim Notify State End

	void Hit(UHealthComponent* HitActor);

	// Attack collision overlap method
	UFUNCTION()
	void OnAttackOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	bool IsDead();

	// Methods to set if the enemy should be visible and interacting with the world
	void ActivateEnemy();
	void DeactivateEnemy();

	int GetEnemyTypeIndex();

	void PlaySound(USoundBase* SB, float volumeMultiplier = 1.f, float pitchRandomizeRange = .0f);

protected:

	UFUNCTION()
	void OnHealthUpdate(float newHealth, float previousHealth, float maxHealth);
	
	UFUNCTION()
	void OnDeath();
	void DeathFinished();

	FTimerHandle DeathTimerHandle;

	bool bShouldDealDamage;

	UPROPERTY(EditAnywhere, Category = "Enemy")
	int enemyTypeIndex;

private:
	// A container that stores actors that were hit during the current attack
	TArray<UHealthComponent*> HitActors;
};
