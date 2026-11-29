// Aragain

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GAS_MeleeAttack.generated.h"


UCLASS()
class GASGAME_API UGAS_MeleeAttack : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;

private:

	UPROPERTY(EditAnywhere, Category = "GAS|Debugs")
	bool bDrawDebugs = true;

	UPROPERTY(EditAnywhere, Category = "GAS|Socket")
	FName SocketName{ "Muzzle_Front" };

	UPROPERTY(EditAnywhere, Category = "GAS|Socket")
	float SocketExtensionOffset{ 40.0f };

	UPROPERTY(EditAnywhere, Category = "GAS|Socket")
	float SphereTraceRadius{ 60.0f };

	TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent* MeshComp) const;
	void SendEventsToActors(USkeletalMeshComponent* MeshComp, const TArray<FHitResult>& Hits) const;

};
