
#include "DSTraceTargetComponent.h"

TArray<UDSTraceScannerComponent*> UDSTraceTargetComponent::GetTraceScanners() const
{
	TArray<UDSTraceScannerComponent*> Result;
	Result.Reserve(TraceScanners.Num());

	for (const TWeakObjectPtr<UDSTraceScannerComponent>& ScannerPtr : TraceScanners)
	{
		if (UDSTraceScannerComponent* Scanner = ScannerPtr.Get())
		{
			Result.Add(Scanner);
		}
	}

	return Result;
}

void UDSTraceTargetComponent::AddTraceScanner(UDSTraceScannerComponent* ScannerComponent)
{
	if (!TraceScanners.Contains(ScannerComponent))
	{
		TraceScanners.Add(ScannerComponent);
		OnTraceScannerAdded.Broadcast(ScannerComponent);
	}
}

void UDSTraceTargetComponent::RemoveTraceScanner(UDSTraceScannerComponent* ScannerComponent)
{
	if (TraceScanners.Contains(ScannerComponent))
	{
		TraceScanners.Remove(ScannerComponent);
		OnTraceScannerRemoved.Broadcast(ScannerComponent);
	}
}
