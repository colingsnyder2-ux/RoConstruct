// ChangeHistoryService.cpp
// Undo and redo service: records property and parent changes and replays them.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ChangeHistoryService.h"

// INFERRED: names from BoundFuncDesc N=0 registrations at 007f40b0 ("GetCanUndo",
#include "reflection/reflection.h"
#include "reflection/type.h"
#include <string>
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8tree/Instance.h"
#include "security/SecurityContext.h"
#include <boost/bind.hpp>
#include <boost/checked_delete.hpp>
#include <algorithm>
#include <deque>
#include <stdexcept>
#include "v8datamodel/Lighting2008.h"
#include "util/Name.h"
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Object.h"
#include "v8datamodel/DataModel.h"
#include "util/Http.h"
#include "util/Object.inl"

// Returns whether undo is possible and the name of the step.
RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanUndo()
{
	std::string text;
	if (enabled && queryUnplay(text, 0))
	{
		RBX::Reflection::Tuple values(2);
		bool flag = true;
		values.values[0] = flag;
		values.values[1].set(text);
		return values;
	}
	else
	{
		RBX::Reflection::Tuple values(1);
		bool flag = false;
		values.values[0] = flag;
		return values;
	}
}

// Returns whether redo is possible and the name of the step.
RBX::Reflection::Tuple RBX::ChangeHistoryService::getCanRedo()
{
	std::string text;
	if (enabled && queryPlay(text, 0))
	{
		RBX::Reflection::Tuple values(2);
		bool flag = true;
		values.values[0] = flag;
		values.values[1].set(text);
		return values;
	}
	else
	{
		RBX::Reflection::Tuple values(1);
		bool flag = false;
		values.values[0] = flag;
		return values;
	}
}

// INFERRED: object names (not in the binary).
namespace RBX
{
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanUndo(
	    &ChangeHistoryService::getCanUndo, "GetCanUndo",
	    Reflection::FunctionDescriptor::AnyCaller); // 00975a88 (007f40b0)
	static Reflection::BoundFuncDesc<ChangeHistoryService, Reflection::Tuple(), 0> desc_GetCanRedo(
	    &ChangeHistoryService::getCanRedo, "GetCanRedo",
	    Reflection::FunctionDescriptor::AnyCaller); // 00975b08 (007f40e0)
}

// INFERRED: RBX::ChangeHistoryService::setWaypoint (INFERRED name for 0058c540 from its body)

void RBX::ChangeHistoryService::setWaypoint(std::string name)
{
	commit(name.c_str());
}

typedef std::pair<const RBX::Reflection::PropertyDescriptor*, RBX::Reflection::Value> HistoryPropertyArg;

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}

static __forceinline RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
	RBX::HistoryRecord::iterator it = record->find(instance);
	return it != record->end() ? &it->second : NULL;
}

RBX::HistoryItem::HistoryItem(ChangeHistoryService* owner, boost::shared_ptr<Instance> instance)
    : service(owner),
      object(instance),
      kind(0)
{
}

// Returns the record's entry for an instance, creating it if needed.
RBX::HistoryItem* RBX::HistoryRecord::get(boost::shared_ptr<Instance> instance)
{
	iterator it = find(instance.get());
	if (it == end())
		it = insert(std::pair<Instance*, HistoryItem>(instance.get(), HistoryItem(service, instance))).first;
	return &it->second;
}

RBX::HistoryRecord::HistoryRecord(ChangeHistoryService* owner) : service(owner) {}

// Saves a property's current value unless it is read or write only.
void RBX::HistoryItem::captureProperty(const Reflection::PropertyDescriptor* property)
{
	if (property->isReadOnly())
		return;
	if (property->isWriteOnly())
		return;
	Reflection::Value value;
	property->getVariant(object.get(), value);
	const Reflection::PropertyDescriptor* key = property;
	properties[key] = value;
}

// Clears saved state and marks the instance as removed.
void RBX::HistoryItem::reset()
{
	parent.reset();
	properties.clear();
	kind = kind == 1 ? 0 : 3;
}

// Records a changed property and updates the entry's change kind.
void RBX::HistoryItem::update(const Reflection::PropertyDescriptor* property)
{
	captureProperty(property);
	if (kind != 1)
	{
		kind = 2;
		return;
	}
	if (property == &Instance::propParent)
		parent = shared_from(object->getParent());
}

// Snapshots all properties and the parent of a newly added instance.
void RBX::HistoryItem::captureAll()
{
	std::for_each(object->properties_begin(), object->properties_end(), boost::bind(&HistoryItem::capture, this, _1));
	parent = shared_from(object->getParent());
	kind = 1;
}

// Saves one property, except the parent.
void RBX::HistoryItem::capture(const Reflection::Property& property)
{
	const Reflection::PropertyDescriptor* descriptor = &property.getDescriptor();
	if (descriptor != &Instance::propParent)
		captureProperty(descriptor);
}

