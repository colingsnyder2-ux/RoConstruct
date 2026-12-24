// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "script/Script.h"
#include "v8datamodel/Value.h"
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "v8tree/Instance.h"

extern "C" const unsigned int g_0084978c[];
extern "C" const unsigned int g_00849780[];
extern "C" const unsigned int g_00849778[];
extern "C" const unsigned int g_00849770[];
extern "C" const unsigned int g_00849760[];
extern "C" const unsigned int g_00849750[];
extern "C" const unsigned int g_00849740[];
extern "C" const unsigned int g_00849730[];
extern "C" const unsigned int g_00849720[];
extern "C" const unsigned int g_00849710[];
extern "C" const float g_0097d320;
extern "C" const float g_0097d324;
extern "C" const float g_0097d328;

namespace
{
	typedef RBX::DescribedCreatable<RBX::Script, RBX::Instance, RBX::sScript> ValueConstructorBase;

	// INFERRED: The three floats begin at +0x130.
	struct __declspec(novtable) Color3ValueLayout : ValueConstructorBase
	{
		float x;
		float y;
		float z;

		__forceinline Color3ValueLayout()
		{
			unsigned int* p = reinterpret_cast<unsigned int*>(this);
			p[0x00 / 4] = reinterpret_cast<unsigned int>(g_0084978c);
			p[0x10 / 4] = reinterpret_cast<unsigned int>(g_00849780);
			p[0x14 / 4] = reinterpret_cast<unsigned int>(g_00849778);
			p[0x20 / 4] = reinterpret_cast<unsigned int>(g_00849770);
			p[0x24 / 4] = reinterpret_cast<unsigned int>(g_00849760);
			p[0x44 / 4] = reinterpret_cast<unsigned int>(g_00849750);
			p[0x64 / 4] = reinterpret_cast<unsigned int>(g_00849740);
			p[0x84 / 4] = reinterpret_cast<unsigned int>(g_00849730);
			p[0xa4 / 4] = reinterpret_cast<unsigned int>(g_00849720);
			p[0xc4 / 4] = reinterpret_cast<unsigned int>(g_00849710);

			x = g_0097d320;
			y = g_0097d324;
			z = g_0097d328;

			std::string name("Value");
			RBX::Instance::setName(name);
		}
	};
}

extern "C" RBX::Color3Value* __fastcall fn_006388b0(RBX::Color3Value* self, int unusedEdx)
{
	// INFERRED: Direct construction removes the allocation null branch.
	// MSVC 2008 byte match remains unverified.
	Color3ValueLayout* value = reinterpret_cast<Color3ValueLayout*>(self);
	value->Color3ValueLayout::Color3ValueLayout();
	return self;
}

// 00638dd0: boost machinery instantiated for the functor whose typeid the binary names here
// INFERRED: std::allocator<void> (signal path: caller 00639bb0) over the byte-identical [('ctor', 'functionN', 'fb')]

typedef RBX::Reflection::SignalDescImpl<1, void(double)>::GenericSlotAdapter F;
// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
#pragma auto_inline(off)
#pragma inline_depth(0)

void c2770_FunctorInst_00638dd0_1(F g)
{
	boost::function1<void, double, std::allocator<void> > f(g);
}

#pragma inline_depth()
#pragma auto_inline(on)

struct ClampedFloatObject
{
	char pad[0x14c];
	float minValue; // +0x14c
	float value;    // +0x150
};

// INFERRED: global float upper bound at 0x8163a4
extern "C" float g_float_008163a4;
// INFERRED: property descriptor at 0x96d49c, passed to the change notifier
extern "C" char g_desc_0096d49c[];

// INFERRED: tail-called thiscall helper (property-changed raise) taking a descriptor pointer

extern "C" void __fastcall fn_004490c0(ClampedFloatObject* self, int unusedEdx, float v)
{
	float upper = g_float_008163a4;
	const float* p = (v > self->minValue) ? &v : &self->minValue;
	if (!(upper > *p))
		p = &upper;
	float result = *p;
	if (self->value != result)
	{
		self->value = result;
		((RBX::Instance*)self)->raisePropertyChanged(*(const RBX::Reflection::PropertyDescriptor*)(g_desc_0096d49c));
	}
}
