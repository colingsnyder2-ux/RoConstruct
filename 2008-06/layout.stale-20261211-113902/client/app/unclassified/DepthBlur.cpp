// INFERRED: minimal local declaration of RBX::Name; no header was provided for it.
namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: the global is a reference to a declared Name (stored as a pointer at 0x96ee2c).
const RBX::Name& tag_roblox_code = RBX::Name::declare("roblox_code", -1);


// INFERRED: tag_part is a global reference to the interned Name "part" (stored as a pointer at 0x96ee34).
extern const RBX::Name& tag_part;
const RBX::Name& tag_part = RBX::Name::declare("part", -1);

#include <new>
#include <cstddef>

// INFERRED: the callee at 0x6a0920 is the CRT operator new, called with a single size argument.
extern "C" void* fn_006a0920(unsigned size);

// INFERRED: holder<boost::function<...>> is a 0x28-byte object. Its out-of-line copy
// constructor lives at 0x49f5b0 and is called thiscall (ecx only, no edx) and returns this.
// It is declared as a real constructor and left undefined here, so the call site compiles to
// a plain thiscall that returns this. The linker alias below binds it to fn_0049f5b0.
struct FuncHolder
{
    char data[0x28];

    FuncHolder(const void* srcHeld);

    static void* operator new(size_t n)
    {
        return fn_006a0920((unsigned)n);
    }
    static void operator delete(void* p)
    {
        ::operator delete(p);
    }
};

// INFERRED: alias the undefined constructor symbol to the shared fn_0049f5b0 symbol (fastcall decoration).
#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0049f5b0@12")

extern "C" FuncHolder* __fastcall fn_0049f620(FuncHolder* self, int unusedEdx)
{
    // clone(): return new holder(held);  held lives at this+8
    return new FuncHolder((const char*)self + 8);
}

#include <stddef.h>

// INFERRED: fn_006a0920 is the CRT allocator (operator new); the disassembly pushes one
// argument (0x28) and pops 4 bytes afterwards, so it is declared with a single parameter.
extern "C" void* fn_006a0920(size_t size);

// INFERRED: layout stand-in for any::holder<boost::function<void(shared_ptr<Instance>)>>,
// size 0x28. Its copy constructor is the real __thiscall helper at 0x004b1dc0
// (sets the vptr and copies the function). It is declared as a constructor so the
// compiler emits a true __thiscall call (no edx setup).
// NOTE: the constructor's symbol is not fn_004b1dc0; it is declared here only so the
// call is a real __thiscall.
struct HolderFn
{
    char data[0x28];
    static void* operator new(size_t) { return fn_006a0920(0x28); }
    // INFERRED: the unwind path of the new-expression frees through the normal operator delete.
    static void operator delete(void* p) { ::operator delete(p); }
    HolderFn(const void* value);
};

// any::holder<function<...>>::clone() const  { return new holder(held); }
extern "C" HolderFn* __fastcall fn_004b1e30(HolderFn* self, int unusedEdx)
{
    return new HolderFn((const char*)self + 8);
}

#include <stdlib.h>

// INFERRED: stand-in for RBX::Reflection::SignalDesc<RBX::RunService, void(float)>.
// Its constructor is a __thiscall member, so ecx = object and edx is never loaded.
struct SignalDescStub {
    // ??0?$SignalDesc@VRunService@RBX@@$$A6AXM@Z@Reflection@RBX@@QAE@PBD0@Z (0x0041bd20)
    void ctor(const char* name, const char* arg);
};

// INFERRED: global object at 0x96ce90
extern SignalDescStub g_0096ce90;

// INFERRED: compiler-generated atexit destructor stub for the global above
extern "C" void fn_007fa760();

extern "C" void fn_007eef20()
{
    g_0096ce90.ctor("DocumentComplete", "url");
    atexit(fn_007fa760);
}

#include "AppUnit504/RenderEffects.h"
#include <GLG3D/Draw.h>
#include <GLG3D/GLCaps.h>

namespace RBX {
namespace Render {
void DepthBlur::allocateTextures(const G3D::Rect2D& screenRect)
{
	if (!depth.isNull() && depth->vector2Bounds() == screenRect.wh()) {
		return;
	}

	depth = G3D::Texture::createEmpty(
		"Depth Buffer",
		(int) screenRect.width(),
		(int) screenRect.height(),
		G3D::TextureFormat::depth(0),
		G3D::Texture::DIM_2D_NPOT,
		G3D::Texture::Settings::video()
	);

	color = G3D::Texture::createEmpty(
		"Color Buffer",
		(int) screenRect.width(),
		(int) screenRect.height(),
		G3D::TextureFormat::RGB8,
		G3D::Texture::DIM_2D_NPOT,
		G3D::Texture::Settings::video()
	);

	shader->args.set("depth", depth);
	shader->args.set("color", color);
}


void DepthBlur::apply(G3D::RenderDevice* rd)
		{
			if (!shader.isNull())
			{
				rd->push2D();

				G3D::Rect2D screenRect = rd->getViewport();

				allocateTextures(screenRect);

				depth->copyFromScreen(screenRect, true);
				color->copyFromScreen(screenRect, true);

				rd->setShader(shader);

				G3D::Draw::fastRect2D(screenRect, rd, G3D::Color4(G3D::Color3::white(), 1));

				rd->pop2D();
			}
		}
}
}

// 2008-06 native EffectSettings static accessors (inactive).
#include <memory>

namespace RBX
{
	namespace Render
	{
		G3D::ToneMap* EffectSettings::getToneMap()
		{
			static std::auto_ptr<G3D::ToneMap> toneMap(new G3D::ToneMap());
			return toneMap.get();
		}

		DepthBlur* EffectSettings::getDepthBlur()
		{
			static std::auto_ptr<DepthBlur> depthBlur(new DepthBlur());
			return depthBlur.get();
		}
	}
}


// INFERRED: global at 0x96ee18 holds the pointer to the declared Name (LDraw2RobloxMap).
extern const RBX::Name* g_0096ee18;

extern "C" void fn_007efb40()
{
    g_0096ee18 = &RBX::Name::declare("LDraw2RobloxMap", -1);
}
