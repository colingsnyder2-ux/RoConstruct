// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "stats/Stats.h"
#include "util/Log.h"
#include "util/Profiling.h"
#include "script/Script.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"
#include <G3D/Stopwatch.h>

namespace RBX
{
	namespace Stats
	{
		Item* Item::createChildItem(const char* name)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<Item>();
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

	}
}

// INFERRED: ctor of DescribedCreatable<Script> derived class with one int member at 0x158; vtable pointers per disassembly.
struct ScriptDerived
{
	int pad;
};

extern "C" char g_00839f0c[];
extern "C" char g_00839efc[];
extern "C" char g_00839ef4[];
extern "C" char g_00839eec[];
extern "C" char g_00839edc[];
extern "C" char g_00839ecc[];
extern "C" char g_00839ebc[];
extern "C" char g_00839eac[];
extern "C" char g_00839e9c[];
extern "C" char g_00839e8c[];

// INFERRED: base ctor takes only ecx (original does not set edx), so declare a one-arg __fastcall.
extern "C" void __fastcall fn_005c9ed0(ScriptDerived* self);

extern "C" ScriptDerived* __fastcall fn_005c9f70(ScriptDerived* self, int unusedEdx, int value)
{
	fn_005c9ed0(self);
	*(int*)((char*)self + 0x158) = value;
	*(void**)((char*)self + 0x00) = g_00839f0c;
	*(void**)((char*)self + 0x10) = g_00839efc;
	*(void**)((char*)self + 0x14) = g_00839ef4;
	*(void**)((char*)self + 0x20) = g_00839eec;
	*(void**)((char*)self + 0x24) = g_00839edc;
	*(void**)((char*)self + 0x44) = g_00839ecc;
	*(void**)((char*)self + 0x64) = g_00839ebc;
	*(void**)((char*)self + 0x84) = g_00839eac;
	*(void**)((char*)self + 0xa4) = g_00839e9c;
	*(void**)((char*)self + 0xc4) = g_00839e8c;
	return self;
}

// INFERRED: the header path is a guess, since no class header excerpt was provided.
// INFERRED: the compiler error shows sScript is declared as an array in the header,
// so the template argument is passed as the decayed pointer (sScript), not &sScript.
// INFERRED: the body is empty. The vtable stores, the Described<Instance> classDescriptor call and the
// FactoryProduct base constructor all come from the implicit constructor expansion.
template<>
RBX::DescribedCreatable<RBX::Script, RBX::Instance, RBX::sScript>::DescribedCreatable()
{
}

extern const char pageFormat[];
extern const char pageFormat[];
extern const char pageFormat[];
extern const char pageFormat[];
extern const char pageFormat[];
extern const char pageFormat[];

extern const char sProfilingItem[];

class ProfilingItem : public RBX::DescribedNonCreatable<ProfilingItem, RBX::Stats::Item, sProfilingItem>
{
	const RBX::Profiling::Profiler& profiler; // +0x158

public:
	ProfilingItem(const RBX::Profiling::Profiler& profiler) // 005c9f70
	    : profiler(profiler)
	{
	}

	RBX::Reflection::Tuple getTimes(double window)
	{
		RBX::Profiling::Bucket data = profiler.getData(window);
		RBX::Reflection::Tuple result(3);
		result.values[0] = data.getTotalTime();
		result.values[1] = data.sampleTimeSpan;
		result.values[2] = data.frames;
		return result;
	}

protected:
	virtual void update(); // 005c9fe0
};

const char sProfilingItem[] = "ProfilingItem"; // 00839bc8 (doDeclare 005c9b20, classDescriptor 005c95e0)

namespace RBX
{
	namespace Stats
	{
		char sStatsItem[] = "StatsItem"; // 00950c6c (classDescriptor 0045dc70)
		char sStats[] = "Stats";         // 00950c64 (classDescriptor 00457af0)
	}

