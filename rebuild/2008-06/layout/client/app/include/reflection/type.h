// =============================================================================
// type.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/reflection/type.h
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

#pragma once
#include <boost/any.hpp>
#include <typeinfo>
#include <list>
#include <vector>
#include "reflection/descriptor.h"

// INFERRED: forward declaration for the Value::sub_00584750(const G3D::CoordinateFrame&) placeholder declaration
// below (byte-proved in Inferred_00584750.cpp); every other includer of this header lacks G3D.
namespace G3D { class CoordinateFrame; }

namespace RBX
{
	namespace Reflection
	{
		typedef std::vector<class Value> ValueCollection;

		class Type : public Descriptor
		{
		public:
			const type_info& type;
			const Name& tag;

		public:
			bool operator==(const Type& other) const
			{
				return this == &other;
			}
			bool operator!=(const Type& other) const
			{
				return this != &other;
			}

		protected:
			Type(const char* name, const type_info& type, const char* tag) // TODO: check if matches (will only match in a /GS project)
				: Descriptor(name),
				  type(type),
				  tag(Name::declare(tag, -1))
			{
			}
			Type(const char* name, const type_info& type)
				: Descriptor(name),
				  type(type),
				  tag(Name::lookup(name))
			{
			}

		public:
			template<typename T>
			static const Type& singleton();
		};

		class RefType : public Type
		{
		private:
			RefType(const char* name, const type_info& type)
				: Type(name, type, "Ref")
			{
			}

		public:
			template<typename T>
			static const RefType& singleton()
			{
				static RefType type("Object", typeid(RefType));
				return type;
			}
		};

		class Value
		{
		private:
			const Type* _type;
			boost::any value;

		public:
			Value();

			template<typename ValueType>
			Value(const ValueType& value)
				: _type(&Type::singleton<typename ValueType>()),
				  value(value)
			{
			}

		public:
			const Type& type() const
			{
				return *_type;
			}
			bool isVoid() const
			{
				// this is a guess
				return isType<void>();
			}

		public:
			template<typename T>
			T cast() const
			{
				return boost::any_cast<T>(value);
			}

			template<typename T>
			const T& asRef() const
			{
				return boost::any_cast<const T&>(value);
			}

			// not in resym but it might exist
			template<typename T>
			T cast()
			{
				return boost::any_cast<T>(value);
			}

			template<typename T>
			T& convert();

			template<typename T>
			T& genericConvert();

			template<typename T>
			T get() const;

			template<typename T>
			bool isType() const
			{
				return typeid(T) == type().type;
			}

			template<typename T>
			Value& operator=(const T& rhs)
			{
				this->_type = &Type::singleton<T>();
				this->value = rhs;
				return *this;
			}

			// TODO: replace all mentions with operator=?
			template<typename T>
			void set(const T& value)
			{
				this->_type = &Type::singleton<T>();
				this->value = value;
			}
		public:
			Value& sub_005ad270(const std::vector<RBX::Reflection::Value>& v);   // INFERRED: 005ad270, placeholder name (identity tier), body byte-proved (Inferred_005ad270.cpp)
		public:
			Value& sub_00443590(const std::string& v);   // INFERRED: 00443590, placeholder name (identity tier), body byte-proved (Inferred_00443590.cpp)
		public:
			Value& sub_00584750(const G3D::CoordinateFrame& cf);   // INFERRED: 00584750, placeholder name (identity tier), body byte-proved (Inferred_00584750.cpp)
		public:
			double sub_005641e0() const;   // INFERRED: 005641e0, placeholder name (identity tier), body byte-proved (Inferred_005641e0.cpp)
		};

		class SignatureDescriptor
		{
		public:
			struct Item
			{
				const Name* name;
				const Type* type;
				const Value defaultValue;
			};

		public:
			const Type* resultType;
			std::list<Item> arguments;

		public:
			void addArgument(const Name& name, const Type& type, const Value& defaultValue);

		public:
			SignatureDescriptor();
		};
	}
}
