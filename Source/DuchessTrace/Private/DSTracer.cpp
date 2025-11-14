#include "DSTracer.h"

#include "KismetTraceUtils.h"

TArray<FHitResult> UDSTracer::TraceToDirection(const FVector& Start, const FRotator& Direction, float Distance) const
{
	const FVector End = Start + (Direction.Vector() * Distance);
	return Trace(Start, End);
}

TArray<FHitResult> UDSTracer::Trace(const FVector& Start, const FVector& End) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return {};
	}

	FCollisionQueryParams Params(TraceTag, bTraceComplex);
	Params.bReturnPhysicalMaterial = true;
	Params.AddIgnoredActors(ActorsToIgnore);

	TArray<FHitResult> Hits;
	switch (TraceType)
	{
	case(EDSTraceType::Channel):
		{
			ECollisionChannel CollisionChannel = UEngineTypes::ConvertToCollisionChannel(TraceChannel);
			FCollisionResponseParams ResponseParams(CollisionResponse);
			Hits = bMultiTrace ? MultiTriceByChannel(Start, End, CollisionChannel, Params, ResponseParams) : SingleTriceByChannel(Start, End, CollisionChannel, Params, ResponseParams);
			break;
		}
	case(EDSTraceType::Objects):
		{
			FCollisionObjectQueryParams ObjectParams(ObjectTypes);
			Hits = bMultiTrace ? MultiTriceByObjects(Start, End, ObjectParams, Params) : SingleTriceByObjects(Start, End, ObjectParams, Params);
			break;
		}
	case(EDSTraceType::Profile):
		{
			Hits = bMultiTrace ? MultiTriceByProfile(Start, End, Params) : SingleTriceByProfile(Start, End, Params);
			break;
		}
	}
#if ENABLE_DRAW_DEBUG
	if (bDrawDebug && DrawDebugType != EDrawDebugTrace::None)
	{
		DrawDebug(Hits, Start, End);
	}
#endif // ENABLE_DRAW_DEBUG
	return Hits;
}

void UDSTracer::DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const
{
#if ENABLE_DRAW_DEBUG
	if (DrawDebugType != EDrawDebugTrace::None)
	{
		for (const FHitResult& Hit : OutHits)
		{
			DrawDebugLineTraceSingle(GetWorld(), Hit.TraceStart, Hit.ImpactPoint, DrawDebugType, true, Hit, DebugTraceColor, DebugTraceHitColor, DebugDrawTime);
		}
	}
#endif // ENABLE_DRAW_DEBUG
}

TArray<FHitResult> UDSTracer_Line::SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(Hit, Start, End, CollisionChannel, Params, ResponseParam);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Line::SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->LineTraceSingleByObjectType(Hit, Start, End, ObjectQueryParams, Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Line::SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->LineTraceSingleByProfile(Hit, Start, End, ProfileName, Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Line::MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByChannel(Hits, Start, End, CollisionChannel, Params, ResponseParam);
	return Hits;
}

TArray<FHitResult> UDSTracer_Line::MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByObjectType(Hits, Start, End, ObjectQueryParams, Params);
	return Hits;
}

TArray<FHitResult> UDSTracer_Line::MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->LineTraceMultiByProfile(Hits, Start, End, ProfileName, Params);
	return Hits;
}

/****************/
/** Tracer_Sphere **/
/****************/

TArray<FHitResult> UDSTracer_Sphere::SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, CollisionChannel, FCollisionShape::MakeSphere(Radius), Params, ResponseParam);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Sphere::SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByObjectType(Hit, Start, End, FQuat::Identity, ObjectQueryParams, FCollisionShape::MakeSphere(Radius), Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Sphere::SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByProfile(Hit, Start, End, FQuat::Identity, ProfileName, FCollisionShape::MakeSphere(Radius), Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Sphere::MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, CollisionChannel, FCollisionShape::MakeSphere(Radius), Params, ResponseParam);
	return Hits;
}

TArray<FHitResult> UDSTracer_Sphere::MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByObjectType(Hits, Start, End, FQuat::Identity, ObjectQueryParams, FCollisionShape::MakeSphere(Radius), Params);
	return Hits;
}

TArray<FHitResult> UDSTracer_Sphere::MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByProfile(Hits, Start, End, FQuat::Identity, ProfileName, FCollisionShape::MakeSphere(Radius), Params);
	return Hits;
}

