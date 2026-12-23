#include "PlayerMeleeCombatComponent.h"
#include "DungeonClashCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HealthComponent.h"
#include "HitCamShake.h"
#include "Engine/StaticMeshActor.h"

// Sets default values for this component's properties
UPlayerMeleeCombatComponent::UPlayerMeleeCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts
void UPlayerMeleeCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner())
	{
		// assign the parent character
		ParentCharacter = Cast<ADungeonClashCharacter>(GetOwner());
	}

	if (ParentCharacter)
	{
		ParentCharacter->SwordCol->OnComponentBeginOverlap.AddDynamic(this, &UPlayerMeleeCombatComponent::OnSwordOverlapBegin);
	}
}

// Called every frame
void UPlayerMeleeCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UPlayerMeleeCombatComponent::Attack()
{
	// can only attack if not on cooldown
	if (bIsAttackOnCooldown) return;

	// can only attack if is on the ground
	if (ParentCharacter && !ParentCharacter->GetCharacterMovement()->IsMovingOnGround()) return;

	if (!bIsAttacking)
	{ // if is not attacking

		StartAttack();
	}
	else if (!bIsBufferingAttack)
	{ // if is attacking (but not buffered yet)

		// set to buffer the attack to continue it after the slash ends
		bIsBufferingAttack = true;
	}
}

void UPlayerMeleeCombatComponent::StartAttack()
{
	bIsAttacking = true;
	bShouldDealDamage = false;
	attackComboIndex = 0;

	if (ParentCharacter)
	{
		// disable sword collision
		ParentCharacter->SwordCol->SetGenerateOverlapEvents(bShouldDealDamage);

		// play the attack animation
		ParentCharacter->GetMesh()->GetAnimInstance()->Montage_Play(am_AttackCombo, 1.f, EMontagePlayReturnType::MontageLength, attackComboMontageStartTime);

		// disable jumping during the attack
		ParentCharacter->SetIfCanMove(true, false, true);
		
		// change max walk speed
		ParentCharacter->SetMaxWalkSpeed(attackMaxWalkSpeed);

		// stop moving
		if (IsValid(ParentCharacter->GetCharacterMovement()))
			ParentCharacter->GetCharacterMovement()->StopMovementImmediately();
	}
}

void UPlayerMeleeCombatComponent::EndAttack()
{
	bIsAttacking = false;
	bIsBufferingAttack = false;
	bShouldDealDamage = false;
	attackComboIndex = -1;

	if (ParentCharacter)
	{
		// reenable walking and jumping
		ParentCharacter->SetIfCanMove(true, true, true);

		// reset max walk speed
		ParentCharacter->ResetMaxWalkSpeed();

		// disable sword collision
		ParentCharacter->SwordCol->SetGenerateOverlapEvents(bShouldDealDamage);

		// stop the attack animation
		ParentCharacter->GetMesh()->GetAnimInstance()->Montage_Stop(attackMontageBlendOutTime);
	}

	// start the attack cooldown timer
	bIsAttackOnCooldown = true;
	GetWorld()->GetTimerManager().SetTimer
	(
		AttackCooldownTimerHandle,
		this,
		&UPlayerMeleeCombatComponent::AttackCooldownFinished,
		attackCooldownDuration,
		false
	);
}

void UPlayerMeleeCombatComponent::OnSlashBegin()
{
	bShouldDealDamage = true;

	// clear the hit actors array
	HitActors.Empty();

	if (ParentCharacter)
	{
		// enable sword collision
		ParentCharacter->SwordCol->SetGenerateOverlapEvents(bShouldDealDamage);

		// disable walking
		ParentCharacter->SetIfCanMove(false, false, true);
	}

	if (attackComboIndex == 2)
		PlaySound(sb_AttackFinish);
	else
		PlaySound(sb_AttackCombo);
}

