#include "util/GuidRegistry.h"

// Browser build is single-threaded; preserve recursive lock depth without a host mutex.
namespace RBX {
GuidRegistryMutex::GuidRegistryMutex() : handle(0), criticalSection(false), count(0) {}
GuidRegistryMutex::~GuidRegistryMutex() {}
void GuidRegistryMutex::lock() { ++count; }
void GuidRegistryMutex::unlock() { --count; }
}
