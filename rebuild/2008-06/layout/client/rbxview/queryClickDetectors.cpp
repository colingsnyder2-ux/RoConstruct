// =============================================================================
// queryClickDetectors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/queryClickDetectors.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

struct Detector;

struct Instance {
	virtual void anchor();
	char padding[256];
	Instance* parent;
	Detector* getDetector();
};

struct Detector {
	char padding[324];
	float maximumDistance;
	void activate(Instance*, float);
};

extern char instanceType[];
extern char workspaceType[];
extern "C" void* __cdecl castInstance(
	Instance*, int, void*, void*, int);

bool func_00629b20(Instance* instance, float distance, bool activate)
{
	if (instance) {
		Instance* current = instance;
		do {
			Detector* detector = current->getDetector();
			if (detector && detector->maximumDistance > distance) {
				if (activate)
					detector->activate(instance, distance);
				return true;
			}
			current = current->parent;
		} while (current &&
			!castInstance(current, 0, instanceType, workspaceType, 0));
	}
	return false;
}
