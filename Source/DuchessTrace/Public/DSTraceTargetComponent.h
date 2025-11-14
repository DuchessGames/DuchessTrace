#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "DSTraceTargetComponent.generated.h"

class UDSTraceScannerComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTraceScannerChangedDelegate, UDSTraceScannerComponent*, TraceScanner);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DUCHESSTRACE_API UDSTraceTargetComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceTarget")
	TArray<UDSTraceScannerComponent*> GetTraceScanners() const;

	UPROPERTY(BlueprintAssignable, Category = "DuchessTrace|TraceTarget")
	FOnTraceScannerChangedDelegate OnTraceScannerAdded;

	UPROPERTY(BlueprintAssignable, Category = "DuchessTrace|TraceTarget")
	FOnTraceScannerChangedDelegate OnTraceScannerRemoved;

	// TraceTargetType
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceTarget")
	FGameplayTag GetTraceTargetType() const { return TraceTargetType; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceTarget")
	void SetTraceTargetType(const FGameplayTag& NewTraceTargetType) { TraceTargetType = NewTraceTargetType; }

	// TraceScannerTypesFilter
	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceTarget")
	FGameplayTagContainer GetTraceScannerTypesFilter() const { return TraceScannerTypesFilter; }

	UFUNCTION(BlueprintCallable, Category = "DuchessTrace|TraceTarget")
	void SetTraceScannerTypesFilter(const FGameplayTagContainer& NewTraceScannerTypesFilter) { TraceScannerTypesFilter = NewTraceScannerTypesFilter; }

protected:
	friend class UDSTraceScannerComponent;

	UPROPERTY(EditAnywhere, Category = "TraceTarget")
	FGameplayTag TraceTargetType;

	UPROPERTY(EditAnywhere, Category = "TraceTarget")
	FGameplayTagContainer TraceScannerTypesFilter;

protected:
	void AddTraceScanner(UDSTraceScannerComponent* ScannerComponent);

	void RemoveTraceScanner(UDSTraceScannerComponent* ScannerComponent);

private:
	TArray<TWeakObjectPtr<UDSTraceScannerComponent>> TraceScanners;
};
