// =============================================================================
// V8datamodelMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMisc.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

// INFERRED: local stand-ins; layout from the disassembly and the server 100% analog.
struct S;

struct Ref {
    virtual void reserved();
    virtual void dispose();
    virtual void destroy();

    volatile long strong;
    volatile long weak;

    void release()
    {
        if (_InterlockedDecrement(&strong) == 0) {
            dispose();
            if (_InterlockedDecrement(&weak) == 0)
                destroy();
        }
    }
};

struct RefSlot {
    Ref* value;
    RefSlot& operator=(const RefSlot&); // shared_count::operator=
};

struct Pair {
    Ref* value;
    RefSlot owner;
    ~Pair()
    {
        if (owner.value)
            owner.value->release();
    }
};

struct Entry {
    Ref* value;
    RefSlot owner;
};

struct S {
    char padding[0x19c];
    Entry* first;
    Entry* last;

    Ref* existing(); // fn_0045dce0 (thiscall)
};

// C++ linkage on purpose: extern "C" callees are nothrow under /EHsc and the
// original has an EH frame (state 0 while the shared_ptr temp lives).
Pair __cdecl create_ff();                  // Creatable<Instance>::create<ForceField>
void __cdecl setParent(Ref*, S*);          // placeholder, replaced below
namespace boost {
void call_once(void (*)(), long&);
}
extern "C" void fn_0045b820(void);
extern "C" long g_0096de94;
void* __cdecl slot_index_fn();             // fn_0045b2b0
extern "C" void (__cdecl* invalid_parameter_noinfo)();

struct RefAttach : Ref {
    void attach(S*); // Instance::setParent (thiscall)
};

extern "C" Ref* __fastcall fn_0045de20(S* self, int unusedEdx)
{
    Ref* result = self->existing();
    if (!result) {
        Pair p = create_ff();
        result = p.value;
        boost::call_once(fn_0045b820, g_0096de94);
        unsigned index = (unsigned)slot_index_fn();
        if (index >= (unsigned)(self->last - self->first))
            invalid_parameter_noinfo();
        Entry& entry = self->first[index];
        entry.value = p.value;
        entry.owner = p.owner;
        ((RefAttach*)result)->attach(self);
    }
    return result;
}

// INFERRED: no class header is available. The target is a compiler-generated
// `vector deleting destructor'`adjustor{20}' thunk (sub ecx,0x14 ; jmp primary).
// C++ source cannot define it directly. Instead the class layout is modelled so
// that MSVC emits it: JointsService has a 20-byte primary base (vptr + 16 bytes)
// and a polymorphic secondary base at offset 0x14 with a virtual destructor.
// The thunk is emitted along with the vtable, and the constructor below forces
// the vtable to be emitted.

namespace RBX {

// INFERRED: primary base, 20 bytes (vptr + 4 ints)
struct JointsServicePrimaryBase {
    int pad[4];
    virtual ~JointsServicePrimaryBase() {}
};

// INFERRED: secondary base located at offset 20 with a virtual destructor
struct JointsServiceSecondaryBase {
    virtual ~JointsServiceSecondaryBase() {}
};

class JointsService : public JointsServicePrimaryBase, public JointsServiceSecondaryBase {
public:
    JointsService();
    virtual ~JointsService();
    int field;
};

JointsService::JointsService()
    : field(0)
{
}

JointsService::~JointsService()
{
}

} // namespace RBX

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::restore (+ inlined link).
struct Local_004c9930_Node;

struct Local_004c9930_ParentRef {
    unsigned int* r;
    operator Local_004c9930_Node*() const {
        return (Local_004c9930_Node*)(*r & ~1u);
    }
    Local_004c9930_ParentRef& operator=(Local_004c9930_Node* p) {
        *r = (unsigned int)p | (*r & 1u);
        return *this;
    }
};

struct Local_004c9930_Node {
    unsigned int parentcolor_;
    Local_004c9930_Node* left_;
    Local_004c9930_Node* right_;

    Local_004c9930_ParentRef parent() { Local_004c9930_ParentRef p; p.r = &parentcolor_; return p; }
    Local_004c9930_Node*& left() { return left_; }
    Local_004c9930_Node*& right() { return right_; }
};

