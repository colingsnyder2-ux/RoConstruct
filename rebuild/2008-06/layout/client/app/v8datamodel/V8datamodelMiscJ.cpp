// 0060b7d0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sGlobalSettings>();

// 0060b840: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/JointInstance.h"

template void RBX::Name::callDoDeclare<RBX::sGlue>();

// 0060b8b0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)

template void RBX::Name::callDoDeclare<RBX::sGlue>();

// 004528d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/Feature.h"
#include "v8tree/Instance.h"

namespace RBX {

template boost::shared_ptr<Hole> Creatable<Instance>::create<Hole>();

}

// 0040de10 ??$create@VHole@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VHole@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "util/Object.h"

template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();

// 004528d0 ??$create@VHole@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VHole@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();

// 00580040 ?create@Creator@?$FactoryProduct@VMotorFeature@RBX@@VFeature@2@$1?sMotorFeature@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@: explicit template instantiation (template_instances.py, byte-proved standalone)

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature>::Creator::create() const;

#include <boost/shared_ptr.hpp>
#include <boost/enable_shared_from_this.hpp>

// INFERRED: header path for PartInstance (and through it Instance) is a guess
#include "v8datamodel/PartInstance.h"

namespace RBX {

// The generic template RBX::shared_from<Class>(Class*) is already defined by the
// native headers (the previous attempt's redefinition caused C2995).
// INFERRED: explicit instantiation emits the target symbol from the header's template.
template boost::shared_ptr<PartInstance> shared_from<PartInstance>(PartInstance*);

}

#include "v8datamodel/Sky.h"

// INFERRED: the function is the compiler-generated atexit destructor for this
// static, so I define the static. The destructor body deletes a heap pointer
// at offset 0x18 and resets the vtable to the base descriptor's. I did not
// compile this or check the header names.
namespace RBX {
const char* const sSkyRt = "SkyboxRt";
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt("SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
}

extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_00846264[];   // INFERRED: unnamed global at 0x00846264 in the original
extern "C" char g_00846280[];   // INFERRED: unnamed global at 0x00846280 in the original
extern "C" char g_00846288[];   // INFERRED: unnamed global at 0x00846288 in the original
extern "C" char g_00846294[];   // INFERRED: unnamed global at 0x00846294 in the original
extern "C" char g_008462ac[];   // INFERRED: unnamed global at 0x008462ac in the original
extern "C" char g_008462b8[];   // INFERRED: unnamed global at 0x008462b8 in the original
extern "C" char g_008462c8[];   // INFERRED: unnamed global at 0x008462c8 in the original
extern "C" char g_008462d4[];   // INFERRED: unnamed global at 0x008462d4 in the original
extern "C" char g_008462e4[];   // INFERRED: unnamed global at 0x008462e4 in the original
extern "C" char g_008462f4[];   // INFERRED: unnamed global at 0x008462f4 in the original
extern "C" char g_00846304[];   // INFERRED: unnamed global at 0x00846304 in the original
extern "C" char g_00846314[];   // INFERRED: unnamed global at 0x00846314 in the original
extern "C" char g_00846324[];   // INFERRED: unnamed global at 0x00846324 in the original
extern "C" char g_00846334[];   // INFERRED: unnamed global at 0x00846334 in the original
extern "C" char g_0084633c[];   // INFERRED: unnamed global at 0x0084633c in the original
extern "C" char g_00846344[];   // INFERRED: unnamed global at 0x00846344 in the original
extern "C" char g_00846354[];   // INFERRED: unnamed global at 0x00846354 in the original
extern "C" char g_00849e6c[];   // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown; modeled as raw dword array with the analog's structure.
extern "C" int __stdcall fn_0062bc80(int a1);
extern "C" unsigned int __cdecl fn_005c38f0();

struct Local_0062c660
{
    unsigned int data[257];
    ~Local_0062c660();
};

struct Local_0062c660_Cleanup
{
    Local_0062c660* object;
    Local_0062c660_Cleanup(Local_0062c660* p, int initialize);
    ~Local_0062c660_Cleanup();
};

inline Local_0062c660_Cleanup::Local_0062c660_Cleanup(Local_0062c660* p, int initialize) : object(p)
{
    volatile int state = 0;
    if (initialize)
    {
        p->data[0x134 / 4] = ((int)&g_00849e6c);
        p->data[0x400 / 4] = ((int)&g_00846144);
    }
    fn_0062bc80(0);
}

inline Local_0062c660_Cleanup::~Local_0062c660_Cleanup()
{
    if (object)
        object->~Local_0062c660();
}

extern "C" Local_0062c660* __fastcall fn_0062c660(Local_0062c660* self, int unusedEdx, int initialize)
{
    Local_0062c660_Cleanup cleanup(self, initialize);
    self->data[0x1c / 4] = fn_005c38f0();
    self->data[0] = ((int)&g_00846354);
    self->data[0x10 / 4] = ((int)&g_00846344);
    self->data[0x14 / 4] = ((int)&g_0084633c);
    self->data[0x20 / 4] = ((int)&g_00846334);
    self->data[0x24 / 4] = ((int)&g_00846324);
    self->data[0x44 / 4] = ((int)&g_00846314);
    self->data[0x64 / 4] = ((int)&g_00846304);
    self->data[0x84 / 4] = ((int)&g_008462f4);
    self->data[0xa4 / 4] = ((int)&g_008462e4);
    self->data[0xc4 / 4] = ((int)&g_008462d4);
    self->data[0x130 / 4] = ((int)&g_008462c8);
    self->data[0x1a0 / 4] = ((int)&g_008462b8);
    self->data[0x1c0 / 4] = ((int)&g_008462ac);
    self->data[0x1cc / 4] = ((int)&g_00846294);

    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[1]) = ((int)&g_00846288);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[2]) = ((int)&g_00846280);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[3]) = ((int)&g_00846264);

    int offset = ((int*)self->data[0x134 / 4])[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)self->data[0x134 / 4])[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)self->data[0x134 / 4])[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    cleanup.object = 0;
    return self;
}
