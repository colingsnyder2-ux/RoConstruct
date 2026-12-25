// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/Seat.h"
#include "util/RunStateOwner.h"
#include "reflection/Metadata.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "humanoid/Humanoid2008.h"
#include "Network/Players.h"
#include "reflection/reflection.inl"
#include "CRenderSettings.h"
#include "util/SurfaceType.h"
#include "RenderStatsItem2008/RenderStatsItem2008.h"
#include "reflection/signal.h"
#include "G3D/Vector3.h"

namespace RBX
{
	G3D::Color3 BrickColor::color3() const
	{
		G3D::Color4 color = color4();
		return G3D::Color3(color.r, color.g, color.b);
	}
}

G3D::Color3uint8 RBX::BrickColor::color3uint8() const
{
	G3D::Color4uint8 color = color4uint8();
	return G3D::Color3uint8(color.r, color.g, color.b);
}

RBX::BrickColor RBX::BrickColor::closest(G3D::Color3uint8 color)
{
	return closest(G3D::Color4uint8(color, 0));
}

namespace RBX
{
	G3D::Color4uint8 BrickColor::color4uint8() const
	{
		return BrickMap::singleton().map1.find(number)->second;
	}
}

namespace RBX
{
	BrickColor BrickColor::closest(G3D::Color4uint8 color)
	{
		Number number = lego_194;
		int closestDistance = 10000;
		std::map<Number, G3D::Color4uint8>::iterator it = BrickMap::singleton().map1.begin();
		std::map<Number, G3D::Color4uint8>::iterator end = BrickMap::singleton().map1.end();
		for (; it != end; ++it) {
			int distance = abs(it->second.r - color.r);
			distance += abs(it->second.g - color.g);
			distance += abs(it->second.b - color.b);
			if (distance < closestDistance) {
				number = it->first;
				if (distance == 0) break;
				closestDistance = distance;
			}
		}
		return BrickColor(number);
	}

	void BrickColor::BrickMap::insertPaletteItem(Number number)
	{
		colorPalette.push_back(BrickColor(number));
	}

	void BrickColor::BrickMap::generatePaletteMap(Number number)
	{
		float closestDistance = 10000.0f;
		int match = 0;
		G3D::Color4 color = map2[number];

		std::vector<BrickColor>::iterator iter = colorPalette.begin();
		std::vector<BrickColor>::iterator end = colorPalette.end();

		for (; iter != end; iter++)
		{
			if (iter->number == number)
			{
				match = std::distance(colorPalette.begin(), iter);
				break;
			}

			G3D::Color3 paletteColor = map2[iter->number];

			float distance = fabs(color.r - paletteColor.r);
			distance += fabs(color.g - paletteColor.g);
			distance += fabs(color.b - paletteColor.b);

			if (distance < closestDistance)
			{
				match = std::distance(colorPalette.begin(), iter);
				if (distance == 0.0f)
					break;
				closestDistance = distance;
			}
		}

		paletteMap[number] = match;
	}

	void BrickColor::BrickMap::generatePaletteMap()
	{
		std::vector<BrickColor>::iterator iter = allColors.begin();
		std::vector<BrickColor>::iterator end = allColors.end();

		for (; iter != end; iter++)
		{
			generatePaletteMap(iter->number);
		}
	}

