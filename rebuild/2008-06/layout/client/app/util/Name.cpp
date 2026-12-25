// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PhysicsService.h"
#include "stats/Stats.h"
#include "reflection/Metadata.h"
#include "CRenderSettings.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Lighting2008.h"
#include "util/Name.h"

namespace boost
{
	class mutex;
}

boost::mutex& moo2();

namespace RBX
{
	namespace RenderBase
	{
		// INFERRED: free function 00553f90 (AggregateChunk) used by 007f2bd0.
		int AggregateChunk(const char* name, int size);
	}
}

// dnr: func_007f2bd0 dropped: the n62 Name object has no such body and RenderBase::AggregateChunk is not linked

namespace RBX
{
	const char sPhysicsService[] = "PhysicsService"; // 0083f858

	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventAdded(
	    "AssemblyAdded", "part");
	Reflection::SignalDesc<PhysicsService, void(boost::shared_ptr<Instance>)> PhysicsService::eventRemoved(
	    "AssemblyRemoved", "part");

	PhysicsService::~PhysicsService() {}

	void PhysicsService::onAdded(PartInstance* part)
	{
		eventAdded.fire(this, shared_from(part));
		// The named result keeps the original 0x18-byte frame (a discarded insert result uses 0x10).
		std::pair<std::set<PartInstance*>::iterator, bool> result = parts.insert(part);
	}

	void PhysicsService::onRemoved(PartInstance* part)
	{
		parts.erase(part);
		eventRemoved.fire(this, shared_from(part));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOn event)
	{
		onAdded(PartInstance::fromPrimitive(event.primitive));
	}

	void PhysicsService::onEvent(const World* source, AssemblyPhysicsOff event)
	{
		onRemoved(PartInstance::fromPrimitive(event.primitive));
	}

	// ServiceProvider find/create support (unsplit from PhysicsServiceFind/Allocation; pattern adapted)

	template<>
	PhysicsService* ServiceProvider::find<PhysicsService>()
	    const; // dnr: defined in PhysicsServiceFind.cpp (LNK4006 dup cut)

	template boost::shared_ptr<PhysicsService> Creatable<Instance>::create<PhysicsService>();
}

// INFERRED: the callee at 0x00401a00 is unnamed, so it is declared with the fn_ convention.
extern "C" void fn_00401a00();

namespace RBX
{
	// INFERRED: sRunService is declared as `extern char* sRunService`, matching the mangled template argument.
	extern char* sRunService;

	// INFERRED: Name::callDoDeclare is assumed to be declared in the header as a private static template member.
	// inline = select-any COMDAT; the strong explicit specialization was the dup-row loser
	template<>
	inline void Name::callDoDeclare<&sRunService>()
	{
		fn_00401a00();
	}

}

// intentionally outside of the RBX namespace
boost::once_flag flag = BOOST_ONCE_INIT;

void initMoo()
{
	moo2();
}

static const RBX::Name* nullName;

static void initNullName()
{
	nullName = &RBX::Name::declare("", 0);
}

namespace RBX
{
	// seems to be inlined
	boost::mutex& Name::mutex()
	{
		boost::call_once(initMoo, flag);
		return moo2();
	}

	std::map<int, Name*>& Name::dictionary()
	{
		static std::map<int, Name*> d;
		return d;
	}

	std::map<std::string, Name*>& Name::
	    namMap() // owner 12-13 option A: header returns the base (?namMap@Name@RBX@@CAAAV?$map@...)
	{
		static NamMap n;
		return n;
	}

	const Name& Name::getNullName()
	{
		static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
		boost::call_once(initNullName, nullNameFlag);
		return *nullName;
	}

	const Name& Name::declare(const char* sName, int dictionaryIndex)
	{
		if (!sName)
		{
			return getNullName();
		}

		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(std::string(sName));
		if (iter != namMap().end())
		{
			if (dictionaryIndex != -1)
			{
				iter->second->dictionaryIndex = dictionaryIndex;
				dictionary()[dictionaryIndex] = iter->second;
			}
			return *iter->second;
		}
		else
		{
			Name* name = new Name(sName, dictionaryIndex);
			namMap()[sName] = name;
			dictionary()[dictionaryIndex] = name;
			return *name;
		}
	}

