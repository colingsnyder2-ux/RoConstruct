You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?axes@Shape@G3D@@UAEAAVCoordinateFrame@2@XZ at 0x0056be10   (demangled: public: virtual class G3D::CoordinateFrame & __thiscall G3D::Shape::axes(void))
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0056be10 mov eax, dword ptr fs:[0]
0056be16 push -1
0056be18 push 0x7cfb8e
0056be1d push eax
0056be1e mov eax, 1
0056be23 mov dword ptr fs:[0], esp
0056be2a test byte ptr [0x974b00], al
0056be30 jne 0x56be57
0056be32 or dword ptr [0x974b00], eax
0056be38 mov ecx, 0x974af4
0056be3d mov dword ptr [esp + 8], 0
0056be45 call 0x563070 ; ??0GuidRegistryMutex@RBX@@QAE@XZ
0056be4a push 0x7fd1a0
0056be4f call 0x6a17af ; _atexit
0056be54 add esp, 4
0056be57 mov ecx, dword ptr [esp]
0056be5a mov eax, 0x974af4
0056be5f mov dword ptr fs:[0], ecx
0056be66 add esp, 0xc
0056be69 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0056be10  unit: RBX::Reflection::_N::?$TypedPropertyDescriptor  size: 90 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0056be10
//
// 0056be10  64a100000000         mov eax, dword ptr fs:[0]
// 0056be16  6aff                 push -1
// 0056be18  688efb7c00           push 0x7cfb8e
// 0056be1d  50                   push eax
// 0056be1e  b801000000           mov eax, 1
// 0056be23  64892500000000       mov dword ptr fs:[0], esp
// 0056be2a  8405004b9700         test byte ptr [0x974b00], al
// 0056be30  7525                 jne 0x56be57
// 0056be32  0905004b9700         or dword ptr [0x974b00], eax
// 0056be38  b9f44a9700           mov ecx, 0x974af4
// 0056be3d  c744240800000000     mov dword ptr [esp + 8], 0
// 0056be45  e82672ffff           call 0x563070
// 0056be4a  68a0d17f00           push 0x7fd1a0
// 0056be4f  e85b591300           call 0x6a17af
// 0056be54  83c404               add esp, 4
// 0056be57  8b0c24               mov ecx, dword ptr [esp]
// 0056be5a  b8f44a9700           mov eax, 0x974af4
// 0056be5f  64890d00000000       mov dword ptr fs:[0], ecx
// 0056be66  83c40c               add esp, 0xc
// 0056be69  c3                   ret 
// library g3d-6.09/GLG3Dcpp\Shape.cpp (function ?axes@Shape@G3D@@UAEAAVCoordinateFrame@2@XZ)

// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
// roc-lib: g3d-6.09 GLG3Dcpp/Shape.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// BlockBallShape.cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::Block::getEdgeVertex 00606b00 (inactive), `?getEdgeVertex@Block@RBX@@QBEPBVVector3@G3D@@H@Z`
// (identity-registry). It sits in the contact code range (00606xxx) and is called twice by
// BlockBlockContact::loadGeoPairEdgeEdge 00607ea0 (`ret 4`, this = Primitive +0x9c geometry, returns a vertex
// pointer stored in the GeoPair).
// The other Block / Ball / Geometry shape targets of this batch are already defined as inline in-class bodies in
// native-headers/v8world/Geometry2008.h, Block2008.h and Ball2008.h, and are not duplicated here.
//
// Unit-local redeclaration (pattern of BlockBlockContactStep.cpp): RBX::Block is copied from
// native-headers/v8world/Block2008.h (same base, fields, offsets, slots) plus the public const member
// getEdgeVertex(int), which that read-only header does not declare (proposal in the batch result).
#include "v8world/Geometry2008.h"
#include "v8kernel/Pair.h"
#include "util/NormalId.h"
#include <G3D/Vector2.h>
#include <G3D/Vector3int16.h>

namespace RBX
{
	class Block : public Geometry
	{
		friend struct ::NativeWorldShapesLayout;