	BrickColor::BrickMap::BrickMap()
	{
		insert(lego_1, 242, 243, 242, "White");
		insert(lego_2, 161, 165, 162, "Grey");
		insert(lego_3, 249, 233, 153, "Light yellow");
		insert(lego_5, 215, 197, 153, "Brick yellow");
		insert(lego_6, 194, 218, 184, "Light green (Mint)");
		insert(lego_9, 232, 186, 199, "Light reddish violet");
		insert(lego_11, 128, 187, 219, "Pastel Blue");
		insert(lego_12, 203, 132, 66, "Light orange brown");
		insert(lego_18, 204, 142, 104, "Nougat");
		insert(lego_21, 196, 40, 27, "Bright red");
		insert(lego_22, 196, 112, 160, "Med. reddish violet");
		insert(lego_23, 13, 105, 171, "Bright blue");
		insert(lego_24, 245, 205, 47, "Bright yellow");
		insert(lego_25, 98, 71, 50, "Earth orange");
		insert(lego_26, 27, 42, 52, "Black");
		insert(lego_27, 109, 110, 108, "Dark grey");
		insert(lego_28, 40, 127, 70, "Dark green");
		insert(lego_29, 161, 196, 139, "Medium green");
		insert(lego_36, 243, 207, 155, "Lig. Yellowich orange");
		insert(lego_37, 75, 151, 74, "Bright green");
		insert(lego_38, 160, 95, 52, "Dark orange");
		insert(lego_39, 193, 202, 222, "Light bluish violet");
		insert(lego_40, 236, 236, 236, "Transparent");
		insert(lego_41, 205, 84, 75, "Tr. Red");
		insert(lego_42, 193, 223, 240, "Tr. Lg blue");
		insert(lego_43, 123, 182, 232, "Tr. Blue");
		insert(lego_44, 247, 241, 141, "Tr. Yellow");
		insert(lego_45, 180, 210, 227, "Light blue");
		insert(lego_47, 217, 133, 108, "Tr. Flu. Reddish orange");
		insert(lego_48, 132, 182, 141, "Tr. Green");
		insert(lego_49, 248, 241, 132, "Tr. Flu. Green");
		insert(lego_50, 236, 232, 222, "Phosph. White");
		insert(lego_100, 238, 196, 182, "Light red");
		insert(lego_101, 218, 134, 121, "Medium red");
		insert(lego_102, 110, 153, 201, "Medium blue");
		insert(lego_103, 199, 193, 183, "Light grey");
		insert(lego_104, 107, 50, 123, "Bright violet");
		insert(lego_105, 226, 155, 63, "Br. yellowish orange");
		insert(lego_106, 218, 133, 64, "Bright orange");
		insert(lego_107, 0, 143, 155, "Bright bluish green");
		insert(lego_108, 104, 92, 67, "Earth yellow");
		insert(lego_110, 67, 84, 147, "Bright bluish violet");
		insert(lego_111, 191, 183, 177, "Tr. Brown");
		insert(lego_112, 104, 116, 172, "Medium bluish violet");
		insert(lego_113, 228, 173, 200, "Tr. Medi. reddish violet");
		insert(lego_115, 199, 210, 60, "Med. yellowish green");
		insert(lego_116, 85, 165, 175, "Med. bluish green");
		insert(lego_118, 183, 215, 213, "Light bluish green");
		insert(lego_119, 164, 189, 70, "Br. yellowish green");
		insert(lego_120, 217, 228, 167, "Lig. yellowish green");
		insert(lego_121, 231, 172, 88, "Med. yellowish orange");
		insert(lego_123, 211, 111, 76, "Br. reddish orange");
		insert(lego_124, 146, 57, 120, "Bright reddish violet");
		insert(lego_125, 234, 184, 145, "Light orange");
		insert(lego_126, 165, 165, 203, "Tr. Bright bluish violet");
		insert(lego_127, 220, 188, 129, "Gold");
		insert(lego_128, 174, 122, 89, "Dark nougat");
		insert(lego_131, 156, 163, 168, "Silver");
		insert(lego_133, 213, 115, 61, "Neon orange");
		insert(lego_134, 216, 221, 86, "Neon green");
		insert(lego_135, 116, 134, 156, "Sand blue");
		insert(lego_136, 135, 124, 144, "Sand violet");
		insert(lego_137, 224, 152, 100, "Medium orange");
		insert(lego_138, 149, 138, 115, "Sand yellow");
		insert(lego_140, 32, 58, 86, "Earth blue");
		insert(lego_141, 39, 70, 44, "Earth green");
		insert(lego_143, 207, 226, 247, "Tr. Flu. Blue");
		insert(lego_145, 121, 136, 161, "Sand blue metallic");
		insert(lego_146, 149, 142, 163, "Sand violet metallic");
		insert(lego_147, 147, 135, 103, "Sand yellow metallic");
		insert(lego_148, 87, 88, 87, "Dark grey metallic");
		insert(lego_149, 22, 29, 50, "Black metallic");
		insert(lego_150, 171, 173, 172, "Light grey metallic");
		insert(lego_151, 120, 144, 129, "Sand green");
		insert(lego_153, 149, 121, 118, "Sand red");
		insert(lego_154, 123, 46, 47, "Dark red");
		insert(lego_157, 255, 246, 123, "Tr. Flu. Yellow");
		insert(lego_158, 225, 164, 194, "Tr. Flu. Red");
		insert(lego_168, 117, 108, 98, "Gun metallic");
		insert(lego_176, 151, 105, 91, "Red flip/flop");
		insert(lego_178, 180, 132, 85, "Yellow flip/flop");
		insert(lego_179, 137, 135, 136, "Silver flip/flop");
		insert(lego_180, 215, 169, 75, "Curry");
		insert(lego_190, 249, 214, 46, "Fire Yellow");
		insert(lego_191, 232, 171, 45, "Flame yellowish orange");
		insert(lego_192, 105, 64, 39, "Reddish brown");
		insert(lego_193, 207, 96, 36, "Flame reddish orange");
		insert(lego_194, 163, 162, 164, "Medium stone grey");
		insert(lego_195, 70, 103, 164, "Royal blue");
		insert(lego_196, 35, 71, 139, "Dark Royal blue");
		insert(lego_198, 142, 66, 133, "Bright reddish lilac");
		insert(lego_199, 99, 95, 97, "Dark stone grey");
		insert(lego_200, 130, 138, 93, "Lemon metalic");
		insert(lego_208, 229, 228, 222, "Light stone grey");
		insert(lego_209, 176, 142, 68, "Dark Curry");
		insert(lego_210, 112, 149, 120, "Faded green");
		insert(lego_211, 121, 181, 181, "Turquoise");
		insert(lego_212, 159, 195, 233, "Light Royal blue");
		insert(lego_213, 108, 129, 183, "Medium Royal blue");
		insert(lego_216, 143, 76, 42, "Rust");
		insert(lego_217, 124, 92, 69, "Brown");
		insert(lego_218, 150, 112, 159, "Reddish lilac");
		insert(lego_219, 107, 98, 155, "Lilac");
		insert(lego_220, 167, 169, 206, "Light lilac");
		insert(lego_221, 205, 98, 152, "Bright purple");
		insert(lego_222, 228, 173, 200, "Light purple");
		insert(lego_223, 220, 144, 149, "Light pink");
		insert(lego_224, 240, 213, 160, "Light brick yellow");
		insert(lego_225, 235, 184, 127, "Warm yellowish orange");
		insert(lego_226, 253, 234, 140, "Cool yellow");
		insert(lego_232, 125, 187, 221, "Dove blue");
		insert(lego_268, 52, 43, 117, "Medium lilac");

		insertPaletteItem(lego_1);
		insertPaletteItem(lego_208);
		insertPaletteItem(lego_194);
		insertPaletteItem(lego_199);
		insertPaletteItem(lego_26);
		insertPaletteItem(lego_21);
		insertPaletteItem(lego_24);
		insertPaletteItem(lego_226);
		insertPaletteItem(lego_23);
		insertPaletteItem(lego_107);
		insertPaletteItem(lego_102);
		insertPaletteItem(lego_11);
		insertPaletteItem(lego_45);
		insertPaletteItem(lego_135);
		insertPaletteItem(lego_106);
		insertPaletteItem(lego_105);
		insertPaletteItem(lego_141);
		insertPaletteItem(lego_28);
		insertPaletteItem(lego_37);
		insertPaletteItem(lego_119);
		insertPaletteItem(lego_29);
		insertPaletteItem(lego_151);
		insertPaletteItem(lego_38);
		insertPaletteItem(lego_192);
		insertPaletteItem(lego_104);
		insertPaletteItem(lego_9);
		insertPaletteItem(lego_101);
		insertPaletteItem(lego_5);
		insertPaletteItem(lego_153);
		insertPaletteItem(lego_217);
		insertPaletteItem(lego_18);
		insertPaletteItem(lego_125);

		generatePaletteMap();
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.

namespace RBX
{
	BrickColor::BrickMap& BrickColor::BrickMap::singleton()
	{
		static BrickMap map;
		return map;
	}
}

namespace RBX
{
	const std::vector<BrickColor>& BrickColor::colorPalette()
	{
		return BrickMap::singleton().colorPalette;
	}

	unsigned BrickColor::getClosestPaletteIndex() const
	{
		return BrickMap::singleton().paletteMap[number];
	}

	BrickColor BrickColor::parse(const char* name)
	{
		std::map<enum Number, std::string>::const_iterator iter = BrickMap::singleton().map3.begin();
		std::map<enum Number, std::string>::const_iterator end = BrickMap::singleton().map3.end();

		for (; iter != end; iter++)
		{
			if (iter->second == name)
				return BrickColor(iter->first);
		}

		return BrickColor(lego_194);
	}

	BrickColor BrickColor::random()
	{
		int index = G3D::iRandom(0, (int)BrickMap::singleton().colorPalette.size() - 1);
		return BrickMap::singleton().colorPalette[index];
	}

	BrickColor BrickColor::closest(G3D::Color3 color)
	{
		G3D::Color4 c4;
		c4.r = color.r;
		c4.g = color.g;
		c4.b = color.b;

		return closest(c4);
	}

	BrickColor BrickColor::closest(G3D::Color4 color)
	{
		float closestDistance = 10000.0f;
		Number number = lego_194;

		std::map<enum Number, G3D::Color4>::iterator iter = BrickMap::singleton().map2.begin();
		std::map<enum Number, G3D::Color4>::iterator end = BrickMap::singleton().map2.end();

		for (; iter != end; iter++)
		{
			float distance = fabs(iter->second.r - color.r);
			distance += fabs(iter->second.g - color.g);
			distance += fabs(iter->second.b - color.b);

			if (distance < closestDistance)
			{
				number = iter->first;
				if (distance == 0.0f)
					break;
				closestDistance = distance;
			}
		}

		return BrickColor(number);
	}

	BrickColor::BrickColor(int number)
	{
		std::map<enum Number, G3D::Color4uint8>::iterator it = BrickMap::singleton().map1.find((Number)number);
		if (it != BrickMap::singleton().map1.end())
			this->number = it->first;
		else
			this->number = lego_194;
	}

	const std::string& BrickColor::name() const
	{
		return BrickMap::singleton().map3.find(number)->second;
	}

	G3D::Color4 BrickColor::color4() const
	{
		return BrickMap::singleton().map2.find(number)->second;
	}

}

typedef boost::shared_ptr<RBX::Instance> InstancePtr;
typedef boost::function1<void, InstancePtr, std::allocator<void> > InstanceFn1;
typedef boost::slot<boost::function<void(InstancePtr)> > InstanceSlot;

#define INST(C) 	typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::C, InstancePtr>, 		boost::_bi::list2<boost::_bi::value<RBX::C*>, boost::arg<1> > > C##Bind; 	template void InstanceFn1::assign_to<C##Bind>(const C##Bind&); 	template InstanceSlot::slot(const C##Bind&);
INST(Accoutrement)
INST(Tool)
INST(Flag)
INST(Seat)

// retry

namespace RBX
{
	template boost::shared_ptr<Reflection::Metadata::Functions> Creatable<Instance>::create<Reflection::Metadata::Functions>();

}

typedef boost::_bi::bind_t<std::string, std::string (__cdecl *)(std::string),
	boost::_bi::list1<boost::_bi::value<std::string> > > StringBind;

template class std::_Vector_const_iterator<RBX::BrickColor,std::allocator<RBX::BrickColor> >;
template class std::_Vector_iterator<RBX::BrickColor,std::allocator<RBX::BrickColor> >;
template class std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> >;
template class std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4uint8> >;
template class std::allocator<std::pair<enum RBX::BrickColor::Number const ,std::string > >;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::BrickColor> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4uint8> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<enum RBX::BrickColor::Number const ,std::string > > >;
template class std::_Vector_val<RBX::BrickColor,std::allocator<RBX::BrickColor> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,G3D::Color4,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,G3D::Color4uint8,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4uint8> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,int,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<enum RBX::BrickColor::Number,std::string,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,std::string > >,0> >::_Node *>;
template class std::map<enum RBX::BrickColor::Number,G3D::Color4,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> > >;
template class std::map<enum RBX::BrickColor::Number,int,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> > >;
template class std::_Tree<std::_Tmap_traits<enum RBX::BrickColor::Number,G3D::Color4,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4> >,0> >;
template class std::_Tree<std::_Tmap_traits<enum RBX::BrickColor::Number,G3D::Color4uint8,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,G3D::Color4uint8> >,0> >;
template class std::_Tree<std::_Tmap_traits<enum RBX::BrickColor::Number,int,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> >,0> >;
template class std::_Tree<std::_Tmap_traits<enum RBX::BrickColor::Number,std::string,std::less<enum RBX::BrickColor::Number>,std::allocator<std::pair<enum RBX::BrickColor::Number const ,std::string > >,0> >;
template class std::allocator<std::pair<enum RBX::BrickColor::Number const ,int> >;
template class std::vector<RBX::BrickColor,std::allocator<RBX::BrickColor> >;
template class boost::_bi::bind_t<std::string,std::string (__cdecl*)(std::string),boost::_bi::list1<boost::_bi::value<std::string > > >;
template class boost::_bi::bind_t<std::string,std::string (__cdecl*)(std::string),boost::_bi::list1<boost::_bi::value<std::string > > >;
template class boost::detail::function::void_function_obj_invoker0<boost::_bi::bind_t<std::string,std::string (__cdecl*)(std::string),boost::_bi::list1<boost::_bi::value<std::string > > >,void>;
template class RBX::Reflection::BoundFuncDesc<RBX::RunService,void(void),0>;
template void boost::function0<void, std::allocator<void> >::assign_to<StringBind>(const StringBind&);

// ---- merged from FlagStandAffixFlag.cpp ----
namespace RBX
{
	char sFlagStand[] = "FlagStand"; // 0095be6c (doDeclare 005bf8e0, classDescriptor 005c38f0, constructor setName)

	static Reflection::PropDescriptor<FlagStand, BrickColor> prop_Color("TeamColor", "Data", &FlagStand::getTeamColor,
	    &FlagStand::setTeamColor, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::SignalDesc<FlagStand, void(boost::shared_ptr<Instance>)> event_FlagCaptured(
	    "FlagCaptured", "Player");

	BrickColor FlagStand::getTeamColor() const
	{
		return teamColor;
	}

	FlagStand::FlagStand()
	{
		setName(sFlagStand);
	}

	Flag* FlagStand::GetFlag()
	{
		Primitive* primitive = getPrimitive();

		for (RigidJoint* current = primitive->getFirstRigid(); current != NULL;
		    current = primitive->getNextRigid(current))
		{
			for (int i = 0; i < 2; i++)
			{
				Flag* flag = dynamic_cast<Flag*>(PartInstance::fromPrimitive(current->getPrimitive(i))->getParent());
				if (flag)
					return flag;
			}
		}

		return NULL;
	}

	void FlagStand::AffixFlag(Flag* flag)
	{
		if (GetFlag())
			return;

		flag->setParent(getParent());
		PartInstance* handle = flag->getHandle();
		if (!handle)
			return;

		handle->setCoordinateFrame(G3D::CoordinateFrame());

		G3D::Vector3 position = getLocation().translation;
		position.y += 0.5f;
		handle->moveToPoint(position);
		handle->join();
	}

	void FlagStand::setTeamColor(BrickColor color)
	{
		teamColor = color;
		raisePropertyChanged(PartInstance::prop_Color);
	}

	// INFERRED: FlagStand.h defines RegisterFlagStand / UnregisterFlagStand inline in the class
	inline void FlagStandService::RegisterFlagStand(FlagStand* flagStand)
	{
		flagStands.push_back(flagStand);
	}

	inline void FlagStandService::UnregisterFlagStand(FlagStand* flagStand)
	{
		flagStands.remove(flagStand);
	}

	void FlagStand::onEvent_standTouched(boost::shared_ptr<Instance> other)
	{
		Instance* character = other->getParent();
		if (!Humanoid::modelIsCharacter(character))
			return;

		Flag* flag = character->findFirstChildOfType<Flag>();
		if (!flag)
			return;

		Network::Player* player = Network::Players::getPlayerFromCharacter(character);
		if (!player)
			return;
		if (player->getNeutral())
			return;

		if (player->getTeamColor() == getTeamColor() && flag->getTeamColor() != getTeamColor())
		{
			event_FlagCaptured.fire(this, shared_from(player));

			FlagStandService* flagStandService = ServiceProvider::create<FlagStandService>(this);
			FlagStand* stand = flagStandService->FindClosestEmptyStandForFlag(flag);
			if (stand)
				stand->AffixFlag(flag);
		}
	}

	void FlagStand::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider == NULL)
		{
			FlagStandService* flagStandService = newProvider ? newProvider->create<FlagStandService>() : NULL;
			flagStandService->RegisterFlagStand(this);

			standTouched =
			    PartInstance::event_Touched.connect(this, boost::bind(&FlagStand::onEvent_standTouched, this, _1), 10);
		}

		if (newProvider == NULL)
		{
			FlagStandService* flagStandService = oldProvider ? oldProvider->create<FlagStandService>() : NULL;
			flagStandService->UnregisterFlagStand(this);

			standTouched.disconnect();
		}
	}
}

template class std::_Vector_const_iterator<RBX::Primitive const*, std::allocator<RBX::Primitive const*> >;
template class std::_Vector_iterator<RBX::Primitive const*, std::allocator<RBX::Primitive const*> >;

// ---- merged from EnumDescriptorsCRenderSettings.cpp ----
namespace RBX
{
	namespace Reflection
	{
		// 00447060
		template<>
		EnumDesc<CRenderSettings::AASamples>::EnumDesc()
		    : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
		{
			addPair(CRenderSettings::NONE, "None");
			addPair(CRenderSettings::AA4, "4");
			addPair(CRenderSettings::AA8, "8");
		}

