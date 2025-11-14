#include "DSTraceScannerComponent.h"

#include "DSTraceTargetComponent.h"
#include "DSTracer.h"

UDSTraceScannerComponent::UDSTraceScannerComponent()
{
	
}

void UDSTraceScannerComponent::Scan()
{
	if (!IsValid(Tracer))
	{
		return;
	}

	const FTransform ViewTransform = GetComponentTransform();
	const FVector Start = ViewTransform.GetLocation();
	const FVector End = Start + ViewTransform.GetRotation().Vector() * ScanDistance;

	HitResults = Tracer->Trace(Start, End);

	if (bEnableScanTraceTargets)
	{
		TArray<TWeakObjectPtr<UDSTraceTargetComponent>> NewTraceTargets;

		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (!IsValid(HitActor))
			{
				continue;
			}

			TInlineComponentArray<UDSTraceTargetComponent*> Components;
			HitActor->GetComponents(Components);
			for (UDSTraceTargetComponent* TraceTarget : Components)
			{
				if (!IsValid(TraceTarget))
				{
					continue;
				}
				
				if (TraceTargetTypesFilter.Num() > 0)
				{
					if (!TraceTarget->GetTraceTargetType().MatchesAny(TraceTargetTypesFilter))
					{
						continue;
					}
				}
				
				if (TraceTarget->GetTraceScannerTypesFilter().Num() > 0)
				{
					if (!TraceScannerType.MatchesAny(TraceTarget->GetTraceScannerTypesFilter()))
					{
						continue;
					}
				}
				
				NewTraceTargets.AddUnique(TraceTarget);
			}
		}

		for (TWeakObjectPtr<UDSTraceTargetComponent> OldTarget : TraceTargets)
		{
			if (OldTarget.IsValid())
			{
				continue;
			}

			if (!NewTraceTargets.Contains(OldTarget))
			{
				OldTarget->RemoveTraceScanner(this);
				OnTraceTargetRemoved.Broadcast(OldTarget.Get());
			}
		}

		for (TWeakObjectPtr<UDSTraceTargetComponent> NewTarget : NewTraceTargets)
		{
			if (NewTarget.IsValid())
			{
				continue;
			}

			if (!TraceTargets.Contains(NewTarget))
			{
				NewTarget->AddTraceScanner(this);
				OnTraceTargetAdded.Broadcast(NewTarget.Get());
			}
		}

		TraceTargets = MoveTemp(NewTraceTargets);
	}
}

void UDSTraceScannerComponent::StartScanLoop()
{
	const float Interval = 1.0f / FMath::Max(0.01f, ScanFrequency);
	GetWorld()->GetTimerManager().SetTimer(TraceTimerHandle, this, &ThisClass::Scan, Interval, true);
}

void UDSTraceScannerComponent::StopScanLoop()
{
	GetWorld()->GetTimerManager().ClearTimer(TraceTimerHandle);
}

TArray<AActor*> UDSTraceScannerComponent::GetScannedActors() const
{
	TArray<AActor*> Result;
	Result.Reserve(HitResults.Num());
	for (const FHitResult& HitResult : HitResults)
	{
		if (AActor* Actor = HitResult.GetActor(); IsValid(Actor))
		{
			Result.AddUnique(Actor);
		}
	}
	return Result;
}

TArray<UDSTraceTargetComponent*> UDSTraceScannerComponent::GetScannedTraceTargets() const
{
	TArray<UDSTraceTargetComponent*> Result;
	Result.Reserve(TraceTargets.Num());

	for (const TWeakObjectPtr<UDSTraceTargetComponent>& TargetPtr : TraceTargets)
	{
		if (UDSTraceTargetComponent* Target = TargetPtr.Get())
		{
			Result.Add(Target);
		}
	}

	return Result;
}

void UDSTraceScannerComponent::SetAutoScan(bool IsAutoScan)
{
	bAutoStartScan = IsAutoScan;
	if (bAutoStartScan && !TraceTimerHandle.IsValid())
	{
		if (GetWorld() && GetWorld()->IsGameWorld())
		{
			StartScanLoop();
		}
	}
}

void UDSTraceScannerComponent::BeginPlay()
{
	Super::BeginPlay();
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor)
	{
		return;
	}

	if (bAutoStartScan)
	{
		StartScanLoop();
	}
}

void UDSTraceScannerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	StopScanLoop();
	Super::EndPlay(EndPlayReason);
}
//
//
// FTransform UDSTraceScannerComponent::GetScanViewPointTransform() const
// {
// 	if (SightOriginComponent.IsValid())
// 	{
// 		return SightOriginComponent->GetSocketTransform(SightOriginSocketName);
// 	}
//
// 	if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
// 	{
// 		FVector CamLoc;
// 		FRotator CamRot;
// 		PC->GetPlayerViewPoint(CamLoc, CamRot);
// 		return FTransform(CamRot, CamLoc);
// 	}
//
// 	if (const APawn* Pawn = Cast<APawn>(GetOwner()))
// 	{
// 		FVector CamLoc;
// 		FRotator CamRot;
// 		Pawn->GetActorEyesViewPoint(CamLoc, CamRot);
// 		return FTransform(CamRot, CamLoc);
// 	}
//
// 	if (AActor* Owner = GetOwner())
// 	{
// 		return Owner->GetActorTransform();
// 	}
//
// 	return FTransform::Identity;
// }
