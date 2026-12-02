// =============================================================================
// UtilMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/UtilMisc.cpp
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

// INFERRED: sub_005e6e90 (placeholder name for 005e6e90 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <algorithm>
#include <utility>
#include <GLG3D/PosedModel.h>
#include "util/Name.h"

typedef G3D::ReferenceCountedPointer<G3D::PosedModel2D> PosedModel2DRef_t;
typedef bool (__cdecl *PosedModel2DPred_t)(const PosedModel2DRef_t&, const PosedModel2DRef_t&);

void __cdecl sub_005e6e90(PosedModel2DRef_t* _First, PosedModel2DRef_t* _Last, int _Ideal, PosedModel2DPred_t _Pred)
{
	int _Count;
	for (; 32 < (_Count = (int)(_Last - _First)) && 0 < _Ideal; )
	{
		std::pair<PosedModel2DRef_t*, PosedModel2DRef_t*> _Mid = std::_Unguarded_partition(_First, _Last, _Pred);
		_Ideal /= 2, _Ideal += _Ideal / 2;

		if (_Mid.first - _First < _Last - _Mid.second)
		{
			sub_005e6e90(_First, _Mid.first, _Ideal, _Pred);
			_First = _Mid.second;
		}
		else
		{
			sub_005e6e90(_Mid.second, _Last, _Ideal, _Pred);
			_Last = _Mid.first;
		}
	}

	if (32 < _Count)
	{
		std::make_heap(_First, _Last, _Pred);
		std::sort_heap(_First, _Last, _Pred);
	}
	else if (1 < _Count)
	{
		std::_Insertion_sort(_First, _Last, _Pred);
	}
}

// INFERRED: the target is the stock boost 1.34 signal2<void,float,float>::operator().
// Explicit instantiation emits it. The disassembly shows the usual call_notification,
// slot_call_iterator begin/end construction and combiner (last_value<void>) call.
#include <functional>
#include <memory>
#include <boost/function.hpp>
#include <boost/signal.hpp>

typedef boost::function<void (float, float), std::allocator<void> > RbxFloat2Slot;

template class boost::signal2<void, float, float, boost::last_value<void>, int,
                              std::less<int>, RbxFloat2Slot>;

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

#include <string.h>

// INFERRED: ATL::CSimpleStringT<char,0>::SetString(const char*, int); layout is m_pszData with a CStringData header before it.
struct FnSimpleStr {
    char* m_pszData;
};

struct FnStringData {
    // header lives at m_pszData - 0xc
    int nDataLength;
    int nAllocLength;
    int nRefs;
};

extern "C" void __fastcall fn_0055c190(FnSimpleStr* self, int unusedEdx);
extern "C" void __stdcall fn_00401000(long hr);
extern "C" void __fastcall fn_00407400(FnSimpleStr* self, int unusedEdx, int nLength);

static inline FnStringData* hdr(FnSimpleStr* s)
{
    return (FnStringData*)s->m_pszData - 1;
}