extern "C" void fn_004c6710(Local_004c9930_Node*& x);
extern "C" void fn_004c6870(Local_004c9930_Node* x, Local_004c9930_ParentRef root);

static inline void link_node(Local_004c9930_Node* x, bool to_right, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
    if (!to_right) {
        position->left() = x;
        if (position == header) {
            header->parent() = x;
            header->right() = x;
        } else if (position == header->left()) {
            header->left() = x;
        }
    } else {
        position->right() = x;
        if (position == header->right()) {
            header->right() = x;
        }
    }
    x->parent() = position;
    x->left() = 0;
    x->right() = 0;
    fn_004c6870(x, header->parent());
}

extern "C" void fn_004c9930(Local_004c9930_Node* x, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
    if (position->left() == 0 || position->left() == header) {
        link_node(x, false, position, header);
    } else {
        fn_004c6710(position);
        link_node(x, true, position, header);
    }
}

#include <typeinfo>

// INFERRED: 8-byte small functor payload, copied by value for op 0 (boost::function-style manager)
struct Functor { int a; int b; };

extern "C" void fn_004e7160(const Functor* in, void* out, int op)
{
    if (op == 3) {
        *(const std::type_info**)out = &typeid(Functor);
    } else if (op == 0) {
        if (out)
            *(Functor*)out = *in;
    } else if (op != 1) {
        const std::type_info** p = (const std::type_info**)out;
        *p = (*(const std::type_info*)*p == typeid(Functor)) ? (const std::type_info*)in : 0;
    }
}

// INFERRED: no native headers were shown, so the minimal class layout below is
// a local reconstruction. The real hierarchy has several interface bases,
// which is where the extra vtable stores at +0x10..+0x170 come from.

namespace RBX {

extern const char* const sGlobalSettings;
extern const char* const sInstance;

namespace Reflection {
    class DescribedBase;
    class ClassDescriptor;
}

class Instance;
class GlobalSettings;

// INFERRED: Instance-level base that holds the class descriptor pointer at +0x1c.
class ServiceProvider {
public:
    virtual ~ServiceProvider() {}
    int pad04[3];
    void* iface10;
    void* iface14;
    int pad18;
    const Reflection::ClassDescriptor* descriptor; // +0x1c
};

template<class T, const char* const* Name>
class NonFactoryProduct : public T {
public:
    NonFactoryProduct();
};

template<class T, const char* const* Name>
class Described {
public:
    static const Reflection::ClassDescriptor& classDescriptor();
};

template<class T, class Base, const char* const* Name>
class DescribedNonCreatable : public NonFactoryProduct<Base, Name> {
public:
    DescribedNonCreatable();
};

// INFERRED: the descriptor stored is Described<Instance,&sInstance>::classDescriptor()
template<class T, class Base, const char* const* Name>
DescribedNonCreatable<T, Base, Name>::DescribedNonCreatable()
    : NonFactoryProduct<Base, Name>()
{
    this->descriptor = &Described<Instance, &sInstance>::classDescriptor();
}

// explicit instantiation of the target constructor
template class DescribedNonCreatable<GlobalSettings, ServiceProvider, &sGlobalSettings>;

} // namespace RBX

// INFERRED: no class headers were available, so the object is accessed by raw offsets
// and the callees are declared as fn_ externs.

struct Adorn;

struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a); // vtable slot 3
};

extern "C" void* __fastcall fn_004b34c0(void* self, int unusedEdx);                 // ServiceProvider::find<JointsService>
extern "C" void  __fastcall fn_005dd360(void* self, int unusedEdx, Adorn* a);       // IRenderableBucket::render3dAdornItems
extern "C" int   __fastcall fn_00578c20(void* self, int unusedEdx, int a1);
extern "C" int   __fastcall fn_00608890(void* self, int unusedEdx, int a1);
extern "C" void  __cdecl    fn_00507d20(void* p);                                   // G3D::System::alignedFree

extern bool g_flag_00974e61; // INFERRED: global flags
extern bool g_flag_00974e62;

