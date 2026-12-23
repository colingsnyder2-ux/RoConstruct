// =============================================================================
// ViewNewCharacterMeshTables.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/ViewNewCharacterMeshTables.cpp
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

// INFERRED: table names from the updateMesh call-site order (torso, left/right leg, left/right arm); data identical to exe.
namespace RenderBase { struct Mesh; }
namespace RBX
{
	struct MeshRef {
		RenderBase::Mesh* m_pointer;
		void setPointer(RenderBase::Mesh*);   // provider: ViewNewPartChunkRecovery2008.obj
		MeshRef& assign(const MeshRef&);
	};
	// INFERRED: 004d7560 shared ReferenceCountedPointer copy-assign thunk: setPointer(p.ptr); return this.
	MeshRef& MeshRef::assign(const MeshRef& p) { setPointer(p.m_pointer); return *this; }
	namespace ViewNew
	{
		extern const float atlasRects[72];
		const float atlasRects[72] = {
			0.333333343f, 0.0f, 0.166666672f, 0.333333343f,
				0.0f, 0.333333343f, 0.333333343f, 0.333333343f,
				0.5f, 0.0f, 0.166666672f, 0.333333343f,
				0.666666687f, 0.0f, 0.333333343f, 0.333333343f,
				0.0f, 0.166666672f, 0.333333343f, 0.166666672f,
				0.0f, 0.0f, 0.333333343f, 0.166666672f,
				0.333333343f, 0.333333343f, 0.166666672f, 0.333333343f,
				0.5f, 0.333333343f, 0.166666672f, 0.333333343f,
				0.666666687f, 0.333333343f, 0.166666672f, 0.333333343f,
				0.833333313f, 0.333333343f, 0.166666672f, 0.333333343f,
				0.0f, 0.666666687f, 0.166666672f, 0.166666672f,
				0.0f, 0.833333313f, 0.166666672f, 0.166666672f,
				0.333333343f, 0.666666687f, 0.166666672f, 0.333333343f,
				0.5f, 0.666666687f, 0.166666672f, 0.333333343f,
				0.666666687f, 0.666666687f, 0.166666672f, 0.333333343f,
				0.833333313f, 0.666666687f, 0.166666672f, 0.333333343f,
				0.166666672f, 0.666666687f, 0.166666672f, 0.166666672f,
				0.166666672f, 0.833333313f, 0.166666672f, 0.166666672f
		};
		extern const int torsoIndices[6];
		const int torsoIndices[6] = { 3, 1, 2, 0, 4, 5 };  // 941568
		extern const int rightLegIndices[6];
		const int rightLegIndices[6] = { 7, 9, 6, 8, 10, 11 };  // 941580
		extern const int leftLegIndices[6];
		const int leftLegIndices[6] = { 14, 12, 13, 15, 16, 17 };  // 941598
		extern const int rightArmIndices[6];
		const int rightArmIndices[6] = { 7, 9, 6, 8, 10, 11 };  // 9415b0
		extern const int leftArmIndices[6];
		const int leftArmIndices[6] = { 14, 12, 13, 15, 16, 17 };  // 9415c8
		extern const int torsoFlags[6];
		const int torsoFlags[6] = { 2, 2, 2, 2, 2, 1 };  // 9415e0
		extern const int rightLegFlags[6];
		const int rightLegFlags[6] = { 2, 2, 2, 2, 2, 1 };  // 9415f8
		extern const int leftLegFlags[6];
		const int leftLegFlags[6] = { 2, 2, 2, 2, 2, 1 };  // 941610
		extern const int rightArmFlags[6];
		const int rightArmFlags[6] = { 2, 2, 2, 2, 2, 1 };  // 941628
		extern const int leftArmFlags[6];
		const int leftArmFlags[6] = { 2, 2, 2, 2, 2, 1 };  // 941640
	}
}
