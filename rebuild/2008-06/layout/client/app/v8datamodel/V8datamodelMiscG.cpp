// Isolated ABI trial. Requires the 2008 property descriptor candidate header;
// do not include in the live client until descriptor construction and slots agree.
#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8tree/Instance.h"

void RBX::HistoryItem::captureProperty(const Reflection::PropertyDescriptor* property)
{
    if (property->isReadOnly()) return;
    if (property->isWriteOnly()) return;
    Reflection::Value value;
    property->getVariant(object.get(), value);
    const Reflection::PropertyDescriptor* key = property;
    properties[key] = value;
}

void RBX::HistoryItem::applyProperty(
    const std::pair<const Reflection::PropertyDescriptor*, Reflection::Value>& property)
{
    property.first->setVariant(object.get(), property.second);
}

static __forceinline RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
    RBX::HistoryRecord::iterator it = record->find(instance);
    return it != record->end() ? &it->second : NULL;
}

void RBX::HistoryItem::unplayProperty(
    const std::pair<const Reflection::PropertyDescriptor*, Reflection::Value>& property)
{
    bool isParent = property.first == &Instance::propParent;
    std::list<HistoryRecord*>::iterator it = service->backward;
    while (it != service->history.begin()) {
        --it;
        HistoryItem* item = findHistoryItem(*it, object.get());
        if (item) {
            std::map<const Reflection::PropertyDescriptor*, Reflection::Value>::iterator found = item->properties.find(property.first);
            if (found != item->properties.end()) {
                std::pair<const Reflection::PropertyDescriptor* const, Reflection::Value> value = *found;
                value.first->setVariant(item->object.get(), value.second);
                return;
            }
            if (isParent && item->kind == 1) {
                object->setParent(item->parent.get());
                return;
            }
        }
    }
}

// 00490450 ??$create@VTeams@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VTeams@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Teams.h"
#include "util/Object.h"

template boost::shared_ptr<RBX::Teams> RBX::Creatable<RBX::Instance>::create<RBX::Teams>();

// 004949f0 ?create@Creator@?$FactoryProduct@VShirt@RBX@@VClothing@2@$1?sShirt@2@3QBDB@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@boost@@: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Clothing.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Shirt, RBX::Clothing, RBX::sShirt>::Creator::create() const;

#include "v8datamodel/Selection.h"
#include <boost/shared_ptr.hpp>

namespace RBX {

// INFERRED: the disassembly calls the Clothing ctor (0x5d5700) and the
// shared_ptr<Script> ctor with Creatable<Instance>::Deleter (0x48f650).
// Both are most likely identical-code-folded with the Selection equivalents,
// so this uses the vendor form that builds a Selection.
// INFERRED: Instance.h is not at v8datamodel/Instance.h, so only Selection.h
// is included and it is assumed to pull in Instance and Creatable.
template<>
template<>
boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>()
{
    return boost::shared_ptr<Selection>(new Selection(), Deleter());
}

}

namespace RBX
{
	// INFERRED: the DescribedCreatable<Clothing, CharacterAppearance, sClothing> base constructor (0x5d5270),
	// the vtable stores and the default construction of outfit1 / outfit2 (std::string plus Name::getNullName())
	// are all emitted implicitly by the compiler. Only the body is explicit:
	// a temporary std::string("Clothing") is passed to Instance::setName (0x55af90).
	Clothing::Clothing()
	{
		setName("Clothing");
	}
}

// 005d4640: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/PartInstance.h"
#include "util/Name.h"

namespace RBX {

PartInstance* __thiscall Clothing::getLeftLeg()
{
	boost::shared_ptr<PartInstance> leg;
	if (getParent())
		leg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Leg"));
	return leg.get();
}

}

// 004901e0 ??$create@VSkin@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VSkin@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)

template boost::shared_ptr<RBX::Skin> RBX::Creatable<RBX::Instance>::create<RBX::Skin>();
