#include <math.h>
// =============================================================================
// StatsViewGetters.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/StatsViewGetters.cpp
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

// INFERRED: view class bodies/offsets from asm only (005a0090..005a0120, 005faa20..005fadd0, 00574fa0..00574fd0, 005e9160..005e9180, 005a0490).
namespace RBX
{
	class StatsWorkspaceView { public:
		double joinTime() const; double xmlTime() const; double syncHttpTime() const; double fileTimeTotal() const; };
	class StatsRunView { public:
		double physicsCPU() const; double renderCPU() const; double uiCPU() const; };
	class StatsKernelView { public: int solverIterations() const;
		int numPoints() const; int numConnectors() const; int numBodies() const; int matrixSize() const; };
	class StatsWorldView { public: int getMetric(int) const;
		int maxBucketSize() const; int numHashNodes() const; int numLinkCalls() const; int numContacts() const;
		int numPrimitives() const; float environmentSpeed() const; };
	struct StatsMetricSrc { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual int metric(int); };
#define F(T, off) (*(T*)((char*)this + off))
	double StatsWorkspaceView::joinTime() const { return F(double, 0x420); }
	double StatsWorkspaceView::xmlTime() const { return F(double, 0x418); }
	double StatsWorkspaceView::syncHttpTime() const { return F(double, 0x410); }
	double StatsWorkspaceView::fileTimeTotal() const { return F(double, 0x420) + F(double, 0x418) + F(double, 0x410); }
	double StatsRunView::physicsCPU() const { return 1.0f / F(float, 0x1c0) * F(double, 0x1c8) * 100.0; }
	double StatsRunView::renderCPU() const { return 1.0f / F(float, 0x1c0) * F(double, 0x1d0) * 100.0; }
	double StatsRunView::uiCPU() const { return 1.0f / F(float, 0x1c0) * F(double, 0x1d8) * 100.0; }
	int StatsWorldView::numPrimitives() const { return F(int, 0xb0); }
	float StatsWorldView::environmentSpeed() const { return F(float, 0x80); }
	int StatsWorldView::numLinkCalls() const { return F(int, 0xec); }
	int StatsWorldView::numContacts() const { return F(int, 0xe8); }
	int StatsKernelView::numPoints() const { return *(int*)(*(char**)((char*)this + 0x10) + 0x1c); }
	int StatsKernelView::numConnectors() const { return *(int*)(*(char**)((char*)this + 0x10) + 0x28); }
	int StatsKernelView::numBodies() const { return *(int*)(*(char**)((char*)this + 0x10) + 4); }
	int StatsKernelView::matrixSize() const { char* k = *(char**)((char*)this + 0x10); return (int)((char*)(*(int*)(k + 0x28)) + *(int*)(k + 4) * 6) ; }
	int StatsWorldView::numHashNodes() const { char* h = **(char***)((char*)this + 0x84); return *(int*)(h + 0x78); }
	int StatsWorldView::maxBucketSize() const { char* h = **(char***)((char*)this + 0x84); return *(int*)(h + 0x7c); }
	int StatsKernelView::solverIterations() const { char* k = *(char**)((char*)this + 0x10); int n = *(int*)(k + 0x28) + *(int*)(k + 4) * 6 + 4; return (int)sqrt(sqrt((double)n)) + 1; }
	int StatsWorldView::getMetric(int i) const { StatsMetricSrc* m = *(StatsMetricSrc**)((char*)this + 0x88); return m->metric(i); }
}