	const Name& Name::lookup(const std::string& sName)
	{
		;
		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(sName);
		if (iter != namMap().end())
		{
			return *iter->second;
		}
		else
		{
			return getNullName();
		}
	}

	const Name& Name::lookup(const char* sName)
	{
		if (!sName)
		{
			return getNullName();
		}

		return lookup(std::string(sName));
	}

	template Stats::StatsService* ServiceProvider::find<Stats::StatsService>() const;
	template Stats::StatsService* ServiceProvider::create<Stats::StatsService>() const;
}

template boost::shared_ptr<RBX::Stats::Item> boost::shared_dynamic_cast<RBX::Stats::Item, RBX::Instance>(
    const boost::shared_ptr<RBX::Instance>&);

namespace RBX
{
	extern const char sDataModel[] = "DataModel";

	template<>
	const Name& NonFactoryProduct<Instance, Reflection::Metadata::sItem>::getClassName() const
	{
		return Name::declare<Reflection::Metadata::sItem>();
	}

	namespace Reflection
	{
		namespace Metadata
		{
			Item::Item() : unknown_130(true), unknown_131(false), unknown_132(false) {}
		}
	}

}

// INFERRED: the 2008 client's body looks the enum up through enumDescPtr (+0x20) with Name::lookup(const char*) 00554290
namespace RBX
{
	namespace Reflection
	{
		template<>
		void EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			CRenderSettings::AASamples val;
			if (!element->isXsiNil())
			{
				if (element->isValueType<std::string>())
				{
					std::string text;
					if (element->getValue(text))
					{
						if (static_cast<const EnumDesc<CRenderSettings::AASamples>*>(enumDescPtr)
						        ->convertToValue(Name::lookup(text.c_str()), val))
						{
							setValue(instance, val);
							return;
						}

						if (text.size() == 0)
						{
							if (setIndexValue(instance, 0))
								return;
						}
					}
				}

				int value;
				if (element->getValue(value))
					setValue(instance, (CRenderSettings::AASamples)value);
			}
		}
	}
}

struct Local_00401ab0_Iface
{
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
};

struct Local_00401ab0
{
	unsigned long field00;
	unsigned long field04;
	unsigned long field08;
	unsigned long field0C;
	unsigned long field10;
	unsigned long field14;
	unsigned long field18;
	unsigned long field1C;
	unsigned long field20;
};

extern "C" void __fastcall fn_0046b740(Local_00401ab0* self);
extern "C" void __fastcall fn_0046a9b0(Local_00401ab0* self);
extern Local_00401ab0_Iface* g_0096c268;

extern "C" void __fastcall fn_00401ab0(Local_00401ab0* self, int unusedEdx)
{
	self->field00 = 0x0080AE6C;
	self->field04 = 0x0080AE58;
	self->field08 = 0x0080AE40;
	self->field10 = 0x0080AE24;
	self->field18 = 0x0080AE18;
	self->field1C = 0x0080AE0C;
	self->field20 = 0xC0000001;
	fn_0046b740(self);
	g_0096c268->slot2();
	fn_0046a9b0(self);
}

template class std::_Container_base_aux_alloc_real<std::allocator<RBX::PartInstance*> >;
template class std::_Tree<
    std::_Tset_traits<RBX::PartInstance*, std::less<RBX::PartInstance*>, std::allocator<RBX::PartInstance*>, 0> >;
template class std::allocator<RBX::PartInstance*>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::PartInstance*, std::less<RBX::PartInstance*>,
    std::allocator<RBX::PartInstance*>, 0> >::_Node*>;
template class std::pair<std::_Tree<std::_Tset_traits<RBX::PartInstance*, std::less<RBX::PartInstance*>,
                             std::allocator<RBX::PartInstance*>, 0> >::iterator,
    std::_Tree<std::_Tset_traits<RBX::PartInstance*, std::less<RBX::PartInstance*>, std::allocator<RBX::PartInstance*>,
        0> >::iterator>;