		// 004471e0
		template<>
		EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc()
		    : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
		{
			addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
			addPair(CRenderSettings::Direct3D11, "OpenGL stable");
			addPair(CRenderSettings::Direct3D9, "Direct3D experimental");
			addPair(CRenderSettings::OpenGL, "OpenGL experimental");
			addPair(CRenderSettings::NoGraphics, "No Graphics");
		}

		// 00447380
		template<>
		EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc()
		    : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
		{
			addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
			addPair(CRenderSettings::FrameRateManagerOn, "On");
			addPair(CRenderSettings::FrameRateManagerOff, "Off");
		}

		// 00447500: Off is added before On.
		template<>
		EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc()
		    : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
		{
			addPair(CRenderSettings::AntialiasingAuto, "Automatic");
			addPair(CRenderSettings::AntialiasingOff, "Off");
			addPair(CRenderSettings::AntialiasingOn, "On");
		}

		// 00447680
		template<>
		EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
		{
			addPair(CRenderSettings::BevelModeAuto, "Automatic");
			addPair(CRenderSettings::BevelModeOn, "On");
			addPair(CRenderSettings::BevelModeOff, "Off");
		}

		// 00447800
		template<>
		EnumDesc<CRenderSettings::ShadowMode>::EnumDesc()
		    : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
		{
			addPair(CRenderSettings::ShadowModeAuto, "Automatic");
			addPair(CRenderSettings::ShadowModeOn, "On");
			addPair(CRenderSettings::ShadowModeOff, "Off");
		}

