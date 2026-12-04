// Aragain


#include "AbilitySystem/Abilities/Player/GAS_Primary.h"
#include "Engine/OverlapResult.h"
#include "DrawDebugHelpers.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTags/GASTags.h"

void UGAS_Primary::SendHitReactEventToActors(const TArray<AActor*>& ActorsHit)
{
	for (AActor* HitActor : ActorsHit)
	{
		FGameplayEventData Payload;
		Payload.Instigator = GetAvatarActorFromActorInfo();
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(HitActor, GASTags::Events::Enemy::HitReact, Payload);

	}
}
