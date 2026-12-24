// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8xml/XmlElement.h"
#include "tool/ModelTools.h"
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "reflection/reflection.h"
#include "reflection/Metadata.h"
#include "LuaBridge2008/LuaBridge2008.h"
#include "script/ThreadRef.h"
#include "reflection/signal.h"
#include <boost/signals/connection.hpp>
#include "v8datamodel/Workspace.h"
#include "util/Name.h"

const RBX::Name& name_xsinil = RBX::Name::declare("xsi:nil", 3); // 007f3800
const RBX::Name& tag_X = RBX::Name::declare("X", 23);            // 007f3980
const RBX::Name& tag_Y = RBX::Name::declare("Y", 24);            // 007f39a0
const RBX::Name& tag_Z = RBX::Name::declare("Z", 25);            // 007f39c0
const RBX::Name& tag_R00 = RBX::Name::declare("R00", 26);        // 007f39e0
const RBX::Name& tag_R01 = RBX::Name::declare("R01", 27);        // 007f3a00
const RBX::Name& tag_R02 = RBX::Name::declare("R02", 28);        // 007f3a20
const RBX::Name& tag_R10 = RBX::Name::declare("R10", 29);        // 007f3a40
const RBX::Name& tag_R11 = RBX::Name::declare("R11", 30);        // 007f3a60
const RBX::Name& tag_R12 = RBX::Name::declare("R12", 31);        // 007f3a80
const RBX::Name& tag_R20 = RBX::Name::declare("R20", 32);        // 007f3aa0
const RBX::Name& tag_R21 = RBX::Name::declare("R21", 33);        // 007f3ac0
const RBX::Name& tag_R22 = RBX::Name::declare("R22", 34);        // 007f3ae0
const RBX::Name& tag_R = RBX::Name::declare("R", 35);            // 007f3b00
const RBX::Name& tag_G = RBX::Name::declare("G", 36);            // 007f3b20
const RBX::Name& tag_B = RBX::Name::declare("B", 37);            // 007f3b40
const RBX::Name& tag_hash = RBX::Name::declare("hash", 45);      // 007f3be0
const RBX::Name& tag_null = RBX::Name::declare("null",
    1); // 007f3c00 (exe: one-arg call 0x554290 on the existing "null" Name; INFERRED: declare of the same name/index so init order across TUs cannot miss it)
const RBX::Name& tag_mimeType = RBX::Name::declare("mimeType", 48); // 007f3c20

namespace RBX
{
	namespace Network
	{
		char sPeer[] = "NetworkPeer";
	}
}

namespace RBX
{
	char sAnchorTool[] = "Anchor";
	char sLockTool[] = "Lock";
}

class Marshaller;
Marshaller* acquireMarshaller();
extern Marshaller* htmlMarshaller;

void nativeRegisterNames3()
{
	htmlMarshaller = acquireMarshaller();
}

namespace RBX
{
	char sGameSettings[] = "GameSettings";

	namespace Stats
	{
		extern char sStatsItem[];
	}

	namespace Soundscape
	{
		char sSoundChannel[] = "Sound";
		char sSoundService[] = "SoundService";
	}
}

// INFERRED: global-scope bool written by the crash-reporter settings code (InitializeSettings2008.cpp) and read once by
// CrashReporter; no initializer in the exe, so it is zero-initialized (bss).
bool silentCrashReport;

namespace RBX
{
	char sPart[] = "Part";                       // 0094a240
	char sContentProvider[] = "ContentProvider"; // 009441cc
	char sBoxSelectCommand[] =
	    "BoxSelect"; // 0095a9b8 (INFERRED: the only "BoxSelect" string in .data, one code reference)

}

namespace RBX
{
	namespace Reflection
	{
		namespace Metadata
		{
			char sClasses[] = "ReflectionMetadataClasses";
			char sItem[] = "ReflectionMetadataItem";
			char sClass[] = "ReflectionMetadataClass";
			char sMember[] = "ReflectionMetadataMember";
			char sProperties[] = "ReflectionMetadataProperties";
			char sFunctions[] = "ReflectionMetadataFunctions";
			char sEvents[] = "ReflectionMetadataEvents";
		}
	}
}

template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClass>();
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sItem>();

namespace RBX
{
	namespace Lua
	{
		template<>
		const char* Bridge<boost::shared_ptr<ThreadRef::Node>, true>::className = "shared_ptr<ThreadRef::Node>";
		template<>
		const char* Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::className = "Object";
		template<>
		const char* Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::className = "RBXScriptSignal";
		template<>
		const char* Bridge<boost::signals::connection, true>::className = "RBXScriptConnection";
	}
}

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C"
{
ClassDescriptor& fn_0049ea10();
ClassDescriptor& fn_0049e9a0();
ClassDescriptor& fn_00585090();

ClassDescriptor& fn_0059c7f0()
{
	static ClassDescriptor d(fn_00585090(), "Part");
	return d;
}

ClassDescriptor& fn_0049eba0()
{
	static ClassDescriptor d(fn_0049ea10(), "NetworkServer");
	return d;
}

ClassDescriptor& fn_0049ec10()
{
	static ClassDescriptor d(fn_0049e9a0(), "GlobalSettings");
	return d;
}

ClassDescriptor& fn_005c3a40()
{
	static ClassDescriptor d(fn_0059c7f0(), "Seat");
	return d;
}

ClassDescriptor& fn_005d2760()
{
	static ClassDescriptor d(fn_0059c7f0(), "SpawnLocation");
	return d;
}

const Name* fn_00406770()
{
	static const Name& n = Name::declare("RenderSettings", -1);
	return &n;
}
}

// The toy object spells this one as a C++ function.
void* func_0042ced0()
{
	static const Name& n = Name::declare("ScriptContext", -1);
	return (void*)&n;
}

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace, void(), 0> desc_zoomToExtents(
	    &Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);
}

namespace RBX
{
	extern const char sGlobalSettings[];
	const char sGlobalSettings[] = "GlobalSettings"; // 0082ef38
	extern const char sGlue[];
	const char sGlue[] = "Glue"; // 0083e050
	extern const char sRotateV[];
	const char sRotateV[] = "RotateV"; // 0083e068
	extern const char sMotor[];
	const char sMotor[] = "Motor"; // 0083e070
	extern const char sJointInstance[];
	const char sJointInstance[] = "JointInstance"; // 0083e030
	extern char sVisit[];
	char sVisit[] = "Visit"; // 0094f6cc

	extern const char sServiceProvider[];
	extern const char sServiceProvider[] = "ServiceProvider"; // 0082f7d8
}

// INFERRED: sAutoJoint has no string of its own: the exe has no AutoJoint RTTI and both names resolve to 0083e030
#pragma comment(linker, "/alternatename:?sAutoJoint@RBX@@3QBDB=?sJointInstance@RBX@@3QBDB")

extern char sStockSound[];
char sStockSound[] = "StockSound"; // 0094d304
extern const float toleranceScale;
const float toleranceScale = 0.03490658504f; // 0083f6d4, 2 degrees in radians

namespace RBX
{
	extern const char sBackpackItem[];
	const char sBackpackItem[] = "BackpackItem"; // 0083a730
	extern const char sHopperBin[];
	const char sHopperBin[] = "HopperBin"; // 0083a740
	extern const char sStarterPackService[];
	const char sStarterPackService[] = "StarterPack"; // 0083a74c
	extern const char sLegacyHopperService[];
	const char sLegacyHopperService[] = "Hopper"; // 0083a758
	extern char sScriptContext[];
	char sScriptContext[] = "ScriptContext"; // 0094c440
}
