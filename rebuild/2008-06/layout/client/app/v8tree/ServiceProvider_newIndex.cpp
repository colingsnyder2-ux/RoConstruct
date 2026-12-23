// =============================================================================
// ServiceProvider_newIndex.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/ServiceProvider_newIndex.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================
#include "v8tree/Service.h"
#include <string>
#include <windows.h>
#include <shlobj.h>
#include <stdexcept>
#include <stdio.h>

// INFERRED: function-local static of ServiceProvider::newIndex() result; guard bit 0 at 0x97145c, value at 0x971458.

extern "C" unsigned int fn_004ab470() {
    static unsigned int value = (unsigned int)RBX::ServiceProvider::newIndex();
    return value;
}

// ---- merged from ServiceProvider_newIndex.cpp ----
// INFERRED: hidden return slot in [esp+0x120] is a std::string NRVO result; arg 2 is the CSIDL.
extern "C" std::string fn_0045af20(int csidl)
{
    std::string result;
    LPITEMIDLIST pidl;
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) &&
        SHGetPathFromIDListA(pidl, path))
        result = path;
    return result;
}

// INFERRED: function-local static initialized from ServiceProvider::newIndex()
// (the SEH frame and the guard bit in the disassembly come from the static init)
extern "C" unsigned int fn_0045b2b0()
{
    static unsigned int value = RBX::ServiceProvider::newIndex();
    return value;
}

// ---- merged from ServiceProvider_newIndex.cpp ----
namespace RBX
{
	void ServiceProvider::onDescendentAdded(Instance* instance)
	{
		Instance::onDescendentAdded(instance);
		instance->onServiceProvider(NULL, this);
	}

	void ServiceProvider::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		instance->onServiceProvider(this, NULL);
		Instance::onDescendentRemoving(instance);
	}

	struct ServiceEventLocal { boost::shared_ptr<Instance> service; };

	boost::shared_ptr<Instance> ServiceProvider::createChild(const Name& className)            // 00572e40
	{
		boost::shared_ptr<Instance> instance = findServiceByClassName(className);
		if (instance)
			return instance;
		return AbstractFactoryProduct<Instance>::create(className);
	}

	size_t ServiceProvider::newIndex()                                         // ServiceLookup.cpp
	{
		static size_t index = 0xffffffff;
		return InterlockedIncrement(reinterpret_cast<LONG*>(&index));
	}
}