// Redoes this change by reapplying saved values or parent.
void RBX::HistoryItem::play()
{
	switch (kind)
	{
	case 1:
		std::for_each(properties.begin(), properties.end(), boost::bind(&HistoryItem::applyProperty, this, _1));
		object->setParent(parent.get());
		break;
	case 2:
		std::for_each(properties.begin(), properties.end(), boost::bind(&HistoryItem::applyProperty, this, _1));
		break;
	case 3:
		object->setParent(NULL);
		break;
	}
}

// Finds an instance's entry in a record, or null.
static __forceinline RBX::HistoryItem* lookup(RBX::HistoryRecord* record, RBX::Instance* object)
{
	RBX::HistoryRecord::iterator it = record->find(object);
	if (it == record->end())
		return NULL;
	return &it->second;
}

// Undoes this change using values from earlier history records.
void RBX::HistoryItem::unplay()
{
	std::deque<HistoryItem*> pending;
	std::list<HistoryRecord*>::iterator it = service->backward;
	while (it != service->history.begin())
	{
		--it;
		HistoryItem* item = lookup(*it, object.get());
		if (item)
		{
			if (item->kind == 1)
			{
				item->play();
				break;
			}
			pending.push_back(item);
		}
	}
	while (!pending.empty())
	{
		pending.back()->play();
		pending.pop_back();
	}
}

void RBX::HistoryItem::applyProperty(const HistoryPropertyArg& property)
{
	property.first->setVariant(object.get(), property.second);
}

// Restores one property to its latest earlier recorded value.
void RBX::HistoryItem::unplayProperty(const HistoryPropertyArg& property)
{
	bool isParent = property.first == &Instance::propParent;
	std::list<HistoryRecord*>::iterator it = service->backward;
	while (it != service->history.begin())
	{
		--it;
		HistoryItem* item = findHistoryItem(*it, object.get());
		if (item)
		{
			std::map<const Reflection::PropertyDescriptor*, Reflection::Value>::iterator found =
			    item->properties.find(property.first);
			if (found != item->properties.end())
			{
				std::pair<const Reflection::PropertyDescriptor* const, Reflection::Value> value = *found;
				value.first->setVariant(item->object.get(), value.second);
				return;
			}
			if (isParent && item->kind == 1)
			{
				object->setParent(item->parent.get());
				return;
			}
		}
	}
}

void RBX::HistoryRecord::play()
{
	for (iterator it = begin(); it != end(); ++it)
		it->second.play();
}

// Undoes every change in this record.
void RBX::HistoryRecord::unplay()
{
	for (iterator it = begin(); it != end(); ++it)
	{
		HistoryItem& item = it->second;
		switch (item.kind)
		{
		case 1:
			item.object->setParent(NULL);
			break;
		case 2:
			std::for_each(
			    item.properties.begin(), item.properties.end(), boost::bind(&HistoryItem::unplayProperty, &item, _1));
			break;
		case 3:
			item.unplay();
			break;
		}
	}
}

RBX::HistoryItem::HistoryItem() : kind(0) {}

void RBX::HistoryItem::mergeProperty(const HistoryPropertyArg& property)
{
	properties[property.first] = property.second;
}

// Returns true if the record holds no effective changes.
bool RBX::HistoryRecord::empty()
{
	iterator last = end();
	for (iterator it = begin(); it != last; ++it)
	{
		if (it->second.kind != 0)
			return false;
	}
	return true;
}

// Folds a later record's changes into this one.
void RBX::HistoryRecord::merge(HistoryRecord* source)
{
	iterator last = source->end();
	for (iterator it = source->begin(); it != last; ++it)
	{
		const HistoryItem& value = it->second;
		HistoryItem* destination = findHistoryItem(this, value.object.get());
		if (destination)
		{
			if (value.kind == 3)
			{
				Instance* key = value.object.get();
				erase(find(key));
			}
			else
			{
				if (value.parent)
					destination->parent = value.parent;
				std::for_each(value.properties.begin(), value.properties.end(),
				    boost::bind(&HistoryItem::mergeProperty, destination, _1));
			}
		}
		else
		{
			Instance* key = value.object.get();
			(*this)[key] = value;
		}
	}
}

// Closes the current record as a named history step.
void RBX::ChangeHistoryService::commit(const char* name)
{
	if (enabled)
	{
		prepare();
		if (current && !current->empty())
		{
			current->name = name;
			history.push_back(current);
			forward = history.end();
			backward = --history.end(); // 0058c2c0 calls list iterator operator-- (004962b0)
			current = new HistoryRecord(this);
		}
	}
}

