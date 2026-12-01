extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_00849d14[];   // INFERRED: unnamed global at 0x00849d14 in the original
extern "C" char g_00849d30[];   // INFERRED: unnamed global at 0x00849d30 in the original
extern "C" char g_00849d38[];   // INFERRED: unnamed global at 0x00849d38 in the original
extern "C" char g_00849d44[];   // INFERRED: unnamed global at 0x00849d44 in the original
extern "C" char g_00849d5c[];   // INFERRED: unnamed global at 0x00849d5c in the original
extern "C" char g_00849d68[];   // INFERRED: unnamed global at 0x00849d68 in the original
extern "C" char g_00849d78[];   // INFERRED: unnamed global at 0x00849d78 in the original
extern "C" char g_00849d84[];   // INFERRED: unnamed global at 0x00849d84 in the original
extern "C" char g_00849d94[];   // INFERRED: unnamed global at 0x00849d94 in the original
extern "C" char g_00849da4[];   // INFERRED: unnamed global at 0x00849da4 in the original
extern "C" char g_00849db4[];   // INFERRED: unnamed global at 0x00849db4 in the original
extern "C" char g_00849dc4[];   // INFERRED: unnamed global at 0x00849dc4 in the original
extern "C" char g_00849dd4[];   // INFERRED: unnamed global at 0x00849dd4 in the original
extern "C" char g_00849de4[];   // INFERRED: unnamed global at 0x00849de4 in the original
extern "C" char g_00849dec[];   // INFERRED: unnamed global at 0x00849dec in the original
extern "C" char g_00849df4[];   // INFERRED: unnamed global at 0x00849df4 in the original
extern "C" char g_00849e04[];   // INFERRED: unnamed global at 0x00849e04 in the original
extern "C" char g_00849e6c[];   // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown; modeled as raw dword array with the analog's structure.
extern "C" int __stdcall fn_0063c650(int a1);
extern "C" unsigned int __cdecl fn_005c3a40();

struct Local_0063d1b0
{
    unsigned int data[257];
    ~Local_0063d1b0();
};

struct Local_0063d1b0_Cleanup
{
    Local_0063d1b0* object;
    Local_0063d1b0_Cleanup(Local_0063d1b0* p, int initialize);
    ~Local_0063d1b0_Cleanup();
};

inline Local_0063d1b0_Cleanup::Local_0063d1b0_Cleanup(Local_0063d1b0* p, int initialize) : object(p)
{
    volatile int state = 0;
    if (initialize)
    {
        p->data[0x134 / 4] = ((int)&g_00849e6c);
        p->data[0x400 / 4] = ((int)&g_00846144);
    }
    fn_0063c650(0);
}

inline Local_0063d1b0_Cleanup::~Local_0063d1b0_Cleanup()
{
    if (object)
        object->~Local_0063d1b0();
}

extern "C" Local_0063d1b0* __fastcall fn_0063d1b0(Local_0063d1b0* self, int unusedEdx, int initialize)
{
    Local_0063d1b0_Cleanup cleanup(self, initialize);
    self->data[0x1c / 4] = fn_005c3a40();
    self->data[0] = ((int)&g_00849e04);
    self->data[0x10 / 4] = ((int)&g_00849df4);
    self->data[0x14 / 4] = ((int)&g_00849dec);
    self->data[0x20 / 4] = ((int)&g_00849de4);
    self->data[0x24 / 4] = ((int)&g_00849dd4);
    self->data[0x44 / 4] = ((int)&g_00849dc4);
    self->data[0x64 / 4] = ((int)&g_00849db4);
    self->data[0x84 / 4] = ((int)&g_00849da4);
    self->data[0xa4 / 4] = ((int)&g_00849d94);
    self->data[0xc4 / 4] = ((int)&g_00849d84);
    self->data[0x130 / 4] = ((int)&g_00849d78);
    self->data[0x1a0 / 4] = ((int)&g_00849d68);
    self->data[0x1c0 / 4] = ((int)&g_00849d5c);
    self->data[0x1cc / 4] = ((int)&g_00849d44);

    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[1]) = ((int)&g_00849d38);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[2]) = ((int)&g_00849d30);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[3]) = ((int)&g_00849d14);

    int offset = ((int*)self->data[0x134 / 4])[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)self->data[0x134 / 4])[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)self->data[0x134 / 4])[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    cleanup.object = 0;
    return self;
}

// 00567f10: explicit instantiation of the class the body at 00567f10 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include <vector>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Selection.h"
#include "v8tree/Instance.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Selection,class boost::shared_ptr<class std::vector<class boost::shared_ptr<class RBX::Instance>,class std::allocator<class boost::shared_ptr<class RBX::Instance> > > const > __cdecl(void),0>;

