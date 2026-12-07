// 2008-06 native RBX::WordList / RBX::ProfanityFilter (gui/ProfanityFilter.cpp, inactive), unit 00669fa0..0066a56e in
// source order: WordList::ContainsProfanity 00669fa0, ~WordList/~ProfanityFilter 0066a060 (folded), WordList()
// 0066a070, ProfanityFilter() 0066a340, ProfanityFilter::ContainsProfanity 0066a350 (called by ChatOutput::onEvent
// 00650cc0 on filter +0x154). Declarations: rbxgs gui/ProfanityFilter.h (std::set<std::string> blacklist, 0x20 bytes
// in VC9: ChatOutput filter +0x154 .. fifo +0x174). Statement shapes: openrbx Client/App/gui/ProfanityFilter.cpp.
#include "../../../../../../tools/rbxgs/Client/App/include/gui/ProfanityFilter.h"
#include <boost/algorithm/string.hpp>
#include <fstream>
#include <vector>

namespace RBX
{
	namespace LDraw2Lua
	{
		// 0055d0b0 (registry name; asset folder + path, the helper LDrawParser.cpp / FontsGetFont.cpp declare). The
		// openrbx analog calls ContentProvider::singleton().getAssetFile here; 2008 calls this helper (0066a0c1).
		std::string resolveMapPath(const char*);
	}

	// 00669fa0: to_lower with std::locale() (0064fd00), blacklist.find (004a2fa0, folded _Tree::find) != end().
	bool WordList::ContainsProfanity(std::string word)
	{
		boost::algorithm::to_lower(word);
		return blacklist.find(word) != blacklist.end();
	}

	// 0066a060 (folded with ~ProfanityFilter)
	WordList::~WordList()
	{
	}

	// 0066a070: path "Fonts\\diogenes.fnt" (0084cfd0) through 0055d0b0, ifstream(path.c_str()), getline(file, line,
	// '\n') loop, to_lower, trim (is_space 00657c10), blacklist.insert (004a2eb0), file.close().
	WordList::WordList()
	{
		std::string fileName = LDraw2Lua::resolveMapPath("Fonts\\diogenes.fnt");
		std::ifstream file(fileName.c_str());
		std::string line;

		while (std::getline(file, line, '\n'))
		{
			boost::algorithm::to_lower(line);
			boost::algorithm::trim(line);
			blacklist.insert(line);
		}

		file.close();
	}

	// 0066a340
	ProfanityFilter::ProfanityFilter()
	{
	}

	// 0066a060
	ProfanityFilter::~ProfanityFilter()
	{
	}

	// 0066a350: to_lower, split into std::vector<std::string> on is_any_of(0084cfe4) (0048e620 / 004952f0), then
	// wordList.ContainsProfanity (00669fa0) of each word by index.
	bool ProfanityFilter::ContainsProfanity(std::string text)
	{
		boost::algorithm::to_lower(text);

		std::vector<std::string> words;
		boost::algorithm::split(words, text, boost::algorithm::is_any_of(" !.?,:;><[]{}|\\/@#$%^&*()_-+=\""));

		for (unsigned int i = 0; i < words.size(); i++)
		{
			if (wordList.ContainsProfanity(words[i]))
				return true;
		}

		return false;
	}
}

// 2008-06 Network/Server.cpp reflection static: dynamic initializer 007f1c90 ("Stop", "blockDuration", default 1000,
// security 1; constructor by RTTI BoundFuncDesc<Network::Server, void(int), 1>).  Object name from the 2007 donor
// Network/Server.cpp (f_stop); the default argument and the security value are the 2008 initializer's.
#include "Network/Server2008.h"
#include "reflection/reflection.h"

namespace RBX {
	namespace Reflection {
		// BoundFuncDesc<C, F, 1> constructor with a default: reflection/reflection.h declares it without a body (same
		// definition as native-classes/AppUnit4A0ClientDescriptors.cpp and AppLeaves2008DHTMLWindow.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 1>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 1>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 1>::Arg1 default1,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1)
		{
			declareSignature(arg1Name);
		}

#ifdef SERVER_HEADER_DECLARES_START
		// BoundFuncDesc<C, F, 2> constructor with both defaults (reflection/reflection.h declares it without a body):
		// 004a4530 for "Start" (FunctionDescriptor 00595790, vtable 008239d8, function +0x38, Value<int> defaults +0x40
		// / +0x48, then declareSignature 00416eb0).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
			typename BoundFuncDesc<Class, Function, 2>::FunctionSig function,
			const char* name,
			const char* arg1Name,
			typename BoundFuncDesc<Class, Function, 2>::Arg1 default1,
			const char* arg2Name,
			typename BoundFuncDesc<Class, Function, 2>::Arg2 default2,
			Security security)
			: FuncDesc<Class>(name, security),
			  function(function),
			  default1(default1),
			  default2(default2)
		{
			declareSignature(arg1Name, arg2Name);
		}
#endif
	}
}
#ifdef SERVER_HEADER_DECLARES_START
// 00970f98 (dynamic initializer 007f1c50: "Start", "port" default 0, "threadSleepTime" default 20, security 1;
// Server::start 004a1d80; atexit 007fbcc0). BLOCKED: Network/Server2008.h does not declare Server::start.
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int, int), 2> f_start(&RBX::Network::Server::start, "Start", "port", 0, "threadSleepTime", 20, RBX::Reflection::FunctionDescriptor::AnyCaller);
#endif
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, void(int), 1> f_stop(&RBX::Network::Server::stop, "Stop", "blockDuration", 1000, RBX::Reflection::FunctionDescriptor::AnyCaller);   // 00970ef0

