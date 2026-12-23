// =============================================================================
// last_value_operator.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/last_value_operator.cpp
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

// INFERRED: the target is the stock boost 1.34 signal2<void,float,float>::operator().
#include <functional>
#include <memory>
#include <boost/function.hpp>
#include <boost/signal.hpp>
#include <windows.h>
#include <sstream>

typedef boost::function<void (float, float), std::allocator<void> > RbxFloat2Slot;

template class boost::signal2<void, float, float, boost::last_value<void>, int,
	std::less<int>, RbxFloat2Slot>;

// INFERRED: no class header was supplied, so the function is declared on a raw `self` pointer
// with the member offsets taken from the disassembly. Callees use the fn_<addr> convention.

struct Heartbeat {
	float time; // INFERRED: first pushed-last value = accumulated time
	float step; // INFERRED: second value = the incoming step argument
};

// Notifier<RunService, Heartbeat>::raise (this = self + 0x150)
extern "C" void __fastcall fn_005549e0(void* notifier, int unusedEdx, Heartbeat hb);
// SignalDescriptor::findSignalInstance (this = descriptor at 0x973bb8, arg = signal source at self + 0x14)
extern "C" void* __fastcall fn_0056b620(void* descriptor, int unusedEdx, const void* source);
// signal2<void, float, float>::operator() (this = signalInstance + 0x10)
// INFERRED: the first stack argument is a pointer to the caller's step argument (edx also holds it).
extern "C" void __fastcall fn_00556eb0(void* signal, int unusedEdx, const float* p, float a, float b);

extern "C" void __fastcall fn_005571b0(char* self, int unusedEdx, float step)
{
	double& total = *(double*)(self + 0x1b8);
	total += step;

	Heartbeat hb;
	hb.time = (float)total;
	hb.step = step;
	fn_005549e0(self + 0x150, 0, hb);

	void* inst = fn_0056b620((void*)0x973bb8, 0, self + 0x14);
	if (inst)
		fn_00556eb0((char*)inst + 0x10, 0, &step, step, step);
}

namespace boost
{

	// INFERRED: signature from mangled name ?call_once@boost@@YAXP6AXXZAAJ@Z

}

// INFERRED: no headers were available, so the layout is a local analog. Bases are
// polymorphic subobjects at the offsets that the vtable stores in the disassembly write to.
namespace RBX
{
	extern char* sScript;
	class Script;
	class Instance;

	namespace Stats
	{
		class Item {
		public:
			Item();
			virtual ~Item();
			char pad[0x0c];
		};
	}

	struct B10 { virtual void f10(); };
	struct B14 { virtual void f14(); };
	struct B20 { virtual void f20(); };
	struct B24 { virtual void f24(); char p[0x1c]; };
	struct B44 { virtual void f44(); char p[0x1c]; };
	struct B64 { virtual void f64(); char p[0x1c]; };
	struct B84 { virtual void f84(); char p[0x1c]; };
	struct BA4 { virtual void fa4(); char p[0x1c]; };
	struct BC4 { virtual void fc4(); char p[0x1c]; };

	template<class T, class Base, char*& Name>
	class FactoryProduct : public Stats::Item {
	protected:
		FactoryProduct();
		B10 b10; B14 b14; B20 b20; B24 b24; B44 b44; B64 b64; B84 b84; BA4 ba4; BC4 bc4;
	};

	template<class T, class Base, char*& Name>
	FactoryProduct<T, Base, Name>::FactoryProduct() : Stats::Item() {}

	template class FactoryProduct<Script, Instance, sScript>;
}
