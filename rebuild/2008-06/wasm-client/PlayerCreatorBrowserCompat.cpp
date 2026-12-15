// Browser: the FactoryProduct<Player, Instance, sPlayer>::creator static (registers "Player" in
// AbstractFactoryProduct<Instance>::getCreators()). No native FactoryProductCreators2008*.cpp unit instantiates it, so
// Instance::create("Player") returned NULL on a game server and Replicator::readInstanceNew (004b7250) failed with
// "Replication: Can't create object of type Player" when a client's Player arrived. Same definitions as
// native-classes/FactoryProductCreators2008Backpack.cpp (2008 dynamic initializer 007ee760..007fe8b0 pattern); Creator::create()
// for Player is already instantiated by AppUnit400_2008Creators.cpp (004092 70).
#include "Network/Player.h"

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className()
	{
		return Name::declare<ClassName>();
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		DerivedClass::getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator()
	{
		DerivedClass::getCreators().erase(&className());
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator FactoryProduct<Class, DerivedClass, ClassName>::creator;
}

template const RBX::ICreator& RBX::FactoryProduct<RBX::Network::Player, RBX::Instance, RBX::Network::sPlayer>::getCreator();