	template<class C, class F>
	Reflection::BoundFuncDesc<C, F, 1>::BoundFuncDesc(
	    FunctionSig function, const char* name, const char* arg1Name, Arg1 default1, Security security)
	    : FuncDesc<C>(name, security),
	      function(function),
	      default1(default1)
	{
		declareSignature(arg1Name);
	}

	namespace Stats
	{
		static Reflection::BoundFuncDesc<Item, std::string(), 0> func_GetValueString(
		    &Item::getStringValue2, "GetValueString", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Item, double(), 0> func_GetValue(
		    &Item::getValue, "GetValue", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<ProfilingItem, Reflection::Tuple(double), 1> func_GetTimes(
		    &ProfilingItem::getTimes, "GetTimes", "window", 0.0, Reflection::FunctionDescriptor::AnyCaller);

		double Item::getValue()
		{
			update();
			return val;
		}

		std::string Item::getStringValue2()
		{
			update();
			return sValue;
		}

		void Item::formatMem(size_t bytes)
		{
			setValue(bytes, Log::formatMem(bytes));
		}

		void __cdecl Item::formatValue(double value, const char* format, ...)
		{
			va_list args;
			va_start(args, format);
			setValue(value, G3D::vformat(format, args));
			va_end(args);
		}

		template<>
		void Item::formatValue<double>(const double& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<float>(const float& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<int>(const int& value)
		{
			formatValue(value, pageFormat, value);
		}

		template<>
		void Item::formatValue<unsigned int>(const unsigned int& value)
		{
			formatValue(value, pageFormat, value);
		}

		template<>
		void Item::formatValue<bool>(const bool& value)
		{
			sValue = value ? "true" : "false";
			val = value ? 1 : 0; // 005c9170 reloads the bool and uses setne, not movzx
		}

		bool Item::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Item*>(instance) != NULL;
		}

		Item* Item::createBoundMemChildItem(const char* name, const size_t& value)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<TypedMemItem>(&value);
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

		Item* Item::createBoundChildItem(const Profiling::Profiler& profiler)
		{
			boost::shared_ptr<Item> item =
			    Creatable<Instance>::create<ProfilingItem, const Profiling::Profiler&>(profiler);
			item->setName(profiler.name.c_str());
			item->setParent(this);
			return item.get();
		}

		TypedMemItem::TypedMemItem(const size_t* value) : TypedStatsItem<size_t>(value) {}

		void TypedMemItem::update()
		{
			formatMem(func());
		}

		StatsService::StatsService() : DescribedNonCreatable<StatsService, Instance, sStats>("Stats") {}

		bool StatsService::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Item*>(instance) != NULL;
		}

		XmlElement* StatsService::write()
		{
			return NULL;
		}
	}

	// INFERRED: process-wide profiling window, double at 0094f640 (.data, initial 3.0); no header declares it (the same
	extern double profilerWindow;
}

void ProfilingItem::update()
{
	RBX::Profiling::Bucket data = profiler.getData(RBX::profilerWindow);
	if (data.sampleTimeSpan > 0)
	{
		val = data.wallTimeSpan / data.sampleTimeSpan;
		__declspec(align(64)) char buffer[256]; // INFERRED: size; the frame keeps it 64-byte aligned
		if (dynamic_cast<const RBX::Profiling::CountProfiler*>(&profiler))
			sprintf(buffer, "%.3g/s", val);
		else if (data.frames > 0)
		{
			std::string frameTime = RBX::Log::formatTime(data.getFrameTime());
			sprintf(buffer, "%s, %.3gfps (%.3g%%)", frameTime.c_str(), data.getNominalFPS(), 100 * val);
		}
		else
			sprintf(buffer, "%.3g%%", 100 * val);
		sValue = buffer;
	}
	else
	{
		val = 0;
		sValue = "?";
	}
}

template class boost::_bi::list1<boost::_bi::value<unsigned int const*> >;
template class boost::_bi::value<unsigned int const*>;
template class boost::shared_ptr<RBX::Stats::TypedMemItem>;
template void RBX::Name::callDoDeclare<RBX::Stats::sStats>();

namespace RBX
{
	template<class Class>
	Class* ServiceProvider::create(const Instance* context)
	{
		for (const Instance* instance = context; instance; instance = instance->getParent())
		{
			if (const ServiceProvider* provider = dynamic_cast<const ServiceProvider*>(instance))
				return provider->create<Class>();
		}
		return NULL;
	}

