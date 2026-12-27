// =============================================================================
// Object.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Object.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include <boost/shared_ptr.hpp>
#include <map>
#include "util/Name.h"

namespace RBX
{
	template<typename Class>
	boost::shared_ptr<Class> shared_from(Class* r)
	{
		return r ? boost::shared_static_cast<Class>(r->shared_from_this()) : boost::shared_ptr<Class>();
	}

	template<typename To, typename From>
	boost::shared_ptr<To> shared_from_dynamic_cast(boost::enable_shared_from_this<From>* r)
	{
		return r ? boost::shared_dynamic_cast<To, From>(r->shared_from_this()) : boost::shared_ptr<To>();
	}

	template<typename To, typename From>
	boost::shared_ptr<To> shared_from_polymorphic_downcast(boost::enable_shared_from_this<From>* r)
	{
		return r ? boost::shared_polymorphic_downcast<To, From>(r->shared_from_this()) : boost::shared_ptr<To>();
	}

	class Object
	{
	public:
		virtual ~Object()
		{
		}
	};

	class ICreator
	{
	public:
		virtual boost::shared_ptr<Object> create() const = 0;
	};

	template<typename T>
	class Creatable : public Object
	{
	public:
		class Deleter
		{
		public:
			void operator()(T*);
		};

	protected:
		Creatable()
		{
		}
		virtual ~Creatable()
		{
		}

	public:
		template<typename Class>
		static boost::shared_ptr<Class> create()
		{
			return boost::shared_ptr<Class>(new Class(), Deleter());
		}
		template<typename Class, typename Parameter1>
		static boost::shared_ptr<Class> create(Parameter1 p1)
		{
			return boost::shared_ptr<Class>(new Class(p1), Deleter());
		}
		template<typename Class, typename Parameter1, typename Parameter2>
		static boost::shared_ptr<Class> create(Parameter1 p1, Parameter2 p2)
		{
			return boost::shared_ptr<Class>(new Class(p1, p2), Deleter());
		}
	private:
		static void* operator new(size_t size)
		{
			return malloc(size);
		}
		static void operator delete(void* ptr)
		{
			free(ptr);
		}
	};

	template<typename T>
	class AbstractFactoryProduct : public Creatable<T>
	{
	protected:
		AbstractFactoryProduct()
		{
		}
	public:
		virtual const Name& getClassName() const = 0;

	protected:
		static std::map<const Name*, const ICreator*>& getCreators()
		{
			static std::map<const Name*, const ICreator*> creators;
			return creators;
		}
	public:
		static boost::shared_ptr<T> create(const Name& name)
		{
			std::map<const Name*, const ICreator*>::iterator iter = getCreators().find(&name);
			if (iter == getCreators().end())
			{
				return boost::shared_ptr<T>();
			}
			else
			{
				return boost::shared_dynamic_cast<T>(iter->second->create());
			}
		}
	};

	template<typename Class, typename DerivedClass, const char* ClassName>
	class FactoryProduct : public DerivedClass
	{
	private:
		class Creator : public ICreator
		{
		public:
			virtual boost::shared_ptr<Object> create() const;
			const Name& getClassName() const;

		public:
			Creator();
			~Creator();
			// INFERRED: Object.h Creator::wasConstructed() asserts isConstructed == 0x29a (iOS 2013 reference: getClassName /
			static int isConstructed;
			static bool wasConstructed() { return isConstructed == 666; }
		};

	private:
		static const Creator creator;

	protected:
		FactoryProduct();
		template<typename T> FactoryProduct(T value) : DerivedClass(value) {}
		virtual ~FactoryProduct()
		{
		}

	public:
		const ICreator& getCreator()
		{
			return creator;
		}
		virtual const Name& getClassName() const;

	public:
		static const Name& className();
		// INFERRED: ServiceProvider::find skips the search by name for a class without one, decided at compile time (004b34c0).
		static bool isNullClassName() { return ClassName == 0; }
	};

	template<typename Class, typename DerivedClass, const char* ClassName>
	int FactoryProduct<Class, DerivedClass, ClassName>::Creator::isConstructed;

	template<typename DerivedClass, const char* ClassName>
	class NonFactoryProduct : public DerivedClass
	{
	public:
		NonFactoryProduct()
			: DerivedClass()
		{
		}

		template<typename T0>
		NonFactoryProduct(T0 arg0)
			: DerivedClass(arg0)
		{
		}

		// Override an inherited virtual without adding a slot to DescribedBase
		// specializations (Marker's original vtable has only its destructor).
		const Name& getClassName() const;

	public:
		static const Name& className();
		// INFERRED: ServiceProvider::find skips the search by name for a class without one, decided at compile time (004b34c0).
		static bool isNullClassName() { return ClassName == 0; }
	};
}