		// 0064d750
		template<>
		EnumDesc<SurfaceType>::EnumDesc() : EnumDescriptor("SurfaceType", typeid(SurfaceType))
		{
			addPair(NO_SURFACE, "Smooth");
			addPair(GLUE, "Glue");
			addPair(WELD, "Weld");
			addPair(STUDS, "Studs");
			addPair(INLET, "Inlet");
			addPair(SPAWN_deprecated, "Spawn");
			addPair(ROTATE, "Hinge");
			addPair(ROTATE_V, "Motor");
			addPair(ROTATE_P, "SteppingMotor");
			addLegacyName("Bumps", GLUE);
		}

	}
}

// Without the RenderStatsItem constructor (it needs CRobloxWnd::RenderStatsItem in CRobloxView.h) the bound-item
// instances it uses are requested explicitly; in the pending build they are implicit instances of the constructor's
// createBoundChildItem<G3D::Stopwatch> / <int> calls.
namespace RBX
{
	namespace Stats
	{
		template class TypedStatsItem<G3D::Stopwatch>; // vtable 0081a08c, ctor 0045ecc0, update 0045ee30
		template class TypedStatsItem<int>;            // vtable 0081a154, ctor 0045eef0, update 0045eff0
		template Item* Item::createBoundChildItem<G3D::Stopwatch>(const char*, const G3D::Stopwatch&); // 0045f120
		template Item* Item::createBoundChildItem<int>(const char*, const int&);                       // 0045f230
	}

