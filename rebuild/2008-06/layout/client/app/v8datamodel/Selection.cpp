// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /U_RELEASEASSERT
#include "v8datamodel/Selection.h"
#include <algorithm>
#include "reflection/type.h"
#include "util/Utilities.h"
#include "util/ContentProvider.h"
#include "G3D/format.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "G3D/Vector2int16.h"
#include "v8datamodel/BrickColor.h"
#include "v8tree/Instance.h"
#include <stdexcept>
#include "reflection/reflection.h"
#include "G3D/g3dmath.h"
#include "util/Debug.h"
#include <boost/shared_ptr.hpp>
#include <vector>
#include "reflection/Metadata.h"
#include "util/Name.h"
#include "v8tree/Service.h"
#include "v8datamodel/ModelInstance.h"
#include "script/Script.h"
#include "v8datamodel/ChangeHistoryService.h"

namespace RBX
{
	// 005670f0: find over filteredSelections (+0x15c) then vector<ISelectionBase*>::erase 00459830
	void Selection::removeFilteredSelection(ISelectionBase* fs)
	{
		filteredSelections.erase(std::find(filteredSelections.begin(), filteredSelections.end(), fs));
	}
}

static RBX::Reflection::BoundFuncDesc<RBX::Selection,
    boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >(void), 0>
    func_getSelection(&RBX::Selection::getSelection2, "Get", RBX::Reflection::FunctionDescriptor::AnyCaller);
static RBX::Reflection::BoundFuncDesc<RBX::Selection,
    void(boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >), 1>
    func_setSelection(
        &RBX::Selection::setSelection, "Set", "selection", RBX::Reflection::FunctionDescriptor::AnyCaller);

namespace RBX
{
	// 00567180: vector<ISelectionBase*>::push_back 004213a0 on filteredSelections (+0x15c)
	void Selection::addFilteredSelection(ISelectionBase* fs)
	{
		filteredSelections.push_back(fs);
	}

	// 00567210
	void Selection::toggleSelection(Instance* instance)
	{
		boost::shared_ptr<Instance> shared = shared_from(instance);
		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();
		std::vector<boost::shared_ptr<Instance> >::iterator found = std::find(sel->begin(), sel->end(), shared);
		if (found == sel->end())
		{
			sel->push_back(shared);
			instance->Notifier<Instance, AncestorChanged>::addListener(this);
			raiseAdded(shared);
		}
		else
		{
			sel->erase(found);
			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(shared);
		}
	}

	// 00424eb0
	bool Selection::isSelected(const Instance* instance) const
	{
		return std::find(selection->begin(), selection->end(), shared_from(instance)) != selection->end();
	}
}

// UNSPLIT CANDIDATE (2026-11-08): AppUnit564_2008 family
// Originals preserved; review before promotion.

namespace RBX
{
	namespace Reflection
	{
		template<class T>
		T& Value::genericConvert()
		{
			T* id = boost::any_cast<T>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				T v;
				if (StringConverter<T>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<T>();
					return *boost::any_cast<T>(&value);
				}
			}
			throw std::runtime_error(
			    G3D::format("Unable to cast %s to %s", _type->tag.c_str(), Type::singleton<T>().tag.c_str()));
		}

		template int& Value::genericConvert<int>();
		template bool& Value::genericConvert<bool>();
		template double& Value::genericConvert<double>();
		template G3D::Vector3& Value::genericConvert<G3D::Vector3>();
		template G3D::Color3& Value::genericConvert<G3D::Color3>();
		template BrickColor& Value::genericConvert<BrickColor>();
		template ContentId& Value::genericConvert<ContentId>();
		template G3D::CoordinateFrame& Value::genericConvert<G3D::CoordinateFrame>();
		template G3D::Vector2int16& Value::genericConvert<G3D::Vector2int16>();

		// 0056d090 (inline any_cast, so /Ob2; the /Ob1 build calls an out-of-line any_cast and is 103 B): any_cast to the Objects type (00938950) or runtime_error("Unable to cast value to Objects")
		template<>
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >& Value::convert<
		    boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >* result =
			    boost::any_cast<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >(&value);
			if (!result)
			{
				std::string message("Unable to cast value to Objects");
				throw std::runtime_error(message);
			}
			return *result;
		}
	}
}

// ---- END AppUnit564_2008GenericConvert.cpp ----

// ---- END AppUnit564_2008Selection.cpp ----