extern "C" void __fastcall fn_0055d950(FnSimpleStr* self, int unusedEdx, const char* pszSrc, int nLength)
{
    if (nLength == 0) {
        fn_0055c190(self, 0);
        return;
    }
    if (pszSrc == 0)
        fn_00401000(0x80070057L);

    unsigned int oldLen = hdr(self)->nDataLength;
    int offset = (int)(pszSrc - self->m_pszData);

    if (((1 - hdr(self)->nRefs) | (hdr(self)->nAllocLength - nLength)) < 0)
        fn_00407400(self, 0, nLength);

    char* data = self->m_pszData;
    if ((unsigned int)offset <= oldLen)
        memmove_s(data, hdr(self)->nAllocLength, data + offset, nLength);
    else
        memcpy_s(data, hdr(self)->nAllocLength, pszSrc, nLength);

    if (nLength < 0 || nLength > hdr(self)->nAllocLength)
        fn_00401000(0x80070057L);
    hdr(self)->nDataLength = nLength;
    self->m_pszData[nLength] = 0;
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

namespace RBX {

class Guid {
public:
    // INFERRED: scope node layout; string lives at +4 per the disassembly
    struct Scope {
        int reserved;
        std::string name;
    };

    struct Data {
        const Scope* scope;
        int index;

        bool operator<(const Data& other) const;
    };
};

bool Guid::Data::operator<(const Data& other) const
{
    // INFERRED: operand order and switch shape chosen to match load order and block layout
    const Scope* o = other.scope;
    const Scope* s = scope;
    if (s != o)
    {
        int c = s->name.compare(o->name);
        switch (c)
        {
        case -1:
            return true;
        case 0:
            break;
        default:
            return false;
        }
    }
    return index < other.index;
}

} // namespace RBX

// INFERRED: the owning class is unknown. The visible code calls virtual slot
// 0x3c (index 15) with argument 1 inside a try block (EH state 0). The
// remainder is reconstructed as a boost::iostreams-style close sequence:
// close(in), close(out), each guarded by try/catch(...), then a flag byte at
// +0x41 is cleared and the dword at +0x54 is zeroed.
struct SelfLayout {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15(int which) = 0;   // vtable +0x3c

    char pad04[0x41 - 0x04];              // 0x04..0x40
    char flag41;                          // INFERRED: 0x41
    char pad42[0x54 - 0x42];              // 0x42..0x53
    int field54;                          // INFERRED: 0x54
};

extern "C" void __fastcall fn_005f24c0(SelfLayout* self, int unusedEdx)
{
    try {
        self->slot15(1);
    } catch (...) {
    }
    // INFERRED: second close call with "out" mode
    try {
        self->slot15(2);
    } catch (...) {
    }
    // INFERRED: post-close state reset
    if (self->flag41)
        self->flag41 = 0;
    self->field54 = 0;
}

// INFERRED: this looks like boost::iostreams stream_buffer<basic_null_device<char,output>>
// close-style code. The function calls vtable slot 15 (+0x3c) with 1, then with 2,
// each inside try/catch(...) { }. It then clears a flag byte at +0x44 and zeroes the
// dword at +0x58. The class layout below is a guess.
struct NullStreamBuf
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void close_impl(int which); // vtable + 0x3c

    char pad[0x44 - sizeof(void*)];
    volatile char flag;     // +0x44
    char pad2[0x58 - 0x45];
    int field58;            // +0x58
};

extern "C" void __fastcall fn_005f3d80(NullStreamBuf* self, int unusedEdx)
{
    // INFERRED: two independent try/catch(...) blocks, then state reset
    try
    {
        self->close_impl(1);
    }
    catch (...)
    {
    }
    try
    {
        self->close_impl(2);
    }
    catch (...)
    {
    }
    if (self->flag)
        self->flag = 0;
    self->field58 = 0;
}

// INFERRED: Likely boost::iostreams indirect_streambuf::close() (from filtering_stream).
// The visible code calls virtual slot 0x3c with argument 1 inside a try block.
// Everything after that jump is not in the excerpt. It is reconstructed as close(out)
// in a second try block, then a reset of an optional member and of a flags word.
// The class layout is a guess.

struct OptStorage005f7510 {
    char data[0x58];
    bool initialized; // object +0x98
};

struct FnObj005f7510 {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void closeSide(int which); // vtable offset 0x3c
    char pad[0x40 - 4];
    OptStorage005f7510 opt;            // +0x40
    char pad2[0xb0 - 0x40 - sizeof(OptStorage005f7510)];
    int flags;                         // +0xb0
};

extern "C" void __fastcall fn_005f7510(FnObj005f7510* self, int unusedEdx)
{
    try {
        self->closeSide(1);
    } catch (...) {
    }
    // INFERRED: the remainder of the function is not visible in the disassembly excerpt.
    try {
        self->closeSide(2);
    } catch (...) {
    }
    // INFERRED: reset of the optional member (storage assumed trivially destructible).
    if (self->opt.initialized) {
        self->opt.initialized = false;
    }
    self->flags = 0;
}

// INFERRED: layout taken from the disassembly: vtable at +0, heap handle at +4, owns-heap flag at +8.
struct HeapHolder {
    void* m_vtable;
    void* m_heap;
    char  m_ownsHeap;
};

// INFERRED: unknown global at 0x00871f58 (a vtable) stored into the object's first dword.
extern "C" char g_00871f58[];

extern "C" __declspec(dllimport) int __stdcall HeapDestroy(void* hHeap);

extern "C" void __fastcall fn_007a5d12(HeapHolder* self, int unusedEdx)
{
    self->m_vtable = g_00871f58;
    if (self->m_ownsHeap != 0) {
        void* h = self->m_heap;
        if (h != 0) {
            HeapDestroy(h);
        }
    }
}

#include <new>

namespace RBX {
    class TextureId {};
    namespace Reflection {
        // INFERRED: base descriptor with a vtable and padding up to offset 0x18.
        class PropDescriptor {
        public:
            int pad[5];
            virtual ~PropDescriptor() {}
        };
        // INFERRED: derived vtable store absent in original destructor.
        template<class T, int B>
        class __declspec(novtable) BoundProp : public PropDescriptor {
        public:
            // INFERRED: heap pointer owned by the property object.
            void* owned;
            BoundProp() : owned(0) {}
            ~BoundProp() { if (owned) operator delete(owned); }
        };
    }
    class Sky {
    public:
        static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
    };
    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}

