// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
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
