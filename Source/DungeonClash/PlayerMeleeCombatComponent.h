#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerMeleeCombatComponent.generated.h"

class ADungeonClashCharacter;
class UHealthComponent;
class USoundBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONCLASH_API UPlayerMeleeCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPlayerMeleeCombatComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY()
	ADungeonClashCharacter* ParentCharacter;

	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* am_AttackCombo;
	UPROPERTY(EditAnywhere, Category = "Animation")
	UAnimMontage* am_AttackFinish;

	UPROPERTY(EditAnywhere, Category = "Animation")
	float attackMontageBlendOutTime = .2f;
	
	UPROPERTY(EditAnywhere, Category = "Animation")
	float attackComboMontageStartTime = 0.f;
	UPROPERTY(EditAnywhere, Category = "Animation")
	float attackFinishMontageStartTime = 0.f;

	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackComboDamage = 1.f;
	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackFinishDamage = 1.f;
	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackMaxWalkSpeed = 1.f;

	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackCooldownDuration = 1.f;

	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackComboKnockbackForce = 1.f;
	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackFinishKnockbackForce = 1.f;
	UPROPERTY(EditAnywhere, Category = "Attack")
	float attackKnockbackDirZ = 1.f;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_AttackCombo;
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_AttackFinish;
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_HitCombo;
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_HitFinish;

	UPROPERTY(EditAnywhere, Category = "VFX")
	UParticleSystem* ps_SwordHit;
	UPROPERTY(EditAnywhere, Category = "VFX")
	UParticleSystem* ps_SwordHitFinish;

	UPROPERTY(BlueprintReadWrite)
	bool bIsAttacking;
	UPROPERTY(BlueprintReadWrite)
	bool bIsBufferingAttack;
	UPROPERTY(BlueprintReadWrite)
	bool bShouldDealDamage;

	UPROPERTY(BlueprintReadWrite)
	int attackComboIndex;

	void Attack();

	void StartAttack();
	void EndAttack();
	
	void OnSlashBegin(); // Anim Notify State Start
	void OnSlashEnd();  // Anim Notify State End
	void OnAttackEnd(); // Anim Notify

	// Handling the attack cooldown
	FTimerHandle AttackCooldownTimerHandle;
	void AttackCooldownFinished();
	bool bIsAttackOnCooldown = false;

	void Hit(UHealthComponent* HitActor, FVector hitPoint);

	// Sword collision
	UFUNCTION()
	void OnSwordOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	void PlaySound(USoundBase* SB);

private:
	// A container that stores actors that were hit during the current attack
	TArray<UHealthComponent*> HitActors;
};