void UPlayerMeleeCombatComponent::OnSlashEnd()
{
	bShouldDealDamage = false;

	if (!bIsBufferingAttack)
	{ // if attack not buffered

		if (attackComboIndex == 0)
		{ // after the first slash (in the middle of the combo animation)

			// stop the attack
			EndAttack();

			if (ParentCharacter)
			{
				// stop the attack animation
				ParentCharacter->GetMesh()->GetAnimInstance()->Montage_Stop(attackMontageBlendOutTime);
			}
		}
	}
	else
	{ // if attack buffered (player wants to continue the attack combo)

		// next combo index
		attackComboIndex++;

		// reenable walking
		if (ParentCharacter) ParentCharacter->SetIfCanMove(true, false, true);

		if (attackComboIndex == 2)
		{ // if combo finishing slash

			if (ParentCharacter)
			{
				// stop the attack animation
				ParentCharacter->GetMesh()->GetAnimInstance()->Montage_Stop(attackMontageBlendOutTime);

				// play the combo finish animation
				ParentCharacter->GetMesh()->GetAnimInstance()->Montage_Play(am_AttackFinish, 1.f, EMontagePlayReturnType::MontageLength, attackFinishMontageStartTime);
			}
		}
	}

	if (ParentCharacter)
	{
		// disable sword collision
		ParentCharacter->SwordCol->SetGenerateOverlapEvents(bShouldDealDamage);
	}

	// clear the hit actors array
	HitActors.Empty();

	// stop buffering the attack
	bIsBufferingAttack = false;
}

void UPlayerMeleeCombatComponent::OnAttackEnd()
{
	EndAttack();
}

void UPlayerMeleeCombatComponent::AttackCooldownFinished()
{
	bIsAttackOnCooldown = false;
}

void UPlayerMeleeCombatComponent::Hit(UHealthComponent* HitActor, FVector hitPoint)
{
	// check if is the finishing hit
	bool finishingHit = attackComboIndex == 2;

	float dealtDamage = finishingHit ? attackFinishDamage : attackComboDamage;

	// deal damage to the hit actor
	HitActor->TakeDamage(dealtDamage);

	ACharacter* HitCharacter = Cast<ACharacter>(HitActor->GetOwner());
	if (IsValid(HitCharacter))
	{
		UCharacterMovementComponent* MovComp = HitCharacter->GetCharacterMovement();
		if (IsValid(MovComp))
		{
			// knock the hit actor back:

			FVector PlayerLocation = GetOwner()->GetActorLocation();
			FVector HitActorLocation = HitCharacter->GetActorLocation();

			FVector KnockbackDir = HitActorLocation - PlayerLocation;
			KnockbackDir.Normalize();
			KnockbackDir.Z = attackKnockbackDirZ;

			float knockbackForce = finishingHit ? attackFinishKnockbackForce : attackComboKnockbackForce;

			FVector KnockbackMultiplier = HitActor->GetKnockbackMultiplier();

			HitCharacter->LaunchCharacter(KnockbackDir * KnockbackMultiplier * knockbackForce, true, true);
		}
	}

	// play the hit sounds
	PlaySound(sb_HitCombo);
	if (finishingHit) PlaySound(sb_HitFinish);

	// shake the camera
	UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->StartCameraShake(UHitCamShake::StaticClass());
	
	// spawn the sword hit particles
	if (ps_SwordHit != NULL)
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ps_SwordHit, hitPoint);

	if (finishingHit)
	{
		// spawn the sword hit finish particles
		if (ps_SwordHitFinish != NULL)
			UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ps_SwordHitFinish, hitPoint);
	}
}

void UPlayerMeleeCombatComponent::OnSwordOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bShouldDealDamage) return;
	if (!IsValid(OtherActor)) return;
	if (OtherActor == GetOwner()) return;
	
	// check if the hit actor can be damaged (and the hit collision component is the hitbox)
	UHealthComponent* HitActorHealthComp = OtherActor->GetComponentByClass<UHealthComponent>();
	if (!IsValid(HitActorHealthComp) ||
		HitActorHealthComp->Hitbox != OtherComp ||
		HitActorHealthComp->bIsDead)
		return;

	// check if the hit actor was not hit yet during the current attack
	if (HitActors.Contains(HitActorHealthComp)) return;

	// add the hit actor to the array
	HitActors.Add(HitActorHealthComp);

	FVector hitPoint = OtherActor->GetActorLocation();

	FHitResult HitRes;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OtherActor);

	bool lineTraceHit = GetWorld()->LineTraceSingleByChannel(HitRes,
		OtherActor->GetActorLocation(),
		OverlappedComp->GetComponentLocation(),
		ECC_Visibility, QueryParams);

	if (lineTraceHit && HitRes.GetComponent() == OverlappedComp)
		hitPoint = HitRes.ImpactPoint;

	Hit(HitActorHealthComp, hitPoint);
}

void UPlayerMeleeCombatComponent::PlaySound(USoundBase* SB)
{
	if (!IsValid(SB)) return;
	if (!IsValid(GetWorld())) return;
	if (!IsValid(ParentCharacter)) return;

	UGameplayStatics::PlaySoundAtLocation(GetWorld(), SB, ParentCharacter->GetActorLocation());
}
