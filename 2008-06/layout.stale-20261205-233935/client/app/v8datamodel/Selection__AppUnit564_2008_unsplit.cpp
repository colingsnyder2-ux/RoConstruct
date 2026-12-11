// =============================================================================
// Selection__AppUnit564_2008_unsplit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Selection__AppUnit564_2008_unsplit.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// UNSPLIT CANDIDATE (2026-11-08): AppUnit564_2008 family
// Originals preserved; review before promotion.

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
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.c_str(), Type::singleton<T>().tag.c_str()));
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

		template<>
		boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >& Value::convert<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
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

#include "v8datamodel/Selection.h"

namespace RBX
{
	void Selection::removeFilteredSelection(ISelectionBase* fs)
	{
		filteredSelections.erase(std::find(filteredSelections.begin(), filteredSelections.end(), fs));
	}
}

#ifdef NATIVE_APPUNIT564_PENDING
namespace RBX
{
	const char sSelection[] = "Selection";

	// Template members the shared headers only declare (same definitions as Team.cpp / DecalBases.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
}

static RBX::Reflection::BoundFuncDesc<RBX::Selection, boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >(void), 0> func_getSelection(
	&RBX::Selection::getSelection2,
	"Get",
	RBX::Reflection::FunctionDescriptor::NeedTrustedCaller);
static RBX::Reflection::BoundFuncDesc<RBX::Selection, void(boost::shared_ptr<const std::vector<boost::shared_ptr<RBX::Instance> > >), 1> func_setSelection(
	&RBX::Selection::setSelection,
	"Set",
	"selection",
	RBX::Reflection::FunctionDescriptor::NeedTrustedCaller);

namespace RBX
{
	Selection::Selection()
		: selection(std::vector<boost::shared_ptr<Instance> >())
	{
		setName("Selection");
	}

	Selection::~Selection()
	{
	}

	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > Selection::getSelection2()
	{
		return selection.read();
	}

	void Selection::addFilteredSelection(ISelectionBase* fs)
	{
		filteredSelections.push_back(fs);
	}

	void Selection::raiseAdded(boost::shared_ptr<Instance> instance)
	{
		SelectionChanged event(instance, boost::shared_ptr<Instance>());
		for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end(); iter++)
			(*iter)->onSelectionChanged(event);
		Notifier<Selection, SelectionChanged>::raise(event);
	}

	void Selection::raiseRemoved(boost::shared_ptr<Instance> source)
	{
		SelectionChanged event(boost::shared_ptr<Instance>(), source);
		for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end(); iter++)
			(*iter)->onSelectionChanged(event);
		Notifier<Selection, SelectionChanged>::raise(event);
	}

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

	void Selection::addToSelection(Instance* instance)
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
	}

	void Selection::removeFromSelection(const Instance* instance)
	{
		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > sel = selection.write();
		std::vector<boost::shared_ptr<Instance> >::iterator found = std::find(sel->begin(), sel->end(), shared_from(instance));
		if (found != sel->end())
		{
			boost::shared_ptr<Instance> nonConst = *found;
			sel->erase(found);
			instance->Notifier<Instance, AncestorChanged>::removeListener(this);
			raiseRemoved(nonConst);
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

	void Selection::setSelection(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > value)
	{
		setSelection(value->begin(), value->end());
	}
}
#endif
// ---- END AppUnit564_2008Selection.cpp ----

#include "reflection/reflection.h"
#include "v8tree/Instance.h"
#include "util/ContentProvider.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "v8datamodel/BrickColor.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		const Type& Type::singleton<boost::shared_ptr<DescribedBase> >()
		{
			static Type type("Object", typeid(boost::shared_ptr<DescribedBase>));
			return type;
		}

		template<>
		const Type& Type::singleton<boost::shared_ptr<Instance> >()
		{
			static Type type("Instance", typeid(boost::shared_ptr<Instance>));
			return type;
		}

		template<>
		const Type& Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			static Type type("Objects", typeid(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >));
			return type;
		}

		template<>
		const Type& Type::singleton<int>()
		{
			static Type type("int", typeid(int));
			return type;
		}

		template<>
		const Type& Type::singleton<bool>()
		{
			static Type type("bool", typeid(bool));
			return type;
		}

		template<>
		const Type& Type::singleton<float>()
		{
			static Type type("float", typeid(float));
			return type;
		}

		template<>
		const Type& Type::singleton<double>()
		{
			static Type type("double", typeid(double));
			return type;
		}

		template<>
		const Type& Type::singleton<ContentId>()
		{
			static Type type("Content", typeid(ContentId));
			return type;
		}

		template<>
		const Type& Type::singleton<std::string>()
		{
			static Type type("string", typeid(std::string));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::Vector3>()
		{
			static Type type("Vector3", typeid(G3D::Vector3));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::Vector2int16>()
		{
			static Type type("Vector2int16", typeid(G3D::Vector2int16));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::Color3>()
		{
			static Type type("Color3", typeid(G3D::Color3));
			return type;
		}

		template<>
		const Type& Type::singleton<ValueCollection>()
		{
			static Type type("Table", typeid(ValueCollection));
			return type;
		}
		template<>
		const Type& Type::singleton<BrickColor>()
		{
			static Type type("BrickColor", typeid(BrickColor), "int");
			return type;
		}
	}
}
// ---- END AppUnit564_2008Type.cpp ----

#include "reflection/type.h"
#include "G3D/g3dmath.h"
#include "G3D/Vector3.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "v8datamodel/BrickColor.h"
#include "util/ContentProvider.h"

namespace RBX
{
	namespace Reflection
	{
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