	private:
		const G3D::Vector3* vertices; // +0x10
		float cornerRadius;           // +0x14

	private:
		// inlined into getBallBlockInfo 00647a20
		const G3D::Vector3* getCornerPoint(const G3D::Vector3int16& clip) const
		{
			return &vertices[((clip.x <= 0) * 2 + (clip.y <= 0)) * 2 + (clip.z <= 0)];
		}
		const G3D::Vector3* getEdgePoint(const G3D::Vector3int16& clip, NormalId& normalID) const;    // 00647900
		const G3D::Vector3* getPlanePoint(const G3D::Vector3int16& clip, NormalId& normalID) const;   // 00647990
		G3D::Matrix3 getMomentHollow(float mass) const;                                              // 006477b0
		virtual void onSetSize();                                                                    // 00648fd0

	public:
		Block() : vertices(NULL), cornerRadius(0.0f) {}

		virtual bool hitTest(const G3D::Ray& rayInMe, G3D::Vector3& localHitPoint, bool& inside);   // 00647f40

		virtual GeometryType getGeometryType() const     // 0077d810 (folded)
		{
			return GEOMETRY_BLOCK;
		}

		virtual float getRadius() const                  // 004e5b70
		{
			return cornerRadius;
		}

		virtual G3D::Vector3 getCenterToCorner(const G3D::Matrix3& rotation) const;   // 00648270

		virtual G3D::Matrix3 getMoment(float mass) const // 005e7390
		{
			return getMomentHollow(mass);
		}

		virtual float getGridVolume() const;             // 006478f0

		void projectToFace(G3D::Vector3& ray, G3D::Vector3int16& clip, int& onBorder);                                   // 00647b90
		GeoPairType getBallInsideInfo(const G3D::Vector3& ray, const G3D::Vector3*& offset, NormalId& normalID);         // 00647ab0
		GeoPairType getBallBlockInfo(int onBorder, G3D::Vector3int16 clip, const G3D::Vector3*& offset, NormalId& normalID); // 00647a20
		int getClosestEdge(const G3D::Matrix3& rotation, NormalId normalID, G3D::Vector3& crossAxis);                   // 00647d10
		G3D::Vector2 getProjectedVertex(const G3D::Vector3& vertex, NormalId normalID);                                  // 00647c70

		const G3D::Vector3* getEdgeVertex(int edgeId) const;                                                            // 00606b00

		const G3D::Vector3& getExtent() const
		{
			return *vertices;
		}
	};

	// 0084aec8: six faces of four corner indices into the eight Block vertices (24 ints, .rdata of thi

## Your previous draft compiled but is only 0.0% byte-identical to the original. Make it byte-exact. Instruction diff (- original, + yours; addresses/relocations masked):
== 0056be10 90 bytes unit=RBX::Reflection::_N::?$TypedPropertyDescriptor
candidate ?axes@Shape@G3D@@UAEAAVCoordinateFrame@2@XZ 90 bytes: IDENTICAL (relocs masked)

## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 0056be10 is an identical-COMDAT-folded function-local-static getter, not a real Shape::axes body.
// It is labelled Shape::axes only because of the folded symbol name. The bytes build a static
// RBX::GuidRegistryMutex (ctor 00563070) with an atexit dtor and return its address.

namespace G3D
{
	class CoordinateFrame;

	class Shape
	{
	public:
		virtual CoordinateFrame& axes();
	};
}

namespace RBX
{
	// INFERRED: opaque layout; the ctor and dtor live elsewhere (ctor 00563070, dtor stub 007fd1a0)
	class GuidRegistryMutex
	{
	public:
		GuidRegistryMutex();
		~GuidRegistryMutex();
	};
}

G3D::CoordinateFrame& G3D::Shape::axes()
{
	static RBX::GuidRegistryMutex mutex;
	return *reinterpret_cast<G3D::CoordinateFrame*>(&mutex);
}

```
Fix the source so the compiler emits the original instructions (control flow, EH frame, locals, call order, inlining), and answer with the full corrected file in one cpp fenced block.