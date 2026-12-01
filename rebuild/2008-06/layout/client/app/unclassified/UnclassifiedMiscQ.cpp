// 2008-06 native RBX::CleanStage recovery, addresses 0064a420 / 0064a460 / 0064a510 (inactive draft).
// Statement order from the byte-exact analogs src/2008-06/0064a420.cpp, 0064a460.cpp, 0064a510.cpp.
// The 2008 bodies have no rbx_static_cast assertion, so the downstream stage is reached with a plain
// static_cast<IWorldStage*> rather than the donor IWorldStage::getDownstreamWS() inline.
#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"
#include "v8world/Joints2008.h"

namespace RBX
{
	// 0064a420
	void CleanStage::sub_0064a420(Joint* j, Primitive* nulling)
	{
		if (j->downstreamOfStage(this))
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
	}

	// 0064a460
	void CleanStage::sub_0064a460(Joint* j, Primitive* p)
	{
		if (j->getPrimitive(0) && j->getPrimitive(1) && j->getPrimitive(0) != j->getPrimitive(1))
		{
			if (!j->downstreamOfStage(this))
				static_cast<IWorldStage*>(getDownstream())->onEdgeAdded(j);
		}
		else
		{
			if (j->downstreamOfStage(this))
				static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(j);
		}
	}

	// 0064a510
	void CleanStage::sub_0064a510(Edge* e)
	{
		if (e->downstreamOfStage(this))
			static_cast<IWorldStage*>(getDownstream())->onEdgeRemoving(e);
		e->removeFromPipeline(this);
	}
}

// INFERRED: all type layouts are local; the originals are not in the headers.
struct Local_00607f90_Vec3 {
    float x, y, z;
};

struct Local_00607f90_Geom {
    char pad[0x10];
    Local_00607f90_Vec3* vertices;
};

struct Local_00607f90_Obj {
    char pad[0x9c];
    Local_00607f90_Geom* geometry;
    void* data;
};

struct Local_00607f90_Contact {
    char pad0[8];
    int type;
    Local_00607f90_Vec3* first;
    Local_00607f90_Vec3* second;
    char pad1[0x10];
    int secondIndex;
    int firstIndex;
};

struct Local_00607f90_Self {
    char pad[0x0c];
    Local_00607f90_Obj* objects[2];
};

extern int g_0084aec8[][4];

extern "C" Local_00607f90_Contact* __fastcall fn_00607cc0(Local_00607f90_Self* self, int unusedEdx,
                                                          void* a, void* b, int type, int c, int d);

extern "C" Local_00607f90_Contact* __fastcall fn_00607f90(Local_00607f90_Self* self, int unusedEdx,
                                                          int firstObject, int secondObject,
                                                          int firstIndex, int faceIndex, int secondIndex)
{
    Local_00607f90_Obj* secondObjectPtr = self->objects[secondObject];
    Local_00607f90_Obj* firstObjectPtr = self->objects[firstObject];
    void* secondData = secondObjectPtr->data;
    void* firstData = firstObjectPtr->data;
    Local_00607f90_Contact* result = fn_00607cc0(self, 0, firstData, secondData, 4, firstIndex, secondIndex);

    int offset = g_0084aec8[secondIndex][0] * 3;
    Local_00607f90_Vec3* second = reinterpret_cast<Local_00607f90_Vec3*>(
        reinterpret_cast<float*>(self->objects[secondObject]->geometry->vertices) + offset);
    Local_00607f90_Vec3* first = self->objects[firstObject]->geometry->vertices
                               + g_0084aec8[faceIndex][firstIndex];

    result->secondIndex = secondIndex;
    result->firstIndex = firstIndex;
    result->first = first;
    result->second = second;
    result->type = 4;
    return result;
}

extern "C" char g_00944328[];   // INFERRED: unnamed global at 0x00944328 in the original
// INFERRED: the disassembly pushes four stack args and the caller pops them (add esp, 0x10), so the helper is plain cdecl here.
extern "C" void __cdecl fn_0055cfa0(int a1, int a2, int a3, int a4);

// INFERRED: signature (a, b, c), cdecl
extern "C" void __cdecl fn_0055d670(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_0055cfa0(a, b, c, *(int*)&zero);
        return;
    }
    // INFERRED: ((int)&g_00944328) is an address in the original, written as a plain immediate.
    *(int*)b = ((int)&g_00944328);
}

// INFERRED: the target looks like a bound-functor invoker. The argument is a
// pointer to a record whose first field is a call function pointer, whose
// +8 field is a polymorphic helper object, and whose +0x10 field is inline
// data. The call function takes (a1, a2, 32-byte struct by value).

struct FunctorHelper;
typedef void (*HelperOp)(void* src, void* dst, int op);

struct FunctorHelperVtbl {
    HelperOp op;
};

struct FunctorHelper {
    FunctorHelperVtbl* vt;
};

struct BoundArg {
    FunctorHelper* helper;
    int pad4;
    char rest[24];
};

struct BoundFunctor {
    void (*call)(int a1, int a2, BoundArg arg);
    int pad4;
    FunctorHelper* helper;
    int padC;
    char data[16];
};

extern "C" void fn_0055edd0(BoundFunctor** self, int a1, int a2)
{
    BoundFunctor* f = *self;
    BoundArg arg;
    arg.helper = 0;
    if (f->helper) {
        arg.helper = f->helper;
        f->helper->vt->op(f->data, arg.rest, 0);
    }
    f->call(a1, a2, arg);
}

#include <typeinfo>
#include <new>

// INFERRED: heap-stored functor of size 0x28 (boost::function-style manager)
struct ManagerVT {
    void (__cdecl *fn)(void* a, void* b, int op);
};

struct StoredFunctor {
    char pad0[8];
    ManagerVT* mgr;      // +8
    char pad1[8];
    char inner[0x18];    // +0x10 embedded sub-functor storage
};

extern "C" void* fn_006a0920(int size);
extern "C" int fn_0055f6a0(void* dst, void* src);

void __cdecl manage(void const* const* in, void** out, int op)
{
    if (op == 0) {
        void* src = (void*)*in;
        void* p = fn_006a0920(0x28);
        fn_0055f6a0(p, src);
        *out = p;
        return;
    }
    if (op == 1) {
        StoredFunctor* f = (StoredFunctor*)*out;
        if (f->mgr) {
            void (__cdecl *d)(void*, void*, int) = f->mgr->fn;
            void* inner = f->inner;
            if (d)
                d(inner, inner, 1);
            f->mgr = 0;
        }
        ::operator delete(f);
        *out = 0;
        return;
    }
    // INFERRED: type query; original compares against type_info at 0x944430
    if (*(const std::type_info*)*out == typeid(StoredFunctor)) {
        *out = (void*)*in;
    } else {
        *out = 0;
    }
}

extern "C" char g_00944430[];   // INFERRED: unnamed global at 0x00944430 in the original
// INFERRED: signature of boost-style functor manager (a, b, op); callee is manage(const void* const*, void**, int)
extern "C" void __cdecl fn_00560f00(int, int, int, int);

extern "C" void __cdecl fn_005613b0(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_00560f00(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = ((int)&g_00944430);
}

#include <string>

// INFERRED: layout from disassembly (string at 0, int at 0x1c).
struct ContentId {
    std::string id;
    int type;
};

struct CachedContent {
    int pad0;
    int pad1;
    std::string data; // +8
};

struct ContentProvider;

extern "C" CachedContent* __fastcall fn_00561980(ContentProvider* self, int unusedEdx, ContentId id, int a, const void* b);
extern "C" bool __fastcall fn_0055bb50(const ContentId* self, int unusedEdx);
extern "C" bool __fastcall fn_0055f7b0(ContentProvider* self, int unusedEdx, const char* url);
extern "C" bool __fastcall fn_00560200(ContentProvider* self, int unusedEdx, CachedContent* c);

extern "C" void __fastcall fn_00562670(ContentProvider* self, int unusedEdx, const ContentId* id, int* result, std::string* out)
{
    CachedContent* c = fn_00561980(self, 0, *id, 1, 0);
    if (!c) {
        if (fn_0055bb50(id, 0) && !fn_0055f7b0(self, 0, id->id.c_str())) {
            *result = 0;
            return;
        }
        *result = 2;
        return;
    }
    if (!fn_00560200(self, 0, c)) {
        *result = 2;
        return;
    }
    *out = c->data;
    *result = 1;
}

// 00561320: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/AppUnit55CContentTemplates.cpp"

// INFERRED: 00561320 is a 5-byte jump to std::_Tree<class std::_Tmap_traits<class RBX::ContentId,struct RBX::ContentProvider::CachedContent,struct std::less<class RBX::ContentId>,class std::allocator<struct std::pair<class RBX::ContentId const ,struct RBX::ContentProvider::CachedContent> >,0> >::~_Tree<class std::_Tmap_traits<class RBX::ContentId,struct RBX::ContentProvider::CachedContent,struct std::less<class RBX::ContentId>,class std::allocator<struct std::pair<class RBX::ContentId const ,struct RBX::ContentProvider::CachedContent> >,0> >: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00561320 : std::_Tree<class std::_Tmap_traits<class RBX::ContentId,struct RBX::ContentProvider::CachedContent,struct std::less<class RBX::ContentId>,class std::allocator<struct std::pair<class RBX::ContentId const ,struct RBX::ContentProvider::CachedContent> >,0> > { ~Thunk_00561320(); };
Thunk_00561320::~Thunk_00561320() {}

// INFERRED: tail-call thunk; loads member at this+0x2e4 into ecx and jumps to 0x5e9520 (thiscall on that member).
extern "C" void __fastcall fn_005e9520(void* member, int unusedEdx);

struct Fn005a0e30Self {
    char pad[0x2e4];
    void* member;
};

extern "C" void __fastcall fn_005a0e30(Fn005a0e30Self* self, int unusedEdx)
{
    fn_005e9520(self->member, 0);
}
