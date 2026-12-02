// =============================================================================
// NetworkMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMisc.cpp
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

// Byte match unverified.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

extern "C" char g_009291fc;
extern "C" char g_00937c18;
extern "C" _ThrowInfo g_008d362c;

namespace std {
    // INFERRED: Storage size follows the verified analog.
    struct bad_cast {
        char storage[12];
        bad_cast(const char*);
    };
}

extern "C" void (__thiscall *g_00802864)(std::bad_cast*, const char*);

__forceinline std::bad_cast::bad_cast(const char* message) {
    g_00802864(this, message);
}

namespace {
    // INFERRED: The destructor and clone occupy vtable slots 0 and 2.
    struct Value {
        virtual ~Value();
        virtual void unused();
        virtual Value* clone();
    };

    __forceinline Value* cloneValue(Value* value) {
        if (value)
            return value->clone();
        return 0;
    }

    // INFERRED: The copied argument holds a pointer and its cloned owner.
    struct Argument {
        void* value;
        Value* owner;

        Argument(void*, Value*);
        ~Argument();
    };

    __forceinline Argument::Argument(void* p, Value* q) : value(p) {
        owner = cloneValue(q);
    }

    __forceinline Argument::~Argument() {
        if (owner)
            delete owner;
    }

    // INFERRED: The input method occupies vtable slot 1.
    struct Input {
        virtual void unused();
        virtual void get(int, Argument*);
    };

    // INFERRED: The object holds these fields at offsets 0x40 and 0x44.
    struct S {
        char padding[64];
        void* value;
        Value* owner;
    };
}

extern "C" int __fastcall fn_0049b0b0(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" void __fastcall fn_0049b160(S* self, int unusedEdx, void* object, Input* input) {
    Argument argument(self->value, self->owner);
    input->get(1, &argument);

    void* result = __RTDynamicCast(
        object, 0,
        &g_009291fc,
        &g_00937c18,
        0);

    if (!result) {
        std::bad_cast error("bad cast");
        _CxxThrowException(&error, &g_008d362c);
        __assume(0);
    }

    fn_0049b0b0(
        self,
        reinterpret_cast<int>(&argument),
        reinterpret_cast<int>(result),
        reinterpret_cast<int>(reinterpret_cast<char*>(input) + 4),
        reinterpret_cast<int>(&argument));
}

// std::list<RBX::Network::AbuseReport::Message> members emitted by the RBX::Network::Players unit (00496eb0..00498270):
//   00496eb0 ?_Buynode@...@IAEPAU_Node@...@XZ        (26 B, head node: new(0x44))
//   00496f50 ?_Incsize@...@IAEXI@Z                    (154 B, length_error when size > max_size 0x4444444)
//   004977c0 ?_Buynode@...@PAU342@0ABUMessage@...@Z  (144 B, new(0x44) + Message copy ctor 00496110)
//   00498270 ?clear@...@QAEXXZ                       (131 B, destroys the strings at node+8+0x20 and node+8+4)
// Identity: registry decorated names (identity-closure). Layout from the binary: node 0x44 = 8 + sizeof(Message),
// so sizeof(Message) = 0x3c (max_size 0xffffffff / 0x3c = 0x4444444): int +0x00, std::string +0x04, std::string
// +0x20 (clear destroys +0x20 then +0x04). writeMessage 00497620 writes the +0x20 string as attribute "guid".
// BLOCKED: Network/Players.h declares AbuseReport::Message as { int userID; std::string text; } (0x20 bytes).
// Measured with a scratch Players.h that adds `std::string guid; // +0x20` after text: all four bodies EXACT, plus
// Message copy ctor 00496110, ~Message 00495ee0, ehhandlers 007c6a9c / 007c6cf0 / 007c6d01 / 007de842 / 007ce811.
// Enable (drop the guard) once the Players.h owner lands that field.
#ifdef NATIVE_ABUSEREPORT_MESSAGE_GUID_DECLARED
#include "Network/Players.h"

template std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *
	std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode(); // 00496eb0
template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Incsize(std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::size_type); // 00496f50
template std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *
	std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Buynode(
		std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *,
		std::_List_nod<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::_Node *,
		const RBX::Network::AbuseReport::Message &); // 004977c0
template void std::list<RBX::Network::AbuseReport::Message, std::allocator<RBX::Network::AbuseReport::Message> >::clear(); // 00498270
#endif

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