// Drops redo steps and trims history to a small fixed number of records.
void RBX::ChangeHistoryService::prepare()
{
	if (enabled)
	{
		if (forward != history.end())
		{
			history.erase(forward, history.end());
			forward = history.end();
			backward = --history.end();
		}
		while (history.size() > 10)
			mergeFirst();
	}
}

// Merges the two oldest records into one.
void RBX::ChangeHistoryService::mergeFirst()
{
	std::list<HistoryRecord*>::iterator it = history.begin();
	++it;
	(*history.begin())->merge(*it);
	if (backward == it)
		--backward;
	if (forward == it)
		++forward;
	delete *it;
	history.erase(it);
}

namespace
{
	class RestoreFlag
	{
		bool& value;
		bool previous;

	public:
		explicit RestoreFlag(bool& flag) : value(flag), previous(flag) { value = true; }

		~RestoreFlag() { value = previous; }
	};
}

// Redoes the next step, erroring if disabled, busy or at the end.
void RBX::ChangeHistoryService::play()
{
	if (playing)
		throw std::runtime_error("ChangeHistoryService is currently playing");
	if (!enabled)
		throw std::runtime_error("ChangeHistoryService is disabled");
	if (forward == history.end())
		throw std::runtime_error("Attempt to play beyond change history");
	RestoreFlag restore(playing);
	(*forward)->play();
	backward = forward;
	++forward;
}

// Undoes the previous step, erroring if disabled, busy or at the start.
void RBX::ChangeHistoryService::unplay()
{
	if (playing)
		throw std::runtime_error("ChangeHistoryService is currently playing");
	if (!enabled)
		throw std::runtime_error("ChangeHistoryService is disabled");
	if (backward == history.begin())
		throw std::runtime_error("Attempt to unplay before the change history");
	RestoreFlag restore(playing);
	(*backward)->unplay();
	forward = backward;
	--backward;
}

// Returns the name of a redo step a given number ahead, if it exists.
bool RBX::ChangeHistoryService::queryPlay(std::string& result, int count)
{
	if (!enabled)
		return false;
	std::list<HistoryRecord*>::iterator it = forward;
	for (int i = 0; i < count; ++i)
	{
		if (it == history.end())
			return false;
		++it;
	}
	if (it == history.end())
		return false;
	result = (*it)->name;
	return true;
}

// Returns the name of an undo step a given number back, if it exists.
bool RBX::ChangeHistoryService::queryUnplay(std::string& result, int count)
{
	if (!enabled)
		return false;
	std::list<HistoryRecord*>::iterator it = backward;
	for (int i = 0; i < count; ++i)
	{
		if (it == history.begin())
			return false;
		--it;
	}
	if (it == history.end())
		return false;
	if (it == history.begin())
		return false;
	result = (*it)->name;
	return true;
}

namespace RBX
{
	template<>
	Reflection::ClassDescriptor& Reflection::Described<ChangeHistoryService, sChangeHistoryService,
	    FactoryProduct<ChangeHistoryService, Instance, sChangeHistoryService> >::classDescriptor()
	{
		static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), RBX::sChangeHistoryService);
		return descriptor;
	}

	// Walks up the parents to find the service provider and returns this service.
	template<>
	ChangeHistoryService* ServiceProvider::find<ChangeHistoryService>(const Instance* context)
	{
		while (context)
		{
			if (const ServiceProvider* service = dynamic_cast<const ServiceProvider*>(context))
				return service->find<ChangeHistoryService>();
			context = context->getParent();
		}
		return NULL;
	}

	// Commits a named history step if the service exists.
	void recordCameraHistory(const char* name, const Instance* context)
	{
		ChangeHistoryService* history = ServiceProvider::find<ChangeHistoryService>(context);
		if (history)
			history->commit(name);
	}
}

RBX::ChangeHistoryService::ChangeHistoryService()
    : DescribedCreatable<ChangeHistoryService, Instance, sChangeHistoryService>(RBX::sChangeHistoryService),
      current(NULL),
      playing(false),
      enabled(false)
{
}

RBX::ChangeHistoryService::~ChangeHistoryService()
{
	delete current;
}

// Captures a newly added instance into the current record.
void RBX::ChangeHistoryService::onHistoryAdded(boost::shared_ptr<Instance> instance)
{
	if (playing)
		return;
	if (instance.get() == this)
		return;
	if (dynamic_cast<Service*>(instance.get()))
		return;
	if (current)
		current->get(instance)->captureAll();
}

// Marks a removed instance in the current record.
void RBX::ChangeHistoryService::onHistoryRemoving(boost::shared_ptr<Instance> instance)
{
	if (playing)
		return;
	if (instance.get() == this)
		return;
	if (dynamic_cast<Service*>(instance.get()))
		return;
	if (current)
		current->get(instance)->reset();
}

