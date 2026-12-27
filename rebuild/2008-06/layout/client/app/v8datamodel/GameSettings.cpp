// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/GlobalSettings.inl"

namespace RBX
{
	const char sGameSettings[] = "GameSettings"; // 00838478

	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>* GlobalSettingsItem<Class, ClassName>::sing = NULL; // 0096dd10

	// 005bf580: the 2008 item names itself after its class and refuses a second instance.

	// 005bf1f0 (deleting 005bf7e0).

	// 0044bee0 (emitted with the application module that first asks for the item): create the item on first use and
	// parent it to the GlobalSettings service; the item's constructor publishes itself through sing.

	// Dynamic initializers 007f5560..007f5620, in this order (Functionality 5 = STANDARD).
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

// 0044d560

	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template RBX::GameSettings& RBX::GlobalSettingsItem<RBX::GameSettings, RBX::sGameSettings>::singleton();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::GameSettings, RBX::GlobalSettings::Item,
    RBX::sGameSettings>::Creator::create() const;
template boost::shared_ptr<RBX::GameSettings> RBX::Creatable<RBX::Instance>::create<RBX::GameSettings>();

namespace RBX
{
	template GameSettings& GlobalSettingsItem<GameSettings, sGameSettings>::singleton();

	template<>
	GlobalSettingsItem<GameSettings, sGameSettings>* GlobalSettingsItem<GameSettings, sGameSettings>::sing = 0;
}
