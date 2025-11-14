
#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
//#include "DSTraceFunctionLibrary.generated.h"

// UENUM(BlueprintType)
// enum class EDSTraceShape : uint8
// {
// 	Line UMETA(DisplayName="Line Trace"),
// 	Sphere UMETA(DisplayName="Sphere Trace"),
// 	Box UMETA(DisplayName="Box Trace"),
// 	Capsule UMETA(DisplayName="Capsule Trace"),
// 	Cone UMETA(DisplayName="Capsule Trace")
// };
//
// USTRUCT(BlueprintType, Blueprintable)
// struct DUCHESSTRACE_API FDSTraceParams
// {
// 	GENERATED_BODY()
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Scan")
// 	const FVector StartLocation;
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Scan")
// 	const FRotator Direction;
// 	
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Scan")
// 	float ScanDistance = 1000.f;
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Scan")
// 	const TArray<AActor*>& ActorsToIgnore;
// 	
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Scan")
// 	ETraceTypeQuery TraceChannel = TraceTypeQuery1;
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Scan")
// 	bool bTraceComplex = false;
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Debug")
// 	EDrawDebugTrace::Type DrawDebugType = EDrawDebugTrace::None;
// 	
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Debug")
// 	float DebugDrawTime = 1.0f;
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Debug")
// 	FLinearColor TraceColor;
//
// 	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sight|Debug")
// 	FLinearColor TraceHitColor;
// };
//
// UCLASS()
// class DUCHESSTRACE_API UDSTraceFunctionLibrary : public UBlueprintFunctionLibrary
// {
// 	GENERATED_BODY()
//
// public:
// 	UFUNCTION(BlueprintCallable, Category = "Duchess|Utils|Trace")
// 	bool LineTraceSingle(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, FHitResult& OutHit);
//
// 	UFUNCTION(BlueprintCallable, Category = "Duchess|Utils|Trace")
// 	bool LineTraceMulti(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, TArray<FHitResult>& OutHits);
//
// 	UFUNCTION(BlueprintCallable, Category = "Duchess|Utils|Trace")
// 	bool SphereTraceSingle(const UObject* WorldContextObject, const FDSTraceParams& TraceParams,  float Radius, FHitResult& OutHit);
//
// 	UFUNCTION(BlueprintCallable, Category = "Duchess|Utils|Trace")
// 	bool SphereTraceMulti(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, float Radius, TArray<FHitResult>& OutHits);
// };