void RBX::ChangeHistoryService::onHistoryChanged(
    boost::shared_ptr<Instance> instance, const Reflection::PropertyDescriptor* property)
{
	if (!playing && instance.get() != this && current)
		current->get(instance)->update(property);
}

typedef std::list<RBX::HistoryRecord*>::iterator HistoryIterator;

namespace std
{
	// Applies a deleter to each history record in a range.
	template<>
	__forceinline boost::checked_deleter<RBX::HistoryRecord> for_each(
	    HistoryIterator first, HistoryIterator last, boost::checked_deleter<RBX::HistoryRecord> deleter)
	{
		_Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type begin(_CHECKED_BASE(first));
		_Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type end(_CHECKED_BASE(last));
		for (; begin != end; ++begin)
			deleter(*begin);
		return deleter;
	}
}

// Deletes all history and starts a fresh current record.
void RBX::ChangeHistoryService::reset()
{
	if (current)
	{
		delete current;
		current = new HistoryRecord(this);
	}
	std::for_each(history.begin(), history.end(), boost::checked_deleter<HistoryRecord>());
	history.clear();
	forward = history.end();
	backward = history.begin();
}

// Enables or disables history recording, requiring admin permission.
void RBX::ChangeHistoryService::setEnabled(bool value)
{
	Security::Context::current().requirePermission(Security::Administrator, "ChangeHistoryService.enabled");
	if (value != enabled)
	{
		enabled = value;
		if (value)
			start();
		else
		{
			reset();
			connectionAdded.disconnect();
			connectionRemoved.disconnect();
			connectionChanged.disconnect();
		}
	}
}

// Disconnects from the old data model and hooks into the new one.
void RBX::ChangeHistoryService::onServiceProvider(
    const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (oldProvider)
	{
		reset();
		connectionAdded.disconnect();
		connectionRemoved.disconnect();
		connectionChanged.disconnect();
		context = NULL;
	}
	if (newProvider)
		context = const_cast<ServiceProvider*>(newProvider);
}

// Snapshots the existing tree as the base history record.
void RBX::ChangeHistoryService::start()
{
	current = new HistoryRecord(this);
	forward = history.end();
	backward = history.begin();
	context->visitDescendents(boost::bind(&ChangeHistoryService::onHistoryAdded, this, _1));
	if (enabled)
	{
		commit("base");
		while (history.size() > 1)
			mergeFirst();
	}
	connectionAdded = Instance::event_descendentAdded.connect(
	    context, boost::bind(&ChangeHistoryService::onHistoryAdded, this, _1), 10);
	connectionRemoved = Instance::event_descendentRemoving.connect(
	    context, boost::bind(&ChangeHistoryService::onHistoryRemoving, this, _1), 10);
	connectionChanged = Instance::event_itemChanged.connect(
	    context, boost::bind(&ChangeHistoryService::onHistoryChanged, this, _1, _2), 10);
}

namespace RBX
{
	// Commits and merges everything into a single base record.
	void ChangeHistoryService::initializeBase()
	{
		if (enabled)
		{
			commit("base");
			while (history.size() > 1)
				mergeFirst();
		}
	}

	HistoryRecord::~HistoryRecord() {}

	HistoryItem::~HistoryItem() {}

	char sChangeHistoryService[] = "ChangeHistoryService";

	static Reflection::BoundFuncDesc<ChangeHistoryService, void(bool), 1> desc_SetEnabled(
	    &ChangeHistoryService::setEnabled, "SetEnabled", "state",
	    Reflection::FunctionDescriptor::AnyCaller); // 00975a40
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(std::string), 1> desc_SetWaypoint(
	    &ChangeHistoryService::setWaypoint, "SetWaypoint", "name",
	    Reflection::FunctionDescriptor::AnyCaller); // 009759f8
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Redo(
	    &ChangeHistoryService::play, "Redo", Reflection::FunctionDescriptor::AnyCaller); // 00975b48
	static Reflection::BoundFuncDesc<ChangeHistoryService, void(), 0> desc_Undo(
	    &ChangeHistoryService::unplay, "Undo", Reflection::FunctionDescriptor::AnyCaller); // 00975ac8
}

#pragma float_control(precise, on, push)
// 0058a310

// INFERRED: no class headers were provided, so the layout is reconstructed from the disassembly offsets.
// Unwind state numbers and exact byte output have not been checked against the original.

namespace PlayerNativeMaterial
{
	class MaterialFactory
	{
		// INFERRED: pointee type only affects the shared refcount-release code, so one stand-in covers all four.
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> megaTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> surfacesTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> fileMeshTexture;
		G3D::ReferenceCountedPointer<G3D::ReferenceCountedObject> fileMeshMaterial;

	public:
		~MaterialFactory();
	};

	MaterialFactory::~MaterialFactory() {}
}

#pragma float_control(pop)
