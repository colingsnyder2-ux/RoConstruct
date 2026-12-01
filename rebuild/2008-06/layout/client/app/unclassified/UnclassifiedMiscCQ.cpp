// ProfilingItem (global namespace, RTTI 00839f0c) is recovered in native-classes/StatsService.cpp, the unit that owns
// the original range 005c8e50..005ca365: constructor 005c9f70, update 005c9fe0, getTimes 005c9440 (not exact yet),
// Creatable<Instance>::create<ProfilingItem> 005ca1c0, Item::createBoundChildItem 005ca240 and the GetTimes
// descriptor initializer 007f5cb0. This file held an earlier, non-compiling duplicate of that class (undeclared
// Bucket / Reflection names, placement-new into Tuple) together with duplicate template instantiations; it no longer
// defines anything, so the bodies have a single provider.

// Self-contained test for 004a8b60 (IdSerializer::deserializeInstanceRef)
// thiscall member function with 3 stack args

namespace RBX
{
    class Instance
    {
    public:
        Instance() {}
        virtual ~Instance() {}
    };

    namespace RakNet
    {
        class BitStream
        {
        public:
            BitStream() {}
        };
    }

    namespace Guid
    {
        struct Data
        {
            unsigned int data1;
            unsigned short data2;
            unsigned short data3;
            unsigned char data4[8];
        };
    }

    namespace Reflection
    {
        class RefPropertyDescriptor;
        class ConstProperty;
    }

    class Instance;

    // Forward declarations for template types
    template<typename T> class FactoryProduct;
    template<typename T> class BoundFuncDesc;

    // VHint namespace for FactoryProduct
    namespace VHint
    {
        template<typename T>
        class FactoryProduct
        {
        public:
            // Creator method - thiscall, ret 8 (2 stack args)
            // Matches 0x4a70b0
            __declspec(noinline) void Creator(RakNet::BitStream& stream, void* context)
            {
                // Dummy implementation - just needs to exist
            }
        };
    }

    // Network namespace for BoundFuncDesc
    namespace Network
    {
        namespace VPlayers
        {
            template<typename T>
            class BoundFuncDesc
            {
            public:
                // Constructor or static method - cdecl, takes 2 args
                // Matches 0x49ba80
                __declspec(noinline) BoundFuncDesc(void* context, const Guid::Data& guid)
                {
                    // Dummy implementation
                }
            };
        }
    }

    namespace Network
    {
        class IdSerializer : public Instance
        {
        public:
            // FactoryProduct creator at offset 0xF54 (from 0x4a70b0: add ecx, 0xF54)
            char factory_padding[0xF54];
            VHint::FactoryProduct<void> factoryProduct; // Simplified

            // IdSerializer method at 004a8b60
            // thiscall: ecx = this, ret 0xC (3 stack args)
            // Assembly:
            //   mov eax, [esp+4]     ; arg1 (BitStream&)
            //   push esi
            //   mov esi, [esp+0x10]  ; arg3 (context)
            //   push esi             ; push context
            //   push eax             ; push stream
            //   call FactoryProduct::Creator  ; ecx = this (IdSerializer*), calls Creator(stream, context)
            //   mov ecx, [esp+0xC]   ; arg2 (Guid::Data&)
            //   push ecx             ; push guid
            //   push esi             ; push context
            //   call BoundFuncDesc   ; BoundFuncDesc(context, guid)
            //   add esp, 8
            //   pop esi
            //   ret 0xC

            __declspec(noinline) void deserializeInstanceRef(
                RakNet::BitStream& stream,
                Guid::Data& guid,
                void* context)
            {
                // Call FactoryProduct::Creator(stream, context)
                // ecx = this (IdSerializer*), Creator is at this+0xF54
                VHint::FactoryProduct<void>* factory = 
                    reinterpret_cast<VHint::FactoryProduct<void>*>(reinterpret_cast<char*>(this) + 0xF54);
                factory->Creator(stream, context);

                // Call BoundFuncDesc(context, guid)
                Network::VPlayers::BoundFuncDesc<void> boundFunc(context, guid);
            }
        };
    }
}

// Force template instantiation
namespace RBX { namespace VHint { template class FactoryProduct<void>; } }
namespace RBX { namespace Network { namespace VPlayers { template class BoundFuncDesc<void>; } } }