	template boost::shared_ptr<Stats::Item> Creatable<Instance>::create<Stats::Item, const char*>(const char*);
	template Stats::StatsService* ServiceProvider::create<Stats::StatsService>(const Instance* context);

}

template boost::shared_ptr<RBX::Stats::Item> boost::shared_dynamic_cast<RBX::Stats::Item, RBX::Instance>(
    const boost::shared_ptr<RBX::Instance>&);

namespace RBX
{
	// INFERRED: process-wide window, see DebugSettingsProfiler.cpp (0094f640)

	double statsFPS(Profiling::CodeProfiler* p)
	{
		return p->getData(profilerWindow).getActualFPS();
	}
}

namespace RBX
{
	namespace Stats
	{
		template Item* Item::createBoundChildItem<unsigned int>(const char*, const unsigned int&); // 005bca50
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: object layout unknown; vtable stores done through byte offsets.
// INFERRED: 8-byte local is {static data ptr 0x5ec170, ctor arg}, copied to self+0x160 on convert failure.

struct Pair8
{
	const void* a;
	int b;
};

extern "C" char vt_0081a154[], vt_0081a144[], vt_0081a13c[], vt_0081a134[], vt_0081a124[];
extern "C" char vt_0081a114[], vt_0081a104[], vt_0081a0f4[], vt_0081a0e4[], vt_0081a0d4[];
extern "C" char vt_00819ce4[];
extern "C" char data_005ec170[];

extern "C" void* __fastcall fn_0045ebe0(void* self, int unusedEdx);
extern "C" bool fn_0060a2f0(Pair8* out);

#define AT(off) (*(const void**)((char*)self + (off)))

extern "C" void* __fastcall fn_0045eef0(void* self, int unusedEdx, int arg)
{
	fn_0045ebe0(self, 0);

	Pair8 v;
	v.a = data_005ec170;
	AT(0x00) = vt_0081a154;
	AT(0x10) = vt_0081a144;
	AT(0x14) = vt_0081a13c;
	AT(0x20) = vt_0081a134;
	AT(0x24) = vt_0081a124;
	AT(0x44) = vt_0081a114;
	AT(0x64) = vt_0081a104;
	AT(0x84) = vt_0081a0f4;
	AT(0xa4) = vt_0081a0e4;
	AT(0xc4) = vt_0081a0d4;
	v.b = arg;
	AT(0x158) = 0;

	if (!fn_0060a2f0(&v))
	{
		Pair8* dst = (Pair8*)((char*)self + 0x160);
		if (dst)
			*dst = v;
		AT(0x158) = vt_00819ce4;
		return self;
	}
	AT(0x158) = 0;
	return self;
}

template class RBX::Stats::TypedStatsItem<class G3D::Stopwatch>;

// 0045eef0: explicit instantiation of the class the body at 0045eef0 stores the vftable of (RTTI identity)
template class RBX::Stats::TypedStatsItem<int>;

template class RBX::Stats::TypedStatsItem<double>;

template class RBX::Stats::TypedStatsItem<float>;
template boost::shared_ptr<RBX::Stats::TypedStatsItem<float> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<float>, boost::function0<float, std::allocator<boost::function_base> > >(
    boost::function0<float, std::allocator<boost::function_base> >);

// 005a4cb0: explicit instantiation of the class the body at 005a4cb0 stores the vftable of (RTTI identity)
template boost::shared_ptr<RBX::Stats::TypedStatsItem<int> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> > >(
    boost::function0<int, std::allocator<boost::function_base> >);

template boost::shared_ptr<RBX::Stats::TypedStatsItem<double> > RBX::Creatable<RBX::Instance>::create<
    RBX::Stats::TypedStatsItem<double>, boost::function0<double, std::allocator<boost::function_base> > >(
    boost::function0<double, std::allocator<boost::function_base> >);
#pragma float_control(pop)

#pragma float_control(precise, off, push)
// ---- merged from StatsViewGetters.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <math.h>

// INFERRED: view class bodies/offsets from asm only (005a0090..005a0120, 005faa20..005fadd0, 00574fa0..00574fd0, 005e9160..005e9180, 005a0490).
namespace RBX
{
	class StatsWorkspaceView
	{
	public:
		double joinTime() const;
		double xmlTime() const;
		double syncHttpTime() const;
		double fileTimeTotal() const;
	};