#include "util/LDrawEntities.h"

namespace RBX {
namespace LDraw2Lua {
LDrawModel::~LDrawModel()
{
    unsigned int count = items.size();
    for (unsigned int i = 0; i < count; ++i) {
        LDrawItem *p = items.at(i);
        if (p)
            delete p;
    }
    items.erase(items.begin(), items.end());
}
}
}

namespace RBX { namespace LDraw2Lua {
bool LDrawPart::writeLua(std::ostream& out, std::string parent) const
{
    if (type == 1) {
        LDraw2RobloxPartMap* entry = output->findPartCaseInsensitive(name);
        if (entry) {
            NativeRobloxPart* part = entry->getPart();
            if (part) {
                writeShape(out, part);
                writeColor(out);
                writeTransform(out, part->offset);
                writeParent(out, parent);
                out << "\n";
                return true;
            }
        }
    }
    return false;
}
} }

#include "util/Math.h"

namespace RBX {
const G3D::Matrix3 Math::matrixTiltQuadrant(int quadrant)
{
    switch (quadrant) {
    case 0: return G3D::Matrix3(1, 0, 0, 0, 0, -1, 0, 1, 0);
    case 1: return matrixTiltZ();
    case 2: return G3D::Matrix3(1, 0, 0, 0, 0, 1, 0, -1, 0);
    case 3: return matrixTiltNegativeZ();
    default: return G3D::Matrix3::identity();
    }
}
}

static inline bool isNullName(const RBX::Name* name)
{
    return !name || name == &RBX::Name::getNullName();
}

int RBX::Name::compare(Name& first, Name& second)
{
    if (isNullName(&first)) return isNullName(&second) ? 0 : -1;
    if (isNullName(&second)) return isNullName(&first) ? 0 : 1;
    if (&first == &second) return 0;
    return first.toString().compare(second.toString());
}

// 005772b0 ??R?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6A?AV12@V12@@ZV?$list1@V?$value@V?$: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)
#include <map>
#include <set>
#include <list>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/any.hpp>
#include "util/Object.h"

template class boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >;

// 005772e0 ??R?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P6A?AV12@V12@@ZV?$list1@V?$value@V?$: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >;

// 00577630 ?invoke@?$void_function_obj_invoker0@V?$bind_t@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@P: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > (__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char> >),boost::_bi::list1<boost::_bi::value<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > > >,void>;

// 005fadd0: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <math.h>
#pragma float_control(precise, off)
#pragma intrinsic(sqrt)

struct Data {
    char reserved0[4];
    int count;
    char reserved1[0x20];
    int value;
};

struct S {
    char reserved[0x10];
    Data* data;
    int sub_005fadd0();
};

int S::sub_005fadd0()
{
    return (int)sqrt(sqrt((double)(data->count * 6 + data->value + 4))) + 1;
}

// 2008-06 native RBX::Log (inactive), declared in native-headers/leaves2008/Log2008.h. Original unit 005a6bb0..005a6fa2
// (setLogProvider, formatMem, formatTime, the file-local timeStamp, Log(), ~Log(), writeEntry) and the scalar
// deleting destructor 005a6fb0. Verified by tests/record_native_leaves2008.py.
#define _CRT_SECURE_NO_DEPRECATE
#include "leaves2008/Log2008.h"
#include <windows.h>

// 005a6d10 (file-local; /O2 passes the stream in esi): the timestamp format strings 00834198 / 00834180.
static void timeStamp(std::ofstream& stream, bool includeDate)
{
	char buffer[256];

	SYSTEMTIME systemTime;
	GetLocalTime(&systemTime);

	if (includeDate)
	{
		sprintf(buffer, "%02u.%02u.%u ", systemTime.wDay, systemTime.wMonth, systemTime.wYear);
		stream << buffer;
	}

	sprintf(buffer, "%02u:%02u:%02u.%03u ", systemTime.wHour, systemTime.wMinute, systemTime.wSecond, systemTime.wMilliseconds);
	stream << buffer;

	stream.flush();
}

namespace RBX
{
	// 00976b4c: Log::provider (setLogProvider 005a6bb0 stores it; the registry labels that address G3D::_internal::_debugHook)
	ILogProvider* Log::provider;