template void RBX::Name::callDoDeclare<RBX::sPhysicsService>();
template class boost::shared_ptr<RBX::Stats::Item>;
template class boost::shared_ptr<RBX::Stats::StatsService>;
template void RBX::Name::callDoDeclare<RBX::sDataModel>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Classes, RBX::Instance,
    RBX::Reflection::Metadata::sClasses>::Creator::create() const;
template class RBX::Reflection::EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>;

// ---- merged from Name_callDoDeclare_sRotate.cpp ----
// INFERRED: sRotate is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX
{
	const char sRotate[] = "Rotate";
}

template void RBX::Name::callDoDeclare<RBX::sRotate>();

// ---- merged from Name_callDoDeclare_sRotateP.cpp ----
// INFERRED: sRotateP is declared in v8datamodel/JointInstance.h and defined nowhere in the native tree; its value is read from the image.
namespace RBX
{
	const char sRotateP[] = "RotateP";
}

template void RBX::Name::callDoDeclare<RBX::sRotateP>();

// Name::callDoDeclare<sX>() tail-jump thunks (5 B) for names registered by their owner class; native util/Name.h.

// 004b2430 ?create@Creator@?$FactoryProduct@VSnap@RBX@@VJointInstance@2@$1?sSnap@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boos: explicit template instantiation

// INFERRED: Instructions match with relocations masked; relocation targets remain unverified.
// removed: prop_SkyRt is initialized by its gated unit.

// 005e1560: explicit instantiation of the class the body at 005e1560 stores the vftable of (RTTI identity)

template void RBX::Name::callDoDeclare<RBX::sAutoJoint>();
template void RBX::Name::callDoDeclare<RBX::sBackpack>();
template void RBX::Name::callDoDeclare<RBX::sBackpack>();
template void RBX::Name::callDoDeclare<RBX::sBackpackItem>();
template void RBX::Name::callDoDeclare<RBX::sCamera>();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClasses>();
template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();
template void RBX::Name::callDoDeclare<RBX::sFeature>();
template void RBX::Name::callDoDeclare<RBX::sFlag>();
template void RBX::Name::callDoDeclare<RBX::sFlagStand>();
template void RBX::Name::callDoDeclare<RBX::sFlagStandService>();
template void RBX::Name::callDoDeclare<RBX::sGameSettings>();
template void RBX::Name::callDoDeclare<RBX::sGlobalSettings>();
template void RBX::Name::callDoDeclare<RBX::sHat>();
template void RBX::Name::callDoDeclare<RBX::sHole>();
template void RBX::Name::callDoDeclare<RBX::sHopperBin>();
template void RBX::Name::callDoDeclare<RBX::sIntValue>();
template void RBX::Name::callDoDeclare<RBX::sJointInstance>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Snap, RBX::JointInstance,
    RBX::sSnap>::Creator::create() const;
template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting, float __cdecl(void), 0>;

// ---- merged from NamMapDtor.cpp ----
namespace RBX
{
	Name::NamMap::~NamMap()
	{
		for (std::map<std::string, Name*>::iterator iter = this->begin(); iter != this->end(); iter++)
		{
			delete iter->second;
		}
	}
}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct String_0041faa0
{
	unsigned char storage[28];
};

typedef int(__thiscall* StringCompare)(const String_0041faa0*, const String_0041faa0&);
extern StringCompare stringCompare;

struct Name
{
	unsigned int value;
	String_0041faa0 text;
	static int isLocal(const Name*);
};

extern const Name& __cdecl getLocalScope();

__forceinline int Name::isLocal(const Name* p)
{
	if (!p || p == &getLocalScope())
		return 1;
	return 0;
}

int __cdecl compareNames(const Name* left, const Name* right)
{
	if (Name::isLocal(left))
		return int(bool((unsigned char)Name::isLocal(right))) - 1;

	if (Name::isLocal(right))
		return int(!bool((unsigned char)Name::isLocal(left)));

	if (left == right)
		return 0;

	return stringCompare(&left->text, right->text);
}

#pragma float_control(pop)