namespace RBX
{
	namespace Reflection
	{
		// 0056ea60: float (0092bedc, G3D::iRound -> fld/fistp), double (0092bee8), bool (00929644); singleton<int> 0056cbc0
		template<>
		int& Value::convert<int>()
		{
			if (isType<float>())
			{
				value = G3D::iRound(boost::any_cast<float>(value));
				_type = &Type::singleton<int>();
			}
			if (isType<double>())
			{
				value = G3D::iRound(boost::any_cast<double>(value));
				_type = &Type::singleton<int>();
			}
			if (isType<bool>())
			{
				value = (int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<int>();
			}
			return genericConvert<int>();
		}

		// 0056ebb0: int (0092bed0), float (fcomp against 0.0f), double; singleton<bool> 0056cc30
		template<>
		bool& Value::convert<bool>()
		{
			if (isType<int>())
			{
				value = boost::any_cast<int>(value) != 0;
				_type = &Type::singleton<bool>();
			}
			if (isType<float>())
			{
				value = boost::any_cast<float>(value) != 0.0f;
				_type = &Type::singleton<bool>();
			}
			if (isType<double>())
			{
				value = boost::any_cast<double>(value) != 0.0;
				_type = &Type::singleton<bool>();
			}
			return genericConvert<bool>();
		}

		// 0056ee50: int, bool, float; singleton<double> 0056cd10
		template<>
		double& Value::convert<double>()
		{
			if (isType<int>())
			{
				value = (double)boost::any_cast<int>(value);
				_type = &Type::singleton<double>();
			}
			if (isType<bool>())
			{
				value = (double)(int)(boost::any_cast<bool>(value) != 0);
				_type = &Type::singleton<double>();
			}
			if (isType<float>())
			{
				value = (double)boost::any_cast<float>(value);
				_type = &Type::singleton<double>();
			}
			return genericConvert<double>();
		}

		// 0056efa0..0056efe0: one-instruction forwarders (jmp genericConvert<T> 0056d890 / 0056d9b0 / 0056dae0 /
		// 0056dc00 / 0056dd20)
		template<>
		G3D::Vector3& Value::convert<G3D::Vector3>()
		{
			return genericConvert<G3D::Vector3>();
		}

		template<>
		G3D::CoordinateFrame& Value::convert<G3D::CoordinateFrame>()
		{
			return genericConvert<G3D::CoordinateFrame>();
		}

		template<>
		G3D::Vector2int16& Value::convert<G3D::Vector2int16>()
		{
			return genericConvert<G3D::Vector2int16>();
		}

		template<>
		G3D::Color3& Value::convert<G3D::Color3>()
		{
			return genericConvert<G3D::Color3>();
		}

		template<>
		BrickColor& Value::convert<BrickColor>()
		{
			return genericConvert<BrickColor>();
		}

		// 0056eff0: a held std::string (0092bef8) becomes ContentId(string) (00615440); singleton<ContentId> 0056cd80;
		// then genericConvert<ContentId> 0056de80
		template<>
		ContentId& Value::convert<ContentId>()
		{
			if (isType<std::string>())
			{
				value = ContentId(boost::any_cast<std::string>(value));
				_type = &Type::singleton<ContentId>();
			}
			return genericConvert<ContentId>();
		}
	}
}

// ---- END AppUnit564_2008ValueConvert.cpp ----

namespace RBX
{
	void Selection::onEvent(const Instance* source, AncestorChanged event)
	{
		const Instance* sourceRoot = source->getParent() != NULL ? source->getParent()->getRootAncestor() : source;

		if (sourceRoot != getRootAncestor())
		{
			removeFromSelection(source);
		}
	}

	boost::shared_ptr<Instance> Selection::back() const
	{
		return selection->size() > 0 ? selection->back() : boost::shared_ptr<Instance>();
	}

}

boost::shared_ptr<RBX::Instance> RBX::Selection::front() const
{
	return selection->size() > 0 ? *selection->begin() : boost::shared_ptr<Instance>();
}

typedef std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator SelectionIterator;

SelectionIterator RBX::Selection::begin() const
{
	return selection->begin();
}

SelectionIterator RBX::Selection::end() const
{
	return selection->end();
}

namespace RBX
{
	Selection::~Selection() {}

