// =============================================================================
// 0062d9e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/0062d9e0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// from server: 100% by colin
extern int minimumCapacity;
extern int minimumCapacityInitialized;
extern const float smallGrowthFactor;
extern const float mediumGrowthFactor;
extern const float largeGrowthFactor;

struct S
{
	int* data;
	int count;
	int capacity;

	void reallocate(int oldCount);
	void resize(int newCount, bool allowShrink);
};

void S::resize(int newCount, bool allowShrink)
{
	int oldCount = count;
	count = newCount;

	int minimum;
	if (!(static_cast<unsigned char>(minimumCapacityInitialized) & 1))
	{
		minimumCapacityInitialized |= 1;
		minimum = 10;
		minimumCapacity = minimum;
	}
	else
	{
		minimum = minimumCapacity;
	}

	int initialCapacity = capacity;
	int currentCount = count;

	if (currentCount > initialCapacity)
	{
		if (initialCapacity == 0)
		{
			capacity = newCount;
			reallocate(oldCount);
			return;
		}

		if (currentCount < minimum)
		{
			capacity = minimum;
			reallocate(oldCount);
			return;
		}

		double factor = smallGrowthFactor;
		unsigned int bytes = capacity * sizeof(int);
		if (bytes > 400000)
			factor = largeGrowthFactor;
		else if (bytes > 64000)
			factor = mediumGrowthFactor;

		int previousCapacity = capacity;
		capacity = static_cast<int>(factor * previousCapacity)
			- previousCapacity + currentCount;

		if (capacity < minimumCapacity)
			capacity = minimumCapacity;

		reallocate(oldCount);
		return;
	}

	if (currentCount <= initialCapacity / 3 &&
		allowShrink &&
		currentCount > minimum)
	{
		if (currentCount >= oldCount)
			currentCount = oldCount;

		reallocate(currentCount);
	}
}
