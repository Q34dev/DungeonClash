#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthUpdate, float, newHealth, float, previousHealth, float, maxHealth);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FOnHealthChanged, float /* newHealth */, float /* previousHealth */, float /* maxHealth */);

class USoundBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONCLASH_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:

	UPROPERTY()
	UPrimitiveComponent* Hitbox;

	UFUNCTION(BlueprintCallable)
	virtual void SetHealth(float health);

	UFUNCTION(BlueprintCallable)
	virtual void TakeDamage(float damage);

	UFUNCTION(BlueprintCallable)
	virtual void AddHealth(float health);

	UFUNCTION(BlueprintCallable)
	virtual void ResetHealth();

	UFUNCTION(BlueprintCallable)
	virtual void RefillHealthToMax();

	UFUNCTION(BlueprintCallable)
	virtual float GetHealth();

	UFUNCTION(BlueprintCallable)
	bool HasFullHealth();

	UFUNCTION()
	void SetIfInvincible(bool bSetInvincible);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float maxHealth;

	UPROPERTY(BlueprintReadOnly)
	float currentHealth;

	UPROPERTY(BlueprintReadOnly)
	bool bIsDead;

	UPROPERTY(BlueprintReadOnly)
	bool bIsInvincible = false;

	UPROPERTY(BlueprintAssignable)
	FOnDeath OnDeath;

	UPROPERTY(BlueprintAssignable)
	FOnHealthUpdate OnHealthUpdate;

	FOnHealthChanged OnHealthChanged;

	// Damage taken sound
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_DamageTaken;

	// Death sound
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* sb_Death;

	// Damage taken particles
	UPROPERTY(EditAnywhere, Category = "VFX")
	UParticleSystem* ps_DamageTaken;

	UFUNCTION()
	FVector GetKnockbackMultiplier();

private:

	UPROPERTY(EditAnywhere)
	FVector KnockbackMultiplier;

	void PlaySound(USoundBase* SB, float volumeMultiplier = 1.f, float pitchRandomizeRange = .0f);
};
