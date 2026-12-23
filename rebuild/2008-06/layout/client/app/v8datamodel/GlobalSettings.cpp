// =============================================================================
// GlobalSettings.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GlobalSettings.cpp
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

#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"
#include "util/FileSystem.h"
#include "metadata-load/v8xml/SerializerV2.h"
#include "util/standardout.h"
#include <fstream>
#include "v8tree/Service.h"

namespace RBX
{
	// Template members util/Object.h only declares (the same definitions as Hopper.cpp / PhysicsService.cpp).
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	static std::string getSettingsFileName()
	{
		std::string result = FileSystem::getUserAppDataDirectory(true, NULL);
		if (result.size() > 0)
			result += "\\GlobalSettings7.xml";
		return result;
	}

	template const Name& NonFactoryProduct<Instance, sServiceProvider>::getClassName() const;
	template const Name& NonFactoryProduct<ServiceProvider, sGlobalSettings>::getClassName() const;

	ServiceProvider::ServiceProvider()
	{
	}
}

// INFERRED: shared_ptr-style control block (vtable, use count, weak count, ptr) built from
// the allocation size 0x14, the two counts set to 1, and the pointer taken from arg1.
// INFERRED: arg2 is the empty Creatable<Instance>::Deleter, passed by value and unused here.

struct SpCountedDeleter {
	virtual void dispose();
	int useCount;
	int weakCount;
	void* ptr;
	SpCountedDeleter(void* p) : useCount(1), weakCount(1), ptr(p) {}
	void* operator new(unsigned int size) { return ::operator new(size); }
};

struct DeleterTag { };

struct SharedHolder {
	SpCountedDeleter* pn;
	SharedHolder(void* p, DeleterTag d) {
		pn = 0;
		pn = new SpCountedDeleter(p);
	}
};

namespace RBX
{
	// Template members util/Object.h only declares (the same definitions as Hopper.cpp / PhysicsService.cpp).

	void GlobalSettings::eraseSettingsStore()
	{
		::DeleteFileA(getSettingsFileName().c_str());
	}

	void GlobalSettings::loadState()
	{
		std::string fileName = getSettingsFileName();
		if (fileName.empty())
			return;
		try
		{
			std::ifstream stream(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
			TextXmlParser parser(stream.rdbuf());
			std::auto_ptr<XmlElement> root(parser.parse());
			boost::recursive_mutex::scoped_lock lock(mutex);
			MergeBinder binder;
			readChildren(root.get(), binder);
			binder.resolveRefs();
		}
		catch (std::exception& e)
		{
			StandardOut::singleton()->print(MESSAGE_INFO, "Exception thrown in loadState %s", e.what());
		}
	}

	void GlobalSettings::saveState()
	{
		std::string fileName = getSettingsFileName();
		if (fileName.empty())
			return;
		std::auto_ptr<XmlElement> root(SerializerV2::newRootElement());
		writeChildren(root.get());
		std::ofstream stream(fileName.c_str(), std::ios_base::out | std::ios_base::binary);
		TextXmlWriter writer(stream);
		writer.serialize(root.get());
	}

	boost::shared_ptr<GlobalSettings> GlobalSettings::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		static boost::shared_ptr<GlobalSettings> sing = Creatable<Instance>::create<GlobalSettings>();
		return sing;
	}

}
