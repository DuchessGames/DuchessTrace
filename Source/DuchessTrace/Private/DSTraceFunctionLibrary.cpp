#include "DSTraceFunctionLibrary.h"
#include "KismetTraceUtils.h"

// bool UDSTraceFunctionLibrary::LineTraceSingle(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, FHitResult& OutHit)
// {
// 	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
// 	if (!World)
// 	{
// 		return false;
// 	}
//
// 	ECollisionChannel CollisionChannel = UEngineTypes::ConvertToCollisionChannel(TraceParams.TraceChannel);
// 	FCollisionQueryParams Params(SCENE_QUERY_STAT(TraceLine), TraceParams.bTraceComplex);
// 	Params.bReturnPhysicalMaterial = true;
// 	Params.AddIgnoredActors(TraceParams.ActorsToIgnore);
// 	
// 	const FVector End = TraceParams.StartLocation + (TraceParams.Direction.Vector() * TraceParams.ScanDistance);
//
// 	bool Result = GetWorld()->LineTraceSingleByChannel(OutHit, TraceParams.StartLocation, End, CollisionChannel, Params);
//
// #if ENABLE_DRAW_DEBUG
// 	if (TraceParams.DrawDebugType != EDrawDebugTrace::None)
// 	{
// 		DrawDebugLineTraceSingle(World, OutHit.TraceStart, OutHit.ImpactPoint, TraceParams.DrawDebugType, true, OutHit, TraceParams.TraceHitColor, TraceParams.TraceHitColor, TraceParams.DebugDrawTime);
// 	}
// #endif // ENABLE_DRAW_DEBUG
//
// 	return Result;
// }
//
// bool UDSTraceFunctionLibrary::LineTraceMulti(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, TArray<FHitResult>& OutHits)
// {
// 	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
// 	if (!World)
// 	{
// 		return false;
// 	}
// 	
// 	OutHits.Reset();
//
// 	ECollisionChannel CollisionChannel = UEngineTypes::ConvertToCollisionChannel(TraceParams.TraceChannel);
// 	FCollisionQueryParams Params(SCENE_QUERY_STAT(TraceLine), TraceParams.bTraceComplex);
// 	Params.bReturnPhysicalMaterial = true;
// 	Params.AddIgnoredActors(TraceParams.ActorsToIgnore);
// 	
// 	const FVector End = TraceParams.StartLocation + (TraceParams.Direction.Vector() * TraceParams.ScanDistance);
//
// 	GetWorld()->LineTraceMultiByChannel(OutHits, TraceParams.StartLocation, End, CollisionChannel, Params);
//
// #if ENABLE_DRAW_DEBUG
// 	if (TraceParams.DrawDebugType != EDrawDebugTrace::None)
// 	{
// 		for (const FHitResult& Hit : OutHits)
// 		{
// 			DrawDebugLineTraceSingle(World, Hit.TraceStart, Hit.ImpactPoint, TraceParams.DrawDebugType, true, Hit, TraceParams.TraceHitColor, TraceParams.TraceHitColor, TraceParams.DebugDrawTime);
// 		}
// 	}
// #endif // ENABLE_DRAW_DEBUG
//
// 	return OutHits.Num() > 0;
// }
//
// bool UDSTraceFunctionLibrary::SphereTraceSingle(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, float Radius, FHitResult& OutHit)
// {
// }
//
// bool UDSTraceFunctionLibrary::SphereTraceMulti(const UObject* WorldContextObject, const FDSTraceParams& TraceParams, float Radius, TArray<FHitResult>& OutHits)
// {
// 	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull);
// 	if (!World)
// 	{
// 		return false;
// 	}
// 	
// 		OutHits.Reset();
//
// 	ECollisionChannel CollisionChannel = UEngineTypes::ConvertToCollisionChannel(TraceParams.TraceChannel);
// 	FCollisionQueryParams Params(SCENE_QUERY_STAT(TraceLine), TraceParams.bTraceComplex);
// 	Params.bReturnPhysicalMaterial = true;
// 	Params.AddIgnoredActors(TraceParams.ActorsToIgnore);
// 	
// 	const FVector End = TraceParams.StartLocation + (TraceParams.Direction.Vector() * TraceParams.ScanDistance);
//
// 	GetWorld()->LineTraceMultiByChannel(OutHits, TraceParams.StartLocation, End, CollisionChannel, Params);
// 	World->SweepMultiByChannel(OutHits, TraceParams.StartLocation, End, TraceParams.Direction.Quaternion(), CollisionChannel, FCollisionShape::MakeSphere(Radius), Params);
//
// #if ENABLE_DRAW_DEBUG
// 	if (TraceParams.DrawDebugType != EDrawDebugTrace::None)
// 	{
// 		for (const FHitResult& Hit : OutHits)
// 		{
// 			DrawDebugLineTraceSingle(World, Hit.TraceStart, Hit.ImpactPoint, TraceParams.DrawDebugType, true, Hit, TraceParams.TraceHitColor, TraceParams.TraceHitColor, TraceParams.DebugDrawTime);
// 		}
// 	}
// #endif // ENABLE_DRAW_DEBUG
//
// 	return OutHits.Num() > 0;
// }