	template boost::shared_ptr<Stats::TypedStatsItem<G3D::Stopwatch> > Creatable<Instance>::create<
	    Stats::TypedStatsItem<G3D::Stopwatch>, const G3D::Stopwatch*>(const G3D::Stopwatch*); // 0045f020
	template boost::shared_ptr<Stats::TypedStatsItem<int> > Creatable<Instance>::create<Stats::TypedStatsItem<int>,
	    const int*>(const int*); // 0045f0a0
}

template class boost::_bi::list1<boost::_bi::value<G3D::Stopwatch const*> >;
template class boost::_bi::list1<boost::_bi::value<int const*> >;
template class boost::_bi::value<G3D::Stopwatch const*>;
template class boost::_bi::value<int const*>;
template class boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >;
template class boost::function0<int, std::allocator<boost::function_base> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >;

// ---- merged from BoostSlotSignalDescImplVector3.cpp ----
typedef RBX::Reflection::SignalDescImpl<1, void(G3D::Vector3)>::GenericSlotAdapter F;

// INFERRED: VS2008 C2770 on explicit ctor instantiation; implicit instantiation via unreferenced helper (dropped by /OPT:REF)
void c2770_FunctorInst_00638e60_1(F g)
{
	boost::function1<void, G3D::Vector3, std::allocator<void> > f(g);
}

extern "C" int __fastcall fn_0040a1c0(void* self, int unusedEdx, int a1, int a2, int a3);

// INFERRED: layout from disassembly; vector of dwords at +0x10/+0x14, iteration-state pointer at +0x1c
struct IterState
{
	unsigned index;
	unsigned count;
	void* saved;
};

struct Obj40a530
{
	char pad0[0x10];
	int* begin;
	int* end;
	char pad18[4];
	IterState* iter;
};

extern "C" void __fastcall fn_0040a530(Obj40a530* self, int unusedEdx, int a1, int a2)
{
	IterState st;
	st.index = 0;
	st.count = (unsigned)(self->end - self->begin);
	st.saved = self->iter;
	self->iter = &st;
	if (st.count != 0)
	{
		do
		{
			fn_0040a1c0(self, 0, a1, a2, self->begin[st.index]);
			++st.index;
		} while (st.index < st.count);
	}
	self->iter = (IterState*)st.saved;
}

extern "C" char g_0080ba94[];
extern "C" char g_0080baa4[];
extern "C" char g_0080bab4[];
extern "C" char g_0080bac4[];
extern "C" char g_0080bad4[];
extern "C" char g_0080bae4[];
extern "C" char g_0080baf4[];
extern "C" char g_0080bafc[];
extern "C" char g_0080bb04[];
extern "C" char g_0080bb14[];

// INFERRED: object with vtable-like pointer slots at 0x00,0x10,0x14,0x20,0x24,0x44,0x64,0x84,0xa4,0xc4;
// file-local layout, matches the server-verified analog.
struct Local_0040a6c0
{
	char pad0[0x10];
	void* p10;
	void* p14;
	char pad18[0x8];
	void* p20;
	void* p24;
	char pad28[0x1c];
	void* p44;
	char pad48[0x1c];
	void* p64;
	char pad68[0x1c];
	void* p84;
	char pad88[0x1c];
	void* pa4;
	char pada8[0x1c];
	void* pc4;
};

// INFERRED: original is __thiscall (ecx = this) but the target ends in a plain jmp with no stack args;
// __fastcall self-in-ecx is the cdecl-compatible form the checker requires.
extern "C" void fn_0040a0e0();
extern "C" int g_0096c39c;

extern "C" void __cdecl fn_0040a6c0(Local_0040a6c0* self)
{
	*(void**)self = (void*)(unsigned)g_0080bb14;
	self->p10 = (void*)(unsigned)g_0080bb04;
	self->p14 = (void*)(unsigned)g_0080bafc;
	self->p20 = (void*)(unsigned)g_0080baf4;
	self->p24 = (void*)(unsigned)g_0080bae4;
	self->p44 = (void*)(unsigned)g_0080bad4;
	self->p64 = (void*)(unsigned)g_0080bac4;
	self->p84 = (void*)(unsigned)g_0080bab4;
	self->pa4 = (void*)(unsigned)g_0080baa4;
	self->pc4 = (void*)(unsigned)g_0080ba94;
	g_0096c39c = 0;
	fn_0040a0e0();
}

// Reconstruction of boost::signal1<void, shared_ptr<Instance>, ...>::connect(const slot_type&, connect_position).
// No native headers were available to include, so this file uses file-local layout structs.
// The stack layout could not be fully resolved from the disassembly, so several parts are guesses (marked INFERRED).

// INFERRED: layout of the slot's shared data block (data_t); +0x1c -> object with a flag at +8.
struct SlotActiveInfo
{
	int pad0;
	int pad1;
	int connectedFlag; // +8
};

struct SlotData
{
	char pad[0x1c];
	SlotActiveInfo* active; // +0x1c
};

// INFERRED: slot = slot_base (shared_ptr<data_t>) followed by the boost::function at +8
struct SlotType
{
	SlotData* data;  // +0
	void* dataCount; // +4
	int function;    // +8: boost::function<void(shared_ptr<Instance>)>
};

// INFERRED: result connection written at +4/+8/+0xc of the first stack argument
struct ConnectionRet
{
	int pad;
	void* px;
	void* pn;
	bool controlling;
};
// INFERRED: signal object whose first member is the impl pointer
struct SignalImpl;

struct SignalType
{
	SignalImpl* impl;
};

struct SharedPtrPair
{
	void* px;
	void* pn;
};

struct AnyHolder
{ // boost::any
	void* content;
};

struct StoredGroup
{ // INFERRED: 3 dwords zeroed (group_key: enum + optional<int>)
	int a;
	int b;
	int c;
};

// boost::any::any(const boost::function<void(float,float)>&) in the symbol; used here for the slot function
extern "C" AnyHolder* __fastcall fn_0048e110(AnyHolder* self, int unusedEdx, void* function);
// slot_base::get_data() const -> shared_ptr<data_t>
extern "C" SharedPtrPair* __fastcall fn_004915b0(SlotType* self, int unusedEdx, SharedPtrPair* ret);
// signal_base_impl::connect_slot(...)
extern "C" void __fastcall fn_0056a900(
    SignalImpl* self, int unusedEdx, ConnectionRet* ret, void* groupArg, StoredGroup* group);

extern "C" ConnectionRet* __fastcall fn_0048e170(
    SignalType* self, int unusedEdx, ConnectionRet* ret, SlotType* in_slot, int at)
{
	// if (!in_slot.is_active()) return connection();
	SlotActiveInfo* a = in_slot->data->active;
	if (a == 0 || a->connectedFlag == 0)
	{
		ret->px = 0;
		ret->pn = 0;
		ret->controlling = false;
		return ret;
	}

	AnyHolder slotFunction;
	fn_0048e110(&slotFunction, 0, &in_slot->function);

	SharedPtrPair data;
	fn_004915b0(in_slot, 0, &data);

	StoredGroup group;
	group.a = 0;
	group.b = 0;
	group.c = 0;

	fn_0056a900(self->impl, 0, ret, &in_slot, &group);
	// temporaries (shared_ptr<data_t> release, any delete) are destroyed here by the compiler
	return ret;
}

// INFERRED: this looks like a boost::function functor manager for an 8-byte,
// trivially copyable functor stored in the function buffer.
// op 0 = clone, 1 = destroy (no-op), 2 = check type, 3 = get type.

// INFERRED: the type_info object at 0x00940b90 is referenced as an external symbol.
extern "C" const std::type_info ti_00940b90;

struct fn_buf_004d77b0
{
	union {
		struct
		{
			unsigned int a;
			unsigned int b;
		} data;

		const std::type_info* type;
		const void* obj_ptr;
	};
};

extern "C" void fn_004d77b0(const fn_buf_004d77b0* in, fn_buf_004d77b0* out, int op)
{
	if (op == 3)
	{
		out->type = &ti_00940b90;
		return;
	}
	if (op == 0)
	{
		if (out)
		{
			out->data.a = in->data.a;
			out->data.b = in->data.b;
		}
		return;
	}
	if (op == 1)
		return;
	// check type
	bool same = (*out->type == ti_00940b90);
	out->obj_ptr = same ? (const void*)in : (const void*)0;
}

// INFERRED: fn_006a0920 is an allocator (operator new style); only the size is pushed.
extern "C" void* __fastcall fn_004d7a10(void* self, int unusedEdx, int a1);

// INFERRED: the code does `new T(this + 8)`, where T is a 0x28-byte object, and returns null if allocation fails.
extern "C" void* __fastcall fn_004d7a80(char* self, int unusedEdx)
{
	void* mem = ::operator new(0x28);
	if (mem)
	{
		return fn_004d7a10(mem, 0, (int)(self + 8));
	}
	return 0;
}