	void Log::setLogProvider(ILogProvider* provider)
	{
		Log::provider = provider;
	}

	std::string Log::formatMem(unsigned bytes)
	{
		char buffer[64];
		if (bytes < 1000)
			sprintf(buffer, "%dB", bytes);
		else if (bytes < 1000*1000)
			sprintf(buffer, "%dKB", bytes / 1000);
		else if (bytes < 1000*1000*1000)
			sprintf(buffer, "%dMB", bytes / (1000*1000));
		else
			sprintf(buffer, "%dGB", bytes / (1000*1000*1000));

		return buffer;
	}

	std::string Log::formatTime(double time)
	{
		char buffer[64];
		if (time == 0.0)
			sprintf(buffer, "0s");

		if (time < 0.0)
			sprintf(buffer, "%.3gs", time);
		else if (time >= 0.1)
			sprintf(buffer, "%.3gs", time);
		else
			sprintf(buffer, "%.3gms", time * 1000.0);

		return buffer;
	}

	static const char* information = "          ";
	static const char* warning     = " Warning: ";
	static const char* error       = " Error:   ";

	// 005a6ef0: the 2008 entry writes to its own stream and each severity prints one prefix (no fall-through).
	void Log::writeEntry(Severity severity, const char* message)
	{
		::timeStamp(stream, false);

		switch (severity)
		{
		case Information:
			stream << information;
			break;
		case Warning:
			stream << warning;
			break;
		case Error:
			stream << error;
			break;
		}

		stream << message;
		stream << '\n';
		stream.flush();
	}

	Log::Log(const char* logFile, const char* name)
		: name(name),
		  worstSeverity(Information),
		  logFile(logFile),
		  stream(logFile, 2, 64)
	{
		::timeStamp(stream, true);
		stream << "Log \"" << name << "\"\n";
		stream.flush();
	}

	Log::~Log()
	{
		::timeStamp(stream, true);
		stream << "End Log\n";
	}
}

double sub_00455d70()
{
    SYSTEMTIME time;
    GetLocalTime(&time);
    return (time.wHour * 60 + time.wMinute) * 60
         + time.wMilliseconds * 0.001f;
}

// 0048c1c0 ??R?$bind_t@XP6AXV?$shared_ptr@X@boost@@0@ZV?$list2@V?$value@V?$shared_ptr@X@boost@@@_bi@boost@@V123@@_bi@2@@_: explicit template instantiation (generic_templates.py, class form, byte-proved standalone)

template class boost::_bi::bind_t<void,void (__cdecl*)(boost::shared_ptr<void>,boost::shared_ptr<void>),boost::_bi::list2<boost::_bi::value<boost::shared_ptr<void> >,boost::_bi::value<boost::shared_ptr<void> > > >;

// 004ac340 ??$callDoDeclare@$0A@@Name@RBX@@CAXXZ: explicit template instantiation (generic_templates.py, function form, byte-proved standalone)

template void RBX::Name::callDoDeclare<0>();

#include <exception>

// INFERRED: the third stack argument is an object whose first vtable slot is a
// __thiscall function taking (adjusted this, arg1, arg2).
struct VisitorIface {
    virtual void Visit(void* adjustedThis, int arg1, int arg2) = 0;
};

struct Derived150;

namespace RBX {
    // INFERRED: exe ?print@StandardOut@RBX@@QAAXW4MessageType@2@PBDZZ (005693a0): RBX-scope enum; arg 2 is MESSAGE_WARNING.
    enum MessageType { MESSAGE_OUTPUT, MESSAGE_INFO, MESSAGE_WARNING, MESSAGE_ERROR };
    class StandardOut;

    // INFERRED: smart pointer returned by value (8 bytes) with out-of-line dtor
    struct StandardOutPtr {
        StandardOut* p;
        void* cnt;
        ~StandardOutPtr();
        StandardOut* operator->() const { return p; }
    };

    // INFERRED: logging singleton with a variadic (cdecl) print member
    class StandardOut {
    public:
        static StandardOutPtr singleton();
        void print(MessageType type, const char* fmt, ...);
    };
}

extern "C" void __fastcall fn_005545d0(Derived150* self, int unusedEdx, int arg1, int arg2, VisitorIface* visitor)
{
    try {
        void* adjusted = 0;
        if (self)
            adjusted = reinterpret_cast<char*>(self) - 0x150;
        visitor->Visit(adjusted, arg1, arg2);
    }
    catch (std::exception& e) {
        std::string s(e.what());
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "Exception caught in onEvent. %s", s.c_str()); // format string read from exe 0x80b9c4
    }
}
