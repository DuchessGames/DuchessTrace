
#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace DSTraceTags
{
	/** Trace scanner type Tags **/
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceScannerType_Interact)
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceScannerType_Pickup)
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceScannerType_Sight)
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceScannerType_Aim)

	/** Trace target type Tags **/
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceTargetType_Interact)
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceTargetType_Pickup)
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceTargetType_Enemy)
	DUCHESSTRACE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(TraceTargetType_Player)
}
