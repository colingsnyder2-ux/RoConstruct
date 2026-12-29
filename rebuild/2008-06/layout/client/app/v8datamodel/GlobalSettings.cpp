// GlobalSettings.cpp
// Loads and saves the user's global settings XML file.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/FileSystem.h"
#include "v8xml/SerializerV2.h"
#include "CRenderSettings.h"
#include "GlobalSettingsValues.h"
#include <fstream>

namespace RBX
{
	const char sGlobalSettings[] = "GlobalSettings";

	// Returns the path of the settings file in the user's application data folder.
	static std::string getSettingsFileName()
	{
		std::string result = FileSystem::getUserAppDataDirectory(true, NULL);
		if (result.size() > 0)
			result += "\\GlobalSettings7.xml";
		return result;
	}

	ServiceProvider::ServiceProvider() {}

	// INFERRED: shared_ptr control block (0x14 bytes: vtable, both counts 1, ptr = arg1). INFERRED: arg2 is the unused
	// Creatable<Instance>::Deleter.

	// Template members util/Object.h only declares.

	void GlobalSettings::eraseSettingsStore()
	{
		::DeleteFileA(getSettingsFileName().c_str());
	}

	// Reads the settings file, if present, into the settings tree.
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

	// Writes the settings tree to the settings file.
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

	// Returns the one shared settings object, creating it on first use.
	boost::shared_ptr<GlobalSettings> GlobalSettings::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(mutex);
		static boost::shared_ptr<GlobalSettings> sing = Creatable<Instance>::create<GlobalSettings>();
		return sing;
	}

	MergeBinder::MergeBinder() {}

	boost::recursive_mutex GlobalSettings::mutex;

	bool distributedPhysics = false;
	bool throttleAt30Fps = true;
	double profilerBucketTimeSpan = 0.01;
	double profilerWindow = 3.0;
	long instanceCount = 0;
	bool shadowsEnabled = false;          // 0096de64 (.bss; INFERRED name, ViewBase2008.h)
	int spatialHashLevels = 4;            // 009625a8 (.data, initial 4; INFERRED name, SpatialHash2008.h)
	int renderMode = 0;                   // INFERRED: address unknown, zero-initialised

	namespace ViewNew
	{
		bool useBevels = true;
		bool buildingBevel = false;
		float currentBevel = 0.0f;
	}

	namespace RenderNew
	{
		bool shadeGroupCreated = false; // INFERRED: address unknown, zero-initialised
	}
}

#include "v8datamodel/GameSettings.h"

namespace RBX
{
	const char sGameSettings[] = "GameSettings";

	// the 2008 item names itself after its class and refuses a second instance.

	// Creates the item on first use and parents it to the GlobalSettings service; the constructor publishes it through
	// sing.

	static Reflection::BoundProp<bool, 1> prop_FunnyPhysics(
	    "FunnyPhysics", "Debug", &GameSettings::funnyPhysics, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatHistory(
	    "ChatHistory", "Online", &GameSettings::chatHistory, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<int, 1> prop_ChatScrollLength(
	    "ChatScrollLength", "Online", &GameSettings::chatScrollLength, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundEnabled(
	    "SoundEnabled", "Sound", &GameSettings::soundEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoftwareSound(
	    "SoftwareSound", "Sound", &GameSettings::softwareSound, Reflection::PropertyDescriptor::STANDARD);

	GameSettings::GameSettings()
	    : chatHistory(50),
	      chatScrollLength(5),
	      soundEnabled(true),
	      softwareSound(false),
	      funnyPhysics(false)
	{
		setName("Game Options");
	}
}
