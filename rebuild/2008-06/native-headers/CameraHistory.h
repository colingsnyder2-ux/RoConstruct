#pragma once
// recordCameraHistory: change-history entry for camera and edit commands (ChangeHistoryService.cpp).
namespace RBX
{
	class Instance;
	void recordCameraHistory(const char* name, const Instance* context);
}