// INFERRED: G3D-array-like local with a destructor that frees its buffer
struct LocalArray {
    void* data;
    int   size;
    int   alloc;
    bool  b0;
    bool  b1;
    LocalArray() : data(0), size(0), alloc(0), b0(false), b1(true) {}
    ~LocalArray() { fn_00507d20(data); }
};

struct RenderSelf;

extern "C" void __fastcall fn_0057a6c0(RenderSelf* self, int unusedEdx, Adorn* adorn)
{
    char* base = reinterpret_cast<char*>(self);
    if (*(bool*)(base + 0x259)) {
        ++*(int*)(base + 0x250);
        if (adorn) {
            char* p204 = *(char**)(base + 0x204);
            IAdornSink* sink = (IAdornSink*)(p204 + 0x1a0);
            sink->render(adorn);

            void* joints = fn_004b34c0(self, 0);
            if (joints)
                fn_005dd360((char*)joints + 0x138, 0, adorn);

            if (!*(bool*)(base + 0x230)) {
                char* o = *(char**)(*(char**)(base + 0x204) + 0x3b0);
                IAdornSink* s2 = (IAdornSink*)(o + 4);
                s2->render(adorn);
            }

            if (g_flag_00974e61 && g_flag_00974e62) {
                LocalArray arr;
                fn_00578c20(self, 0, (int)&arr);
                fn_00608890(&arr, 0, (int)adorn);
            }
        }
    }
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_009463a4[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

struct Holder
{
    virtual ~Holder();
    virtual const void *type() const;
};

// INFERRED: stands in for boost::bad_any_cast (derived from std::bad_cast)
struct BadCast
{
    unsigned long storage[3];
    BadCast();
    ~BadCast();
};

inline BadCast::BadCast()
{
    construct_bad_cast(this, "bad cast");
    storage[0] = reinterpret_cast<unsigned long>(g_0080ba2c);
}

extern "C" void *__cdecl fn_0059a880(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_009463a4)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: the two MSVCR90 imports are called through function-pointer slots
// (0x802878 = type_info::operator==, 0x802864 = std::bad_cast ctor), as in the analog.
extern void (__thiscall *construct_bad_cast)(void *, const char *);
extern bool (__thiscall *type_info_equal)(const void *, const void *);

// INFERRED: the constants in the disassembly are relocated data addresses, so they are
// declared as extern symbols instead of literal integers.
// 0x929614: type_info of the empty any placeholder
extern "C" char g_00929614[];
// 0x92bef8: type_info of the requested type
extern "C" char g_00946364[];
// 0x80ba2c: vtable of bad_any_cast
extern "C" char g_0080ba2c[];

// boost::throw_exception<boost::bad_any_cast>(const bad_any_cast&) at 0x0040a3f0
extern "C" __declspec(noreturn) void __cdecl fn_0040a3f0(const void *);

extern "C" void *__cdecl fn_0059a910(Holder **operand)
{
    if (operand)
    {
        const void *type = *operand
            ? (*operand)->type()
            : static_cast<const void *>(g_00929614);

        if (type_info_equal(type, static_cast<const void *>(g_00946364)))
        {
            void *result = reinterpret_cast<char *>(*operand) + 4;
            if (result)
                return result;
        }
    }

    BadCast error;
    fn_0040a3f0(&error);
}

// INFERRED: class names and layouts are unknown; these file-local types only
// reproduce the member offsets and the RTTI dynamic_cast used by the target.
struct RbxBaseObj {
    virtual void anchor() = 0;
};

struct RbxDerivedObj : public RbxBaseObj {
    char pad0[0x1e8 - 4];
    float valueA;           // +0x1e8
    char pad1[0x328 - 0x1ec];
    float valueB;           // +0x328
};

struct RbxOwner {
    char pad[0x104];
    RbxBaseObj* target;     // +0x104
};

extern "C" float __fastcall fn_0059eca0(RbxOwner* self, int unusedEdx)
{
    if (self->target) {
        RbxDerivedObj* d = dynamic_cast<RbxDerivedObj*>(self->target);
        if (d) {
            return 1.0f - (1.0f - d->valueA) * d->valueB;
        }
    }
    return 0.0f;
}

// INFERRED: no headers were shown, so the types below are minimal local stand-ins.
// The vtable stores in the disassembly (0x83dbe4 and the rest) are compiler-generated
// from the real Instance layout. A single call to Instance::Instance() plus those stores
// is what this constructor body reproduces.

namespace RBX {

class Script;
extern char* sScript;

// INFERRED: stand-in for the real RBX::Instance; the real one has several vtable subobjects.
class Instance {
public:
    Instance();
    virtual ~Instance() {}
};

template<class T, class Base, char** Name>
class FactoryProduct : public Base {
protected:
    FactoryProduct() : Base() {}
};

} // namespace RBX

// Force emission of the constructor for this instantiation.
template RBX::FactoryProduct<RBX::Script, RBX::Instance, &RBX::sScript>::FactoryProduct();

// INFERRED: layout modeled from the mangled name and the disassembly; no headers available.
#include <new>

namespace RBX {
class TextureId {};
namespace Reflection {
// INFERRED: base descriptor; its vtable is the one at 0x80b730.
// The empty virtual destructor only restores the vtable pointer.
struct DescBase {
    virtual ~DescBase() {}
    int pad[5];
};
// INFERRED: 'owned' is the buffer at offset 0x18 (0x9748c8 - 0x9748b0).
template <class T, int N>
struct BoundProp : DescBase {
    void* owned;
    virtual ~BoundProp()
    {
        if (owned)
            operator delete(owned);
    }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};
Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

// IObjectSafetyRobloxImpl<CApp,1> | 2008-06 | draft (lane)
// Targets: 00407720 SetInterfaceSafetyOptions (119 bytes), 00407690 GetInterfaceSafetyOptions (137 bytes)
// Assembly evidence (roc native-asm):
//   00407720: QI called on this+0x10; FinalConstruct called on this (unadjusted);
//             currentSafety read/written at [this+4]; mask validated (mask & ~1 -> E_FAIL);
//             QI failure -> E_NOINTERFACE (0x80004002).
//   00407690: *pdwSupportedOptions = 1; *pdwEnabledOptions = currentSafety; return QI hr;
//             null output pointers -> E_POINTER (0x80004003).
#include "CApp2008.h"
#include <objsafe.h>

// Explicit specialization for CApp, Supported=1
template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::SetInterfaceSafetyOptions(
    REFIID riid, DWORD dwOptionSetMask, DWORD dwEnabledOptions)
{
    // this is the IObjectSafetyRobloxImpl subobject; currentSafety lives at [this+4].
    // INFERRED: the binary performs QueryInterface on this+0x10 and FinalConstruct on
    // this itself (no CApp this-adjustment), so owner is expressed as raw byte offset.
    IObjectSafetyRobloxImpl<CApp, 1>* pThis = this;
    CApp* owner = reinterpret_cast<CApp*>(reinterpret_cast<char*>(pThis) + 0x10);

    IUnknown* object = 0;
    HRESULT hr = owner->QueryInterface(riid, reinterpret_cast<void**>(&object));
    HRESULT qresult = hr;
    if (FAILED(hr)) {
        return 0x80004002; // E_NOINTERFACE
    }
    if (object) {
        object->Release();
    }
    // The option mask may only be 0 or 1 (IObjectSafetyInterfacy::INTERFACE_USES... single bit).
    if (dwOptionSetMask & ~1u) {
        return 0x80004005; // E_FAIL
    }
    // FinalConstruct is invoked on the original this pointer, unadjusted.
    hr = reinterpret_cast<CApp*>(pThis)->FinalConstruct();
    if (FAILED(hr)) {
        return hr;
    }
    pThis->currentSafety = (pThis->currentSafety & ~dwOptionSetMask) | (dwOptionSetMask & dwEnabledOptions);
    return S_OK;
}

template<>
HRESULT __stdcall IObjectSafetyRobloxImpl<CApp, 1>::GetInterfaceSafetyOptions(
    REFIID riid, DWORD* pdwSupportedOptions, DWORD* pdwEnabledOptions)
{
    IObjectSafetyRobloxImpl<CApp, 1>* pThis = this;
    CApp* owner = reinterpret_cast<CApp*>(reinterpret_cast<char*>(pThis) + 0x10);

    if (!pdwSupportedOptions || !pdwEnabledOptions) {
        return 0x80004003; // E_POINTER
    }

    IUnknown* object = 0;
    HRESULT hr = owner->QueryInterface(riid, reinterpret_cast<void**>(&object));
    HRESULT qresult = hr;
    if (FAILED(hr)) {
        *pdwSupportedOptions = 0;
        *pdwEnabledOptions = 0;
        return qresult;
    }
    if (object) {
        object->Release();
    }
    hr = reinterpret_cast<CApp*>(pThis)->FinalConstruct();
    *pdwSupportedOptions = 1;
    if (FAILED(hr)) {
        *pdwEnabledOptions = 0;
        return qresult;
    }
    *pdwEnabledOptions = pThis->currentSafety;
    return qresult;
}

extern "C" char g_00845f30[];   // INFERRED: unnamed global at 0x00845f30 in the original
extern "C" char g_00845f4c[];   // INFERRED: unnamed global at 0x00845f4c in the original
extern "C" char g_00845f54[];   // INFERRED: unnamed global at 0x00845f54 in the original
extern "C" char g_00845f60[];   // INFERRED: unnamed global at 0x00845f60 in the original
extern "C" char g_00845f78[];   // INFERRED: unnamed global at 0x00845f78 in the original
extern "C" char g_00845f84[];   // INFERRED: unnamed global at 0x00845f84 in the original
extern "C" char g_00845f94[];   // INFERRED: unnamed global at 0x00845f94 in the original
extern "C" char g_00845fa0[];   // INFERRED: unnamed global at 0x00845fa0 in the original
extern "C" char g_00845fb0[];   // INFERRED: unnamed global at 0x00845fb0 in the original
extern "C" char g_00845fc0[];   // INFERRED: unnamed global at 0x00845fc0 in the original
extern "C" char g_00845fd0[];   // INFERRED: unnamed global at 0x00845fd0 in the original
extern "C" char g_00845fe0[];   // INFERRED: unnamed global at 0x00845fe0 in the original
extern "C" char g_00845ff0[];   // INFERRED: unnamed global at 0x00845ff0 in the original
extern "C" char g_00846000[];   // INFERRED: unnamed global at 0x00846000 in the original
extern "C" char g_00846008[];   // INFERRED: unnamed global at 0x00846008 in the original
extern "C" char g_00846010[];   // INFERRED: unnamed global at 0x00846010 in the original
extern "C" char g_0084601c[];   // INFERRED: unnamed global at 0x0084601c in the original
extern "C" void __fastcall fn_0059b970(void* self);

extern "C" void __fastcall fn_0062b970(void* self, int unusedEdx)
{
    int* words = (int*)self;
    int* table = *(int**)&words[77];

    words[0]   = ((int)&g_0084601c);
    words[4]   = ((int)&g_00846010);
    words[5]   = ((int)&g_00846008);
    words[8]   = ((int)&g_00846000);
    words[9]   = ((int)&g_00845ff0);
    words[17]  = ((int)&g_00845fe0);
    words[25]  = ((int)&g_00845fd0);
    words[33]  = ((int)&g_00845fc0);
    words[41]  = ((int)&g_00845fb0);
    words[49]  = ((int)&g_00845fa0);
    words[76]  = ((int)&g_00845f94);
    words[104] = ((int)&g_00845f84);
    words[112] = ((int)&g_00845f78);
    words[115] = ((int)&g_00845f60);

    *(int*)((char*)self + 0x134 + table[1]) = ((int)&g_00845f54);
    table = *(int**)&words[77];
    *(int*)((char*)self + 0x134 + table[2]) = ((int)&g_00845f4c);
    table = *(int**)&words[77];
    *(int*)((char*)self + 0x134 + table[3]) = ((int)&g_00845f30);

    table = *(int**)&words[77];
    int offset = table[1];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2b8;

    table = *(int**)&words[77];
    offset = table[2];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c0;

    table = *(int**)&words[77];
    offset = table[3];
    *(int*)((char*)self + 0x130 + offset) = offset - 0x2c8;

    fn_0059b970(self);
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
