// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"
#include "util/FileSystem.h"
#include "metadata-load/v8xml/SerializerV2.h"
#include "util/standardout.h"
#include <fstream>
#include "v8tree/Service.h"
#include "util/Object.inl"
#include "CRenderSettings.h"
#include <G3D/format.h>
#include <stdexcept>

namespace RBX
{
	static std::string getSettingsFileName()
	{
		std::string result = FileSystem::getUserAppDataDirectory(true, NULL);
		if (result.size() > 0)
			result += "\\GlobalSettings7.xml";
		return result;
	}

	template const Name& NonFactoryProduct<Instance, sServiceProvider>::getClassName() const;
	template const Name& NonFactoryProduct<ServiceProvider, sGlobalSettings>::getClassName() const;

	ServiceProvider::ServiceProvider() {}
}

// INFERRED: shared_ptr-style control block (vtable, use count, weak count, ptr) built from
// the allocation size 0x14, the two counts set to 1, and the pointer taken from arg1.
// INFERRED: arg2 is the empty Creatable<Instance>::Deleter, passed by value and unused here.

struct SpCountedDeleter
{
	virtual void dispose();
	int useCount;
	int weakCount;
	void* ptr;

	SpCountedDeleter(void* p) : useCount(1), weakCount(1), ptr(p) {}

	void* operator new(unsigned int size) { return ::operator new(size); }
};

struct DeleterTag
{
};

struct SharedHolder
{
	SpCountedDeleter* pn;

	SharedHolder(void* p, DeleterTag d)
	{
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

	MergeBinder::MergeBinder() {}

	boost::recursive_mutex GlobalSettings::mutex;
}

extern const char sRenderSettings[] = "RenderSettings";

namespace RBX
{
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::GlobalSettingsItem()
	{
		this->setName(ClassName);
		if (sing)
			throw std::runtime_error(G3D::format("singleton %s already exists", ClassName));
		sing = this;
	}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
	{
		sing = NULL;
	}

	template<>
	const Name& FactoryProduct<CRenderSettings, GlobalSettings::Item, sRenderSettings>::getClassName() const
	{
		return Name::declare<sRenderSettings>();
	}

	template GlobalSettingsItem<CRenderSettings, sRenderSettings>::GlobalSettingsItem();

	template GlobalSettingsItem<CRenderSettings, sRenderSettings>::~GlobalSettingsItem();

}

namespace RBX
{
	bool distributedPhysics = false;      // 00974e61 (.bss)
	bool throttleAt30Fps = true;          // 00946790 (.data, initial 1)
	double profilerBucketTimeSpan = 0.01; // 0094f638 (.data)
	double profilerWindow = 3.0;          // 0094f640 (.data)
	long instanceCount = 0;               // 0096df94 (.bss)
	bool shadowsEnabled = false;          // 0096de64 (.bss; INFERRED name, ViewBase2008.h)
	int spatialHashLevels = 4;            // 009625a8 (.data, initial 4; INFERRED name, SpatialHash2008.h)
	int renderMode = 0;                   // INFERRED: address unknown, zero-initialised

	namespace HUMAN
	{
		float freefallYawLimitGain = 120000.0f;
	}

	namespace ViewNew
	{
		bool useBevels = true;      // 009413c0 (.data, initial 1)
		bool buildingBevel = false; // 0097275c (.bss)
		float currentBevel = 0.0f;  // 00972758 (.bss)
	}

	namespace RenderNew
	{
		bool shadeGroupCreated = false; // INFERRED: address unknown, zero-initialised
	}
}