extern "C" char g_00846144[];   // INFERRED: unnamed global at 0x00846144 in the original
extern "C" char g_0083be90[];   // INFERRED: unnamed global at 0x0083be90 in the original
extern "C" char g_0083beac[];   // INFERRED: unnamed global at 0x0083beac in the original
extern "C" char g_0083beb4[];   // INFERRED: unnamed global at 0x0083beb4 in the original
extern "C" char g_0083bec0[];   // INFERRED: unnamed global at 0x0083bec0 in the original
extern "C" char g_0083bed8[];   // INFERRED: unnamed global at 0x0083bed8 in the original
extern "C" char g_0083bee4[];   // INFERRED: unnamed global at 0x0083bee4 in the original
extern "C" char g_0083bef4[];   // INFERRED: unnamed global at 0x0083bef4 in the original
extern "C" char g_0083bf00[];   // INFERRED: unnamed global at 0x0083bf00 in the original
extern "C" char g_0083bf10[];   // INFERRED: unnamed global at 0x0083bf10 in the original
extern "C" char g_0083bf20[];   // INFERRED: unnamed global at 0x0083bf20 in the original
extern "C" char g_0083bf30[];   // INFERRED: unnamed global at 0x0083bf30 in the original
extern "C" char g_0083bf40[];   // INFERRED: unnamed global at 0x0083bf40 in the original
extern "C" char g_0083bf50[];   // INFERRED: unnamed global at 0x0083bf50 in the original
extern "C" char g_0083bf60[];   // INFERRED: unnamed global at 0x0083bf60 in the original
extern "C" char g_0083bf68[];   // INFERRED: unnamed global at 0x0083bf68 in the original
extern "C" char g_0083bf70[];   // INFERRED: unnamed global at 0x0083bf70 in the original
extern "C" char g_0083bf7c[];   // INFERRED: unnamed global at 0x0083bf7c in the original
extern "C" char g_00849e6c[];   // INFERRED: unnamed global at 0x00849e6c in the original
// INFERRED: class layout unknown; modeled as raw dword array with the analog's structure.
extern "C" int __stdcall fn_005d1fa0(int a1);
extern "C" unsigned int __cdecl fn_005d2760();

struct Local_005d31b0
{
    unsigned int data[257];
    ~Local_005d31b0();
};

struct Local_005d31b0_Cleanup
{
    Local_005d31b0* object;
    Local_005d31b0_Cleanup(Local_005d31b0* p, int initialize);
    ~Local_005d31b0_Cleanup();
};

inline Local_005d31b0_Cleanup::Local_005d31b0_Cleanup(Local_005d31b0* p, int initialize) : object(p)
{
    volatile int state = 0;
    if (initialize)
    {
        p->data[0x134 / 4] = ((int)&g_00849e6c);
        p->data[0x400 / 4] = ((int)&g_00846144);
    }
    fn_005d1fa0(0);
}

inline Local_005d31b0_Cleanup::~Local_005d31b0_Cleanup()
{
    if (object)
        object->~Local_005d31b0();
}

extern "C" Local_005d31b0* __fastcall fn_005d31b0(Local_005d31b0* self, int unusedEdx, int initialize)
{
    Local_005d31b0_Cleanup cleanup(self, initialize);
    self->data[0x1c / 4] = fn_005d2760();
    self->data[0] = ((int)&g_0083bf7c);
    self->data[0x10 / 4] = ((int)&g_0083bf70);
    self->data[0x14 / 4] = ((int)&g_0083bf68);
    self->data[0x20 / 4] = ((int)&g_0083bf60);
    self->data[0x24 / 4] = ((int)&g_0083bf50);
    self->data[0x44 / 4] = ((int)&g_0083bf40);
    self->data[0x64 / 4] = ((int)&g_0083bf30);
    self->data[0x84 / 4] = ((int)&g_0083bf20);
    self->data[0xa4 / 4] = ((int)&g_0083bf10);
    self->data[0xc4 / 4] = ((int)&g_0083bf00);
    self->data[0x130 / 4] = ((int)&g_0083bef4);
    self->data[0x1a0 / 4] = ((int)&g_0083bee4);
    self->data[0x1c0 / 4] = ((int)&g_0083bed8);
    self->data[0x1cc / 4] = ((int)&g_0083bec0);

    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[1]) = ((int)&g_0083beb4);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[2]) = ((int)&g_0083beac);
    *(unsigned int*)((char*)self + 0x134 + ((int*)self->data[0x134 / 4])[3]) = ((int)&g_0083be90);

    int offset = ((int*)self->data[0x134 / 4])[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;
    offset = ((int*)self->data[0x134 / 4])[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;
    offset = ((int*)self->data[0x134 / 4])[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    cleanup.object = 0;
    return self;
}

// 0048f2a0 ?create@Creator@?$FactoryProduct@VSpawnerService@RBX@@VInstance@2@$1?sSpawnerService@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VOb: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/SpawnerService.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpawnerService, RBX::Instance, RBX::sSpawnerService>::Creator::create() const;

extern "C" char g_0097b11c[];
// INFERRED: Local_005ee860 stands in for the unnamed owner class; member at +0x1c is an object with a vtable whose slot 3 (+0xc) is the setter.
struct Local_005ee860_Setter {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void set(const void* object, const int* value);
};

struct Local_005ee860 {
    unsigned char pad[0x1c];
    Local_005ee860_Setter* access;
};

// INFERRED: fn_005ed300 is a true __thiscall member (ecx only, no edx setup in caller).
struct Local_005ee860_Table {
    bool fn_005ed300(const void* name, int* out);
};

extern "C" void __cdecl fn_00557330(void (__cdecl*)(), long*);
extern "C" void __cdecl fn_005ed620();
extern "C" Local_005ee860_Table* __cdecl fn_005ed5c0();

extern "C" bool __fastcall fn_005ee860(Local_005ee860* self, int unusedEdx, const void* object, const void* name)
{
    int value;
    fn_00557330(fn_005ed620, reinterpret_cast<long*>(g_0097b11c));
    Local_005ee860_Table* table = fn_005ed5c0();
    if (table->fn_005ed300(name, &value)) {
        self->access->set(object, &value);
        return true;
    }
    return false;
}

#include "v8datamodel/Sky.h"

// INFERRED: This definition generates the dynamic atexit destructor.
// Relocation targets remain unverified.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);