	class StatsRunView
	{
	public:
		double physicsCPU() const;
		double renderCPU() const;
		double uiCPU() const;
	};

	class StatsKernelView
	{
	public:
		int solverIterations() const;
		int numPoints() const;
		int numConnectors() const;
		int numBodies() const;
		int matrixSize() const;
	};

	class StatsWorldView
	{
	public:
		int getMetric(int) const;
		int maxBucketSize() const;
		int numHashNodes() const;
		int numLinkCalls() const;
		int numContacts() const;
		int numPrimitives() const;
		float environmentSpeed() const;
	};

	struct StatsMetricSrc
	{
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual int metric(int);
	};

#define F(T, off) (*(T*)((char*)this + off))

	double StatsWorkspaceView::joinTime() const
	{
		return F(double, 0x420);
	}

	double StatsWorkspaceView::xmlTime() const
	{
		return F(double, 0x418);
	}

	double StatsWorkspaceView::syncHttpTime() const
	{
		return F(double, 0x410);
	}

	double StatsWorkspaceView::fileTimeTotal() const
	{
		return F(double, 0x420) + F(double, 0x418) + F(double, 0x410);
	}

	double StatsRunView::physicsCPU() const
	{
		return 1.0f / F(float, 0x1c0) * F(double, 0x1c8) * 100.0;
	}

	double StatsRunView::renderCPU() const
	{
		return 1.0f / F(float, 0x1c0) * F(double, 0x1d0) * 100.0;
	}

	double StatsRunView::uiCPU() const
	{
		return 1.0f / F(float, 0x1c0) * F(double, 0x1d8) * 100.0;
	}

	int StatsWorldView::numPrimitives() const
	{
		return F(int, 0xb0);
	}

	float StatsWorldView::environmentSpeed() const
	{
		return F(float, 0x80);
	}

	int StatsWorldView::numLinkCalls() const
	{
		return F(int, 0xec);
	}

	int StatsWorldView::numContacts() const
	{
		return F(int, 0xe8);
	}

	int StatsKernelView::numPoints() const
	{
		return *(int*)(*(char**)((char*)this + 0x10) + 0x1c);
	}

	int StatsKernelView::numConnectors() const
	{
		return *(int*)(*(char**)((char*)this + 0x10) + 0x28);
	}

	int StatsKernelView::numBodies() const
	{
		return *(int*)(*(char**)((char*)this + 0x10) + 4);
	}

	int StatsKernelView::matrixSize() const
	{
		char* k = *(char**)((char*)this + 0x10);
		return (int)((char*)(*(int*)(k + 0x28)) + *(int*)(k + 4) * 6);
	}

	int StatsWorldView::numHashNodes() const
	{
		char* h = **(char***)((char*)this + 0x84);
		return *(int*)(h + 0x78);
	}

	int StatsWorldView::maxBucketSize() const
	{
		char* h = **(char***)((char*)this + 0x84);
		return *(int*)(h + 0x7c);
	}

	int StatsKernelView::solverIterations() const
	{
		char* k = *(char**)((char*)this + 0x10);
		int n = *(int*)(k + 0x28) + *(int*)(k + 4) * 6 + 4;
		return (int)sqrt(sqrt((double)n)) + 1;
	}

	int StatsWorldView::getMetric(int i) const
	{
		StatsMetricSrc* m = *(StatsMetricSrc**)((char*)this + 0x88);
		return m->metric(i);
	}
}
#pragma float_control(pop)