void UDSTracer_Sphere::DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const
{
	Super::DrawDebug(OutHits, Start, End);
	DrawDebugSweptSphere(GetWorld(), Start, End, Radius, DebugTraceColor.ToFColor(true), (DrawDebugType == EDrawDebugTrace::Persistent), DebugDrawTime);
}

/****************/
/** Tracer_Box **/
/****************/

TArray<FHitResult> UDSTracer_Box::SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByChannel(Hit, Start, End, Rotation.Quaternion(), CollisionChannel, FCollisionShape::MakeBox(BoxHalfExtent), Params, ResponseParam);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Box::SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByObjectType(Hit, Start, End, Rotation.Quaternion(), ObjectQueryParams, FCollisionShape::MakeBox(BoxHalfExtent), Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Box::SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByProfile(Hit, Start, End, Rotation.Quaternion(), ProfileName, FCollisionShape::MakeBox(BoxHalfExtent), Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Box::MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByChannel(Hits, Start, End, Rotation.Quaternion(), CollisionChannel, FCollisionShape::MakeBox(BoxHalfExtent), Params, ResponseParam);
	return Hits;
}

TArray<FHitResult> UDSTracer_Box::MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByObjectType(Hits, Start, End, Rotation.Quaternion(), ObjectQueryParams, FCollisionShape::MakeBox(BoxHalfExtent), Params);
	return Hits;
}

TArray<FHitResult> UDSTracer_Box::MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByProfile(Hits, Start, End, Rotation.Quaternion(), ProfileName, FCollisionShape::MakeBox(BoxHalfExtent), Params);
	return Hits;
}

void UDSTracer_Box::DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const
{
	Super::DrawDebug(OutHits, Start, End);
	DrawDebugSweptBox(GetWorld(), Start, End, Rotation, BoxHalfExtent, DebugTraceColor.ToFColor(true), (DrawDebugType == EDrawDebugTrace::Persistent), DebugDrawTime);
}

/****************/
/** Tracer_Capsule **/
/****************/

TArray<FHitResult> UDSTracer_Capsule::SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByChannel(Hit, Start, End, Rotation.Quaternion(), CollisionChannel, FCollisionShape::MakeCapsule(Radius, HalfHeight), Params, ResponseParam);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Capsule::SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByObjectType(Hit, Start, End, Rotation.Quaternion(), ObjectQueryParams, FCollisionShape::MakeCapsule(Radius, HalfHeight), Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Capsule::SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	GetWorld()->SweepSingleByProfile(Hit, Start, End, Rotation.Quaternion(), ProfileName, FCollisionShape::MakeCapsule(Radius, HalfHeight), Params);
	return {Hit};
}

TArray<FHitResult> UDSTracer_Capsule::MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByChannel(Hits, Start, End, Rotation.Quaternion(), CollisionChannel, FCollisionShape::MakeCapsule(Radius, HalfHeight), Params, ResponseParam);
	return Hits;
}

TArray<FHitResult> UDSTracer_Capsule::MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByObjectType(Hits, Start, End, Rotation.Quaternion(), ObjectQueryParams, FCollisionShape::MakeCapsule(Radius, HalfHeight), Params);
	return Hits;
}

TArray<FHitResult> UDSTracer_Capsule::MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	GetWorld()->SweepMultiByProfile(Hits, Start, End, Rotation.Quaternion(), ProfileName, FCollisionShape::MakeCapsule(Radius, HalfHeight), Params);
	return Hits;
}

void UDSTracer_Capsule::DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const
{
	Super::DrawDebug(OutHits, Start, End);
	DrawDebugCapsuleTraceMulti(GetWorld(), Start, End, Radius, HalfHeight, Rotation, DrawDebugType, true, OutHits, DebugTraceColor.ToFColor(true), DebugTraceHitColor.ToFColor(true), DebugDrawTime);
}


/****************/
/** Tracer_Cone **/
/****************/

TArray<FHitResult> UDSTracer_Cone::SingleTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	FHitResult Hit;
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, CollisionChannel, FCollisionShape::MakeSphere(ConeBaseRadius), Params, ResponseParam);
	return FilterHits(Start, End, {Hit});
}

