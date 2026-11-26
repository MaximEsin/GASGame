// Aragain


#include "Utils/GAS_BlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Characters/GAS_BaseCharacter.h"

EHitDirection UGAS_BlueprintLibrary::GetHitDirection(const FVector& TargetForward, const FVector& ActorInstigator)
{
	const float Dot = FVector::DotProduct(TargetForward, ActorInstigator);

	if (Dot < -0.5f)
	{
		return EHitDirection::Back;
	}
	else if (Dot > 0.5f)
	{
		return EHitDirection::Forward;
	}
	else
	{
		const FVector Cross = FVector::CrossProduct(TargetForward, ActorInstigator);
		if (Cross.Z > 0)
		{
			return EHitDirection::Right;
		}
		else
		{
			return EHitDirection::Left;
		}
	}
}

FName UGAS_BlueprintLibrary::GetHitDirectionName(const EHitDirection& HitDirection)
{
	switch (HitDirection)
	{
	case EHitDirection::Left:return FName("Left");
	case EHitDirection::Right:return FName("Right");
	case EHitDirection::Forward:return FName("Forward");
	case EHitDirection::Back:return FName("Back");
	default:return FName("Unknown");
	}
}

FClosestActorWithTagResult UGAS_BlueprintLibrary::FindClosestActorWithTag(const UObject* WorldContextObject, const FVector& Origin, const FName& Tag)
{
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, ActorsWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;

	for (AActor* Actor : ActorsWithTag)
	{
		if (!IsValid(Actor)) continue;
		AGAS_BaseCharacter* BaseCharacter = Cast<AGAS_BaseCharacter>(Actor);
		if (!IsValid(BaseCharacter) || !BaseCharacter->IsAlive()) continue;

		const float Distance = FVector::Dist(Origin, Actor->GetActorLocation());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestActor = Actor;
		}
	}

	FClosestActorWithTagResult Result;
	Result.Actor = ClosestActor;
	Result.Distance = ClosestDistance;

	return Result;
}
