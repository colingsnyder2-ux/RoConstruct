// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