// Force emission
void (RBX::Network::IdSerializer::*force_deserializeInstanceRef)(
    RBX::RakNet::BitStream&,
    RBX::Guid::Data&,
    void*) = &RBX::Network::IdSerializer::deserializeInstanceRef;

// INFERRED: the disassembly is truncated at 0x5f0445, so this draft covers only the
// prologue, the cache check, the format detection and the first image setup.
// The signature, the argument layout and the GImage handling are guesses.
#include <string>

bool isCachedFileCurrent(const std::string& cachedFile, const std::string& sourceFile);

extern "C" int __fastcall fn_0050e260(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0050e280(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9);
extern "C" int fn_0050ad90(int a1, int a2, int a3, int a4);

// INFERRED: opaque stand-in for G3D::GImage; layout is not known from the visible code
struct GImageOpaque {
    void* vtbl;
    int pad[8];
    int width;
    int height;
};

extern "C" int fn_005ef840(std::string* outPath, const std::string& cachedFile, const std::string& sourceFile)
{
    // INFERRED: arg order and meaning from the stack offsets
    std::string key = sourceFile + "0xdecafbad";
    if (isCachedFileCurrent(key, cachedFile)) {
        new (outPath) std::string(key);
        return 1;
    }
    // The remaining body is not visible. It detects the format from the mime type
    // (png/jpeg/tga/bmp), loads a GImage, and if it is 585x559 builds a 408x408 RGBA
    // image from many pasteSubImage and rotated-copy calls (fn_0050e280).
    return 0;
}

#include <new>

extern "C" int fn_006a0920(int a1);
extern "C" void __cdecl fn_00557330(void (*)(), void*);
extern "C" void __cdecl fn_005ed620();
extern "C" void* __cdecl fn_005ed5c0();
extern "C" void* __cdecl fn_0059c7f0();

struct Local_005ee4a0_Base;

extern "C" void __fastcall fn_0056c650(Local_005ee4a0_Base* self, int unusedEdx,
                                       void* cls, void* type,
                                       unsigned int a, unsigned int b,
                                       unsigned int flags);
// INFERRED: PropertyDescriptor destructor used for unwinding
extern "C" void __fastcall fn_0056c6b0(Local_005ee4a0_Base* self, int unusedEdx);

struct Local_005ee4a0_Base {
    unsigned int vtable;
    unsigned int data[5];
    Local_005ee4a0_Base(void* cls, void* type, unsigned int a, unsigned int b,
                        unsigned int flags)
    {
        fn_0056c650(this, 0, cls, type, a, b, flags);
    }
    ~Local_005ee4a0_Base()
    {
        fn_0056c6b0(this, 0);
    }
};

struct Local_005ee4a0_Enum : Local_005ee4a0_Base {
    void* descriptor;
    Local_005ee4a0_Enum(void* cls, void* type, unsigned int a, unsigned int b,
                        unsigned int flags)
        : Local_005ee4a0_Base(cls, type, a, b, flags), descriptor(type) {}
};

struct Local_005ee4a0_Binding {
    unsigned int vtable;
    unsigned int getter;
    unsigned int setter;
    Local_005ee4a0_Binding(unsigned int g, unsigned int s)
        : vtable(0x83fdc8), getter(g), setter(s) {}
};

struct Local_005ee4a0 : Local_005ee4a0_Enum {
    Local_005ee4a0_Binding* binding;
    Local_005ee4a0(unsigned int a, unsigned int b, unsigned int getter,
                   unsigned int setter, unsigned int flags)
        : Local_005ee4a0_Enum(
              fn_0059c7f0(),
              (fn_00557330(fn_005ed620, reinterpret_cast<void*>(0x97b11c)),
               fn_005ed5c0()),
              a, b, flags)
    {
        vtable = 0x840104;
        binding = new Local_005ee4a0_Binding(getter, setter);
    }
};

extern "C" Local_005ee4a0* __fastcall fn_005ee4a0(Local_005ee4a0* self, int unusedEdx,
                                                  unsigned int a1, unsigned int a2,
                                                  unsigned int a3, unsigned int a4,
                                                  unsigned int a5)
{
    // INFERRED: constructor; arg order per disassembly (a1, a2, getter, setter, a5)
    return new (self) Local_005ee4a0(a1, a2, a3, a4, a5);
}