// 00970f38 (dynamic initializer 007f1cc0: "GetClientCount", ctor 004a4930, Server::getClientCount 004a2250, AnyCaller).
// INFERRED: object name; the binary records none.
static RBX::Reflection::BoundFuncDesc<RBX::Network::Server, int(), 0> f_getClientCount(&RBX::Network::Server::getClientCount, "GetClientCount", RBX::Reflection::FunctionDescriptor::AnyCaller);

// 00970ebc Server::event_IncommingConnection (donor Server.cpp): dynamic initializer 007f1d20 ("IncommingConnection"
// 00823c14, "peer" 00823258, "replicator" 00823260) calls SignalDesc<Server, void(std::string, shared_ptr<Instance>)>
// constructor 004a4400 (RTTI vtable 008239c8); atexit 007fbcd0.
RBX::Reflection::SignalDesc<RBX::Network::Server, void(std::string, boost::shared_ptr<RBX::Instance>)> RBX::Network::Server::event_IncommingConnection("IncommingConnection", "peer", "replicator");

extern "C" char g_008233c4[];   // INFERRED: unnamed global at 0x008233c4 in the original
extern "C" char g_008233f4[];   // INFERRED: unnamed global at 0x008233f4 in the original
extern "C" char g_00823404[];   // INFERRED: unnamed global at 0x00823404 in the original
extern "C" char g_00823414[];   // INFERRED: unnamed global at 0x00823414 in the original
extern "C" char g_00823424[];   // INFERRED: unnamed global at 0x00823424 in the original
extern "C" char g_00823434[];   // INFERRED: unnamed global at 0x00823434 in the original
extern "C" char g_00823444[];   // INFERRED: unnamed global at 0x00823444 in the original
extern "C" char g_00823454[];   // INFERRED: unnamed global at 0x00823454 in the original
extern "C" char g_0082345c[];   // INFERRED: unnamed global at 0x0082345c in the original
extern "C" char g_00823464[];   // INFERRED: unnamed global at 0x00823464 in the original
extern "C" char g_00823474[];   // INFERRED: unnamed global at 0x00823474 in the original
extern "C" long __cdecl _InterlockedDecrement(volatile long*);
#pragma intrinsic(_InterlockedDecrement)

// INFERRED: Replicator base destructor (RBX::Network::Replicator::~Replicator at 0x4b96b0)
extern "C" void __fastcall fn_004b96b0(void* self, int unusedEdx);

struct Local_004a18c0_Control {
    virtual void unused() = 0;
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    volatile long strong;
    volatile long weak;
};

// INFERRED: layout of the derived replicator-like object; only the touched offsets matter
struct Local_004a18c0 {
    volatile unsigned long words[0x2d68 / 4];
    void* object;
    Local_004a18c0_Control* volatile control;
};

extern "C" void __fastcall fn_004a18c0(Local_004a18c0* self, int unusedEdx)
{
    self->words[0x0000 / 4] = ((int)&g_00823474);
    self->words[0x0010 / 4] = ((int)&g_00823464);
    self->words[0x0014 / 4] = ((int)&g_0082345c);
    self->words[0x0020 / 4] = ((int)&g_00823454);
    self->words[0x0024 / 4] = ((int)&g_00823444);
    self->words[0x0044 / 4] = ((int)&g_00823434);
    self->words[0x0064 / 4] = ((int)&g_00823424);
    self->words[0x0084 / 4] = ((int)&g_00823414);
    self->words[0x00a4 / 4] = ((int)&g_00823404);
    self->words[0x00c4 / 4] = ((int)&g_008233f4);
    self->words[0x2b74 / 4] = ((int)&g_008233c4);

    Local_004a18c0_Control* p = self->control;
    if (p) {
        if (_InterlockedDecrement(&p->strong) == 0) {
            p->dispose();
            if (_InterlockedDecrement(&p->weak) == 0)
                p->destroy();
        }
    }
    fn_004b96b0(self, 0);
}