TArray<FHitResult> UDSTracer_Cone::SingleTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	GetWorld()->SweepSingleByObjectType(Hit, Start, End, FQuat::Identity, ObjectQueryParams, FCollisionShape::MakeSphere(ConeBaseRadius), Params);
	return FilterHits(Start, End, {Hit});
}

TArray<FHitResult> UDSTracer_Cone::SingleTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	FHitResult Hit;
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	GetWorld()->SweepSingleByProfile(Hit, Start, End, FQuat::Identity, ProfileName, FCollisionShape::MakeSphere(ConeBaseRadius), Params);
	return FilterHits(Start, End, {Hit});
}

TArray<FHitResult> UDSTracer_Cone::MultiTriceByChannel(const FVector& Start, const FVector& End, ECollisionChannel CollisionChannel, const FCollisionQueryParams& Params, const FCollisionResponseParams& ResponseParam) const
{
	TArray<FHitResult> Hits;
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, CollisionChannel, FCollisionShape::MakeSphere(ConeBaseRadius), Params, ResponseParam);
	return FilterHits(Start, End, Hits);
}

TArray<FHitResult> UDSTracer_Cone::MultiTriceByObjects(const FVector& Start, const FVector& End, const FCollisionObjectQueryParams& ObjectQueryParams, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	GetWorld()->SweepMultiByObjectType(Hits, Start, End, FQuat::Identity, ObjectQueryParams, FCollisionShape::MakeSphere(ConeBaseRadius), Params);
	return FilterHits(Start, End, Hits);
}

TArray<FHitResult> UDSTracer_Cone::MultiTriceByProfile(const FVector& Start, const FVector& End, const FCollisionQueryParams& Params) const
{
	TArray<FHitResult> Hits;
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	GetWorld()->SweepMultiByProfile(Hits, Start, End, FQuat::Identity, ProfileName, FCollisionShape::MakeSphere(ConeBaseRadius), Params);
	return FilterHits(Start, End, Hits);
}

void UDSTracer_Cone::DrawDebug(const TArray<FHitResult>& OutHits, const FVector& Start, const FVector& End) const
{
	Super::DrawDebug(OutHits, Start, End);
	const float ConeBaseRadius = GetBaseRadius(Start, End);
	const float ConeHeight = (End - Start).Length();
	const float ConeHalfAngleRad = FMath::DegreesToRadians(ConeHalfAngle);
	const float ConeSlantHeight = FMath::Sqrt((ConeBaseRadius * ConeBaseRadius) + (ConeHeight * ConeHeight)); // s = sqrt(r^2 + h^2)
	DrawDebugCone(GetWorld(), Start, (End - Start).GetSafeNormal(), ConeSlantHeight, ConeHalfAngleRad, ConeHalfAngleRad, 32,
		DebugTraceColor.ToFColor(true), (DrawDebugType == EDrawDebugTrace::Persistent), DebugDrawTime);
}

float UDSTracer_Cone::GetBaseRadius(const FVector& Start, const FVector& End) const
{
	return  (End - Start).Length() * tan(FMath::DegreesToRadians(ConeHalfAngle));
}

TArray<FHitResult> UDSTracer_Cone::FilterHits(const FVector& Start, const FVector& End, const TArray<FHitResult>& InHits) const
{
	TArray<FHitResult> OutHits;
	for (const FHitResult& HitResult : InHits)
	{
		const FVector HitDirection = (HitResult.ImpactPoint - Start).GetSafeNormal();
		const double Dot = FVector::DotProduct((End - Start).GetSafeNormal(), HitDirection);
		// theta = arccos((A • B) / (|A|*|B|)). |A|*|B| = 1 because A and B are unit vectors.
		const double DeltaAngle = FMath::Acos(Dot);

		// Hit is outside the angle of the cone.
		if (DeltaAngle > FMath::DegreesToRadians(ConeHalfAngle))
		{
			continue;
		}

		const double Distance = (HitResult.ImpactPoint - Start).Length();
		// Hypotenuse = adjacent / cos(theta)
		const double LengthAtAngle = (End - Start).Length() / cos(DeltaAngle);

		// Hit is beyond the cone. This can happen because we sweep with spheres, which results in a cap at the end of the sweep.
		if (Distance > LengthAtAngle)
		{
			continue;
		}

		OutHits.Add(HitResult);
	}
	return OutHits;
}
