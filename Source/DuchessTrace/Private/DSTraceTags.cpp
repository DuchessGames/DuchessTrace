
#include "DSTraceTags.h"

namespace DSTraceTags
{
	/** Trace scanner type Tags **/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceScannerType_Interact, "TraceScannerType.Interact", "Scanner type: interact")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceScannerType_Pickup,   "TraceScannerType.Pickup",   "Scanner type: pickup")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceScannerType_Sight,    "TraceScannerType.Sight",    "Scanner type: sight")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceScannerType_Aim,      "TraceScannerType.Aim",      "Scanner type: aim")

	/** Trace target type Tags **/
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceTargetType_Interact, "TraceTargetType.Interact", "Target type: interact")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceTargetType_Pickup,   "TraceTargetType.Pickup",   "Target type: pickup")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceTargetType_Enemy,    "TraceTargetType.Enemy",    "Target type: enemy")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(TraceTargetType_Player,   "TraceTargetType.Player",   "Target type: player")
}
