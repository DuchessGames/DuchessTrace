#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "Components/ArrowComponent.h"
#include "DSTraceScannerComponent.generated.h"

class UDSTracer;
class UDSTraceTargetComponent;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSightTargetChangedDelegate, UDSTraceTargetComponent*, SightTarget);

UCLASS(ClassGroup=(Tracer), meta=(BlueprintSpawnableComponent))
class DUCHESSTRACE_API UDSTraceScannerComponent : public UArrowComponent
{
	GENERATED_BODY()

public:
	UDSTraceScannerComponent();

	// Scan
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void Scan();
	
	// StartScan
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void StartScanLoop();

	// StopScan
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void StopScanLoop();

	// GetScannedActors
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] TArray<AActor*> GetScannedActors() const;

	// GetScannedTraceTargets
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] TArray<UDSTraceTargetComponent*> GetScannedTraceTargets() const;

	// GetSightTargets
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] TArray<FHitResult> GetHitResults() const { return HitResults; }
	
	// OnSightTargetAdded
	UPROPERTY(BlueprintAssignable, Category = "DuchessTrace|TraceScanner")
	FOnSightTargetChangedDelegate OnTraceTargetAdded;

	// OnSightTargetRemoved
	UPROPERTY(BlueprintAssignable, Category = "DuchessTrace|TraceScanner")
	FOnSightTargetChangedDelegate OnTraceTargetRemoved;


	// ScanDistance
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] float GetScanDistance() const { return ScanDistance; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void SetScanDistance(float InScanDistance) { ScanDistance = InScanDistance; }

	// ScanFrequency
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] float GetScanFrequency() const { return ScanFrequency; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void SetScanFrequency(float InScanFrequency) { ScanFrequency = InScanFrequency; }

	// ScanFrequency
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] bool IsAutoStartScan() const { return bAutoStartScan; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void SetAutoScan(bool IsAutoScan);

	// ScanFrequency
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	[[nodiscard]] bool IsEnableScanTraceTargets() const { return bEnableScanTraceTargets; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void SetEnableScanTraceTargets(bool NewEnableScanTraceTargets) { bEnableScanTraceTargets = NewEnableScanTraceTargets; }

	// TraceScannerType
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	FGameplayTag GetTraceScannerType() const { return TraceScannerType; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void SetTraceScannerType(const FGameplayTag& NewTraceScannerType) { TraceScannerType = NewTraceScannerType; }

	// TraceTargetTypesFilter
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	FGameplayTagContainer GetTraceTargetTypesFilter() const { return TraceTargetTypesFilter; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceScanner")
	void SetTraceTargetTypesFilter(const FGameplayTagContainer& NewTraceTargetTypesFilter) { TraceTargetTypesFilter = NewTraceTargetTypesFilter; }


	//~ UActorComponent interface
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End of UActorComponent interface

protected:
	UPROPERTY(EditAnywhere, Category = "TraceScanner")
	float ScanDistance = 500.f;

	UPROPERTY(EditAnywhere, Category = "TraceScanner")
	float ScanFrequency = 10.f;

	UPROPERTY(EditAnywhere, Category = "TraceScanner")
	bool bAutoStartScan = true;

	UPROPERTY(EditAnywhere, Category = "TraceScanner")
	bool bEnableScanTraceTargets = true;

	UPROPERTY(EditAnywhere, Category = "TraceScanner")
	FGameplayTag TraceScannerType;

	UPROPERTY(EditAnywhere, Category = "TraceScanner")
	FGameplayTagContainer TraceTargetTypesFilter;

	UPROPERTY(EditAnywhere, Instanced, Category = "TraceScanner")
	TObjectPtr<UDSTracer> Tracer;

private:
	UPROPERTY(Transient)
	FTimerHandle TraceTimerHandle;

	UPROPERTY(Transient)
	TArray<FHitResult> HitResults;
	
	UPROPERTY(Transient)
	TArray<TWeakObjectPtr<UDSTraceTargetComponent>> TraceTargets;
};