	void Selection::raiseAdded(boost::shared_ptr<Instance> instance)
	{
		SelectionChanged event(instance, boost::shared_ptr<Instance>());

		for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end();
		    iter++)
		{
			(*iter)->onSelectionChanged(event);
		}

		Notifier<Selection, SelectionChanged>::raise(event);
	}

	void Selection::addToSelection(Instance* instance)
	{
		boost::shared_ptr<Instance> shared = shared_from(instance);
		RBXASSERT(instance);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();

		std::vector<boost::shared_ptr<Instance> >::iterator found = std::find(sel->begin(), sel->end(), shared);

		if (found == sel->end())
		{
			sel->push_back(shared);
			instance->Notifier<Instance, AncestorChanged>::addListener(this);
			raiseAdded(shared);
		}
	}

	void Selection::clearSelection()
	{
		while (selection->size() > 0)
		{
			boost::shared_ptr<Instance> instance = selection->back();
			selection.write()->pop_back();

			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(instance);
		}
	}

	void Selection::setSelection(Instance* instance)
	{
		boost::shared_ptr<Instance> inst = shared_from(instance);

		while (selection->size() > 0)
		{
			boost::shared_ptr<Instance> item = selection->back();

			if (item == inst)
			{
				if (selection->size() == 1)
					return;

				boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();
				sel->back() = sel->front();
				sel->front() = item;
			}
			else
			{
				selection.write()->pop_back();
				item->Notifier<Instance, AncestorChanged>::removeListener(this);
				raiseRemoved(item);
			}
		}

		if (inst)
		{
			selection.write()->push_back(inst);
			instance->Notifier<Instance, AncestorChanged>::addListener(this);
			raiseAdded(inst);
		}
	}

}

// 0055a190: explicit instantiation of the class the body at 0055a190 stores the vftable of (RTTI identity)

template class std::_Vector_const_iterator<RBX::ISelectionBase*, std::allocator<RBX::ISelectionBase*> >;
template class std::_Vector_iterator<RBX::ISelectionBase*, std::allocator<RBX::ISelectionBase*> >;
template class std::vector<RBX::ISelectionBase*, std::allocator<RBX::ISelectionBase*> >;
template class RBX::Reflection::BoundFuncDesc<class RBX::Selection,
    class boost::shared_ptr<class std::vector<class boost::shared_ptr<class RBX::Instance>,
        class std::allocator<class boost::shared_ptr<class RBX::Instance> > > const> __cdecl(void),
    0>;
template void RBX::Name::callDoDeclare<RBX::Reflection::Metadata::sClasses>();
template class RBX::Reflection::BoundFuncDesc<class RBX::Instance,
    class boost::shared_ptr<class std::vector<class boost::shared_ptr<class RBX::Instance>,
        class std::allocator<class boost::shared_ptr<class RBX::Instance> > > const> __cdecl(void),
    0>;

namespace RBX
{
	void Selection::raiseRemoved(boost::shared_ptr<Instance> source)
	{
		SelectionChanged event(boost::shared_ptr<Instance>(), source);

		for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end();
		    iter++)
		{
			(*iter)->onSelectionChanged(event);
		}

		Notifier<Selection, SelectionChanged>::raise(event);
	}

	void Selection::removeFromSelection(const Instance* instance)
	{
		RBXASSERT(instance);

		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();

		std::vector<boost::shared_ptr<Instance> >::iterator found =
		    std::find(sel->begin(), sel->end(), shared_from(instance));

		if (found != sel->end())
		{
			boost::shared_ptr<Instance> nonConst = *found;

			sel->erase(found);
			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(nonConst);
		}
	}

	template<class Class>
	size_t ServiceProvider::doGetClassIndex()
	{
		static size_t index = newIndex();
		return index;
	}

	template<class Class>
	void ServiceProvider::callDoGetClassIndex()
	{
		doGetClassIndex<Class>();
	}

	template const Name& Name::declare<sModel>();
	template const Name& Name::declare<sScript>();
	template const Name& Name::declare<sLocalScript>();
	template const Name& Name::declare<sChangeHistoryService>();
	template size_t ServiceProvider::doGetClassIndex<Selection>();
	template void ServiceProvider::callDoGetClassIndex<Selection>();

	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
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

	template const Name& FactoryProduct<Selection, Instance, sSelection>::getClassName() const;
	template FactoryProduct<Selection, Instance, sSelection>::FactoryProduct();
	template DescribedCreatable<Selection, Instance, sSelection>::DescribedCreatable();
}
