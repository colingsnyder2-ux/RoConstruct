// GlobalSettings.h
// Declares GlobalSettings, Item, GlobalSettingsItem.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// 2008-06 override of Source/App/include/v8datamodel/GlobalSettings.h: class-name template parameters take the
// char array itself (const char*), as the 2008 binary pushes .data name arrays directly.
#pragma once
#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "util/Object.h"
#include <boost/shared_ptr.hpp>
#include <boost/thread/mutex.hpp>

namespace RBX
{
	extern const char sGlobalSettings[]; // INFERRED: exe RTTI $1?sGlobalSettings@2@3QBDB (const char array)

	class GlobalSettings : public DescribedNonCreatable<GlobalSettings, ServiceProvider, sGlobalSettings>
	{
	public:
		class Item : public NonFactoryProduct<Instance, NULL>
		{
		protected:
			virtual bool askAddChild(const Instance* instance) const
			{
				return dynamic_cast<const GlobalSettings::Item*>(instance) != NULL;
			}
		};

	public:
		static boost::recursive_mutex mutex;

		GlobalSettings()
		{
			setName("Global Settings");
		}
		void loadState();
		void saveState();
		void eraseSettingsStore();

	public:
		static boost::shared_ptr<GlobalSettings> singleton();
	};

	template<typename Class, const char* ClassName>
	class GlobalSettingsItem : public DescribedCreatable<Class, GlobalSettings::Item, ClassName>, public Service
	{
	private:
		static GlobalSettingsItem* sing;

	protected:
		GlobalSettingsItem();
		~GlobalSettingsItem();

	public:
		static Class& singleton();
	};
}

#ifdef __LAYOUT_OVERLAY__
#include "v8datamodel/GlobalSettings.inl"
#endif
