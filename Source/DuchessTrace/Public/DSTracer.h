#pragma once

#include "CoreMinimal.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UObject/Object.h"
#include "DSTracer.generated.h"

UENUM(BlueprintType)
enum class EDSTraceType : uint8
{
	Channel,
	Objects,
	Profile,
};

UCLASS(Abstract, DefaultToInstanced, EditInlineNew, CollapseCategories)
class DUCHESSTRACE_API UDSTracer : public UObject
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] TArray<FHitResult> TraceToDirection(const FVector& Start, const FRotator& Direction, float Distance) const;

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] TArray<FHitResult> Trace(const FVector& Start, const FVector& End) const;

	// TraceTag
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] FName GetTraceTag() const { return TraceTag; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetTraceTag(const FName& NewTraceTag) { TraceTag = NewTraceTag; }

	// TraceType
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] EDSTraceType GetTraceType() const { return TraceType; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetTraceType(EDSTraceType NewTraceType) { TraceType = NewTraceType; }

	// TraceChannel
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] TEnumAsByte<ETraceTypeQuery> GetTraceChannel() const { return TraceChannel; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetTraceChannel(const TEnumAsByte<ETraceTypeQuery>& NewTraceChannel) { TraceChannel = NewTraceChannel; }

	// ObjectTypes
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] TArray<TEnumAsByte<EObjectTypeQuery>> GetObjectTypes() const { return ObjectTypes; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetObjectTypes(const TArray<TEnumAsByte<EObjectTypeQuery>>& NewObjectTypes) { ObjectTypes = NewObjectTypes; }

	// ProfileName
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] FName GetProfileName() const { return ProfileName; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetProfileName(const FName& NewProfileName) { ProfileName = NewProfileName; }

	// ActorsToIgnore
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] TArray<AActor*> GetActorsToIgnore() const { return ActorsToIgnore; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetActorsToIgnore(const TArray<AActor*>& NewActorsToIgnore) { ActorsToIgnore = NewActorsToIgnore; }

	// MultiTrace
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] bool GetMultiTrace() const { return bMultiTrace; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetMultiTrace(bool bNewMultiTrace) { bMultiTrace = bNewMultiTrace; }

	// TraceComplex
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] bool GetTraceComplex() const { return bTraceComplex; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetTraceComplex(bool bNewTraceComplex) { bTraceComplex = bNewTraceComplex; }

	// CollisionResponse
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	[[nodiscard]] TEnumAsByte<ECollisionResponse> GetCollisionResponse() const { return CollisionResponse; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer")
	void SetCollisionResponse(const TEnumAsByte<ECollisionResponse>& NewCollisionResponse) { CollisionResponse = NewCollisionResponse; }

	// DrawDebug
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	[[nodiscard]] bool GetDrawDebug() const { return bDrawDebug; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	void SetDrawDebug(bool bNewDrawDebug) { bDrawDebug = bNewDrawDebug; }

	// DrawDebugType
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	[[nodiscard]] TEnumAsByte<EDrawDebugTrace::Type> GetDrawDebugType() const { return DrawDebugType; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	void SetDrawDebugType(const TEnumAsByte<EDrawDebugTrace::Type>& NewDrawDebugType) { DrawDebugType = NewDrawDebugType; }

	// DebugDrawTime
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	[[nodiscard]] float GetDebugDrawTime() const { return DebugDrawTime; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	void SetDebugDrawTime(float NewDebugDrawTime) { DebugDrawTime = NewDebugDrawTime; }

	// DebugTraceColor
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	[[nodiscard]] FLinearColor GetDebugTraceColor() const { return DebugTraceColor; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	void SetDebugTraceColor(const FLinearColor& NewDebugTraceColor) { DebugTraceColor = NewDebugTraceColor; }

	// DebugTraceHitColor
	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	[[nodiscard]] FLinearColor GetDebugTraceHitColor() const { return DebugTraceHitColor; }

	UFUNCTION(BlueprintCallable, Category="DuchessTrace|Tracer|Debug")
	void SetDebugTraceHitColor(const FLinearColor& NewDebugTraceHitColor) { DebugTraceHitColor = NewDebugTraceHitColor; }

protected:
	UPROPERTY(EditAnywhere, Category="Tracer")
	FName TraceTag = "Trace";

	UPROPERTY(EditAnywhere, Category="Tracer")
	EDSTraceType TraceType = EDSTraceType::Channel;

	UPROPERTY(EditAnywhere, Category="Tracer", meta=(EditCondition="TraceType == EDSTraceType::Channel", EditConditionHides))
	TEnumAsByte<ETraceTypeQuery> TraceChannel;
	
	UPROPERTY(EditAnywhere, Category="Tracer", meta=(EditCondition="TraceType == EDSTraceType::Objects", EditConditionHides))
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;

	UPROPERTY(EditAnywhere, Category="Tracer", meta=(EditCondition="TraceType == EDSTraceType::Profile", EditConditionHides, GetOptions="Engine.KismetSystemLibrary.GetCollisionProfileNames"))
	FName ProfileName;

	UPROPERTY(EditAnywhere, Category="Tracer")
	TArray<AActor*> ActorsToIgnore;

	UPROPERTY(EditAnywhere, Category="Tracer")
	bool bMultiTrace = false;

	UPROPERTY(EditAnywhere, Category="Tracer")
	bool bTraceComplex = false;

	UPROPERTY(EditAnywhere, Category="Tracer")
	TEnumAsByte<ECollisionResponse> CollisionResponse = ECR_Block;

	UPROPERTY(EditAnywhere, Category="Tracer|Debug")
	bool bDrawDebug = false;

	UPROPERTY(EditAnywhere, Category="Tracer|Debug")
	TEnumAsByte<EDrawDebugTrace::Type> DrawDebugType = EDrawDebugTrace::None;

	UPROPERTY(EditAnywhere, Category="Tracer|Debug")
	float DebugDrawTime = 1.0f;

	UPROPERTY(EditAnywhere, Category="Tracer|Debug")
	FLinearColor DebugTraceColor;

	UPROPERTY(EditAnywhere, Category="Tracer|Debug")
	FLinearColor DebugTraceHitColor;

protected:
	virtual TArray<FHitResult> SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const { return {}; }
	virtual TArray<FHitResult> SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const { return {}; }
	virtual TArray<FHitResult> SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const { return {}; }

	virtual TArray<FHitResult> MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const { return {}; }
	virtual TArray<FHitResult> MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const { return {}; }
	virtual TArray<FHitResult> MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const { return {}; }

	virtual void DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const;
};

UCLASS()
class DUCHESSTRACE_API UDSTracer_Line : public UDSTracer
{
	GENERATED_BODY()

protected:
	virtual TArray<FHitResult> SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual TArray<FHitResult> MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;
};


UCLASS(BlueprintType)
class DUCHESSTRACE_API UDSTracer_Sphere : public UDSTracer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Tracer")
	float Radius = 100.0f;

protected:
	virtual TArray<FHitResult> SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual TArray<FHitResult> MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual void DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const override;
};

UCLASS(BlueprintType)
class DUCHESSTRACE_API UDSTracer_Box : public UDSTracer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Tracer")
	FVector BoxHalfExtent = FVector(10.0f, 10.0f, 10.0f);

	UPROPERTY(EditAnywhere, Category="Tracer")
	FRotator Rotation = FRotator();

protected:
	virtual TArray<FHitResult> SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual TArray<FHitResult> MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual void DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const override;
};

UCLASS(BlueprintType)
class DUCHESSTRACE_API UDSTracer_Capsule : public UDSTracer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Tracer")
	float Radius = 30.0f;

	UPROPERTY(EditAnywhere, Category="Tracer")
	float HalfHeight = 100.0f;

	UPROPERTY(EditAnywhere, Category="Tracer")
	FRotator Rotation = FRotator();

protected:
	virtual TArray<FHitResult> SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual TArray<FHitResult> MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual void DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const override;
};

UCLASS(BlueprintType)
class DUCHESSTRACE_API UDSTracer_Cone : public UDSTracer
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Tracer")
	float ConeHalfAngle = 30.0f;

protected:
	virtual TArray<FHitResult> SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual TArray<FHitResult> MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const override;
	virtual TArray<FHitResult> MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const override;
	virtual TArray<FHitResult> MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const override;

	virtual void DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const override;

	float GetBaseRadius(const FVector& Start, const FVector& End) const;
	TArray<FHitResult> FilterHits(const FVector& Start, const FVector& End, const TArray<FHitResult>& InHits) const;
};
