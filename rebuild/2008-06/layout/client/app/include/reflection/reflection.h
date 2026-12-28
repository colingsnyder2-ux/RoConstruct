// reflection.h
// Declares __declspec, DescribedCreatable, DescribedNonCreatable and related types.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

// 2008-06 override of Source/App/include/reflection/reflection.h: class-name template parameters take the
// char array itself (const char*), as the 2008 binary pushes .data name arrays directly.
#pragma once
#include <boost/type_traits.hpp>
#include "reflection/object.h"
#include <boost/cast.hpp>
#include "reflection/type.h"

class ArchiveBinder;

namespace RBX
{
	class IReferenceBinder;

	// NOTE: may not be intended for this file
	// Original RefPropDescriptor constructors (004913d0, 0064e390) write only
	// the final interface vfptr; this abstract base supplies no constructor dispatch.
	class __declspec(novtable) IIDREF
	{
		friend class MergeBinder;
		friend class ::ArchiveBinder;

	private:
		virtual void assignIDREF(Reflection::DescribedBase*, const InstanceHandle&) const = 0;
	};

	namespace Reflection
	{
		template<typename Class, const char* ClassName, typename DerivedClass>
		class __declspec(novtable) Described : public DerivedClass
		{
		public:
			// helps with constructors
			typedef Described<Class, ClassName, DerivedClass> Base;

		public:
			Described()
				: DerivedClass()
			{
				this->descriptor = &classDescriptor();
			}
			template<typename Arg0Type>
			Described(Arg0Type arg0)
				: DerivedClass(arg0)
			{
				this->descriptor = &classDescriptor();
			}
		  
		public:
			static const type_info& classType();
			static const type_info& baseClassType();
			static ClassDescriptor& classDescriptor()
			{
				// TODO: match (ClassName is wrong)
				static ClassDescriptor foo(DerivedClass::classDescriptor(), ClassName);
				return foo;
			}
		};
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	class DescribedCreatable : public Reflection::Described<Class, ClassName, FactoryProduct<Class, DerivedClass, ClassName>>
	{
	public:
		// helps with constructors
		typedef DescribedCreatable<Class, DerivedClass, ClassName> Base;

	protected:
		DescribedCreatable();

		template<typename Arg0Type>
		DescribedCreatable(Arg0Type arg0)
			: Described(arg0)   // INFERRED: same shape as DescribedNonCreatable; constructor byte-equal at 005e3e60
		{
		}
	};

	template<typename Class, typename DerivedClass, const char* ClassName>
	class DescribedNonCreatable : public Reflection::Described<Class, ClassName, NonFactoryProduct<DerivedClass, ClassName>>
	{
	protected:
		DescribedNonCreatable()
			: Described()
		{
		}

		template<typename Arg0Type>
		DescribedNonCreatable(Arg0Type arg0)
			: Described(arg0)
		{
		}
	};

	namespace Reflection
	{
		// BoundProp
		// Unknown might be the number of arguments, which would make no sense in this case
		template<typename PropType, int Unknown>
		class BoundProp : public TypedPropertyDescriptor<PropType>
		{
		public:
			template<typename Class>
			class BoundPropGetSet : public GetSet
			{
			private:
				BoundProp& desc;
				PropType (Class::*member);
				void (Class::*changed)(const PropertyDescriptor&);
			  
			public:
				BoundPropGetSet(BoundProp& desc, PropType (Class::*member), void (Class::*changed)(const PropertyDescriptor&))
					: desc(desc),
					  member(member),
					  changed(changed)
				{
				}
			public:
				virtual bool isReadOnly() const
				{
					return false;
				}
				virtual bool isWriteOnly() const { return false; }
				virtual PropType getValue(const DescribedBase* object) const
				{
					Class* o = (Class*)object;
					return o->*member;
				}
				virtual void setValue(DescribedBase* object, const PropType& value) const
				{
					Class* o = (Class*)object;
					if (o->*member != value)
					{
						o->*member = value;
						if (changed)
							(o->*changed)(desc);
						o->raisePropertyChanged(desc);
					}
				}
			};

		public:
			template<typename Class>
			BoundProp(const char* name, const char* category, PropType (Class::*member), Functionality flags)
				: TypedPropertyDescriptor(Class::classDescriptor(), name, category, std::auto_ptr<GetSet>(), flags)
			{
				getset.reset(new BoundPropGetSet<Class>(*this, member, NULL));
			}

			template<typename Class>
			BoundProp(const char* name, const char* category, PropType (Class::*member), void (Class::*changed)(const PropertyDescriptor&), Functionality flags)
				: TypedPropertyDescriptor(Class::classDescriptor(), name, category, std::auto_ptr<GetSet>(), flags)
			{
				getset.reset(new BoundPropGetSet<Class>(*this, member, changed));
			}
		};

		// PropDescriptor
		template<typename Class, typename ReturnType>
		class PropDescriptor : public TypedPropertyDescriptor<ReturnType>
		{
		private:
			// Get only
			template<typename GetFunction>
			class GetImpl : public GetSet
			{
			private:
				GetFunction get;
			  
			public:
				GetImpl(GetFunction get)
					: GetSet(),
					  get(get)
				{
				}
			public:
				virtual bool isReadOnly() const
				{
					return true;
				}
				virtual bool isWriteOnly() const { return false; }
				virtual ReturnType getValue(const DescribedBase* object) const
				{
					Class* o = (Class*)object;
					return (o->*get)();
				}
				virtual void setValue(DescribedBase* object, const ReturnType& value) const
				{
					throw std::runtime_error("can't set value");
				}
			};

			// Set only
			template<typename SetFunction>
			class SetImpl : public GetSet
			{
			private:
				SetFunction set;
			  
			public:
				SetImpl(SetFunction set)
					: GetSet(),
					  set(set)
				{
				}
			public:
				virtual bool isReadOnly() const
				{
					return false;
				}
				virtual bool isWriteOnly() const { return true; }
				virtual ReturnType getValue(const DescribedBase* object) const
				{
					throw std::runtime_error("can't get value");
				}
				virtual void setValue(DescribedBase* object, const ReturnType& value) const
				{
					Class* o = (Class*)object;
					(o->*set)(value);
				}
			};

			// Get & Set
			template<typename GetFunction, typename SetFunction>
			class GetSetImpl : public GetSet
			{
			private:
				GetFunction get;
				SetFunction set;
			  
			public:
				GetSetImpl(GetFunction get, SetFunction set)
					: GetSet(),
					  get(get),
					  set(set)
				{
				}
			public:
				virtual bool isReadOnly() const
				{
					return false;
				}
				virtual bool isWriteOnly() const { return false; }
				virtual ReturnType getValue(const DescribedBase* object) const
				{
					Class* o = (Class*)object;
					return (o->*get)();
				}
				virtual void setValue(DescribedBase* object, const ReturnType& value) const
				{
					Class* o = (Class*)object;
					(o->*set)(value);
				}
			};

		public:
			template<typename GetFunction, typename SetFunction>
			PropDescriptor(char const* name, char const* category, typename GetFunction get, typename SetFunction set, Functionality flags)
				: TypedPropertyDescriptor(Class::classDescriptor(), name, category, getset(get, set), flags)
			{
			}

		public:
			// Note: int indicates that the input value is NULL
			template<typename GetFunction>
			static std::auto_ptr<GetSet> getset(GetFunction get, int set)
			{
				return std::auto_ptr<GetSet>(new GetImpl<GetFunction>(get));
			}

			template<typename SetFunction>
			static std::auto_ptr<GetSet> getset(int get, SetFunction set)
			{
				return std::auto_ptr<GetSet>(new SetImpl<SetFunction>(set));
			}

			template<typename GetFunction, typename SetFunction>
			static std::auto_ptr<GetSet> getset(GetFunction get, SetFunction set)
			{
				return std::auto_ptr<GetSet>(new GetSetImpl<GetFunction, SetFunction>(get, set));
			}
		};

		// RefPropDescriptor
		template<typename Class, typename ReturnType>
		class RefPropDescriptor : public RefPropertyDescriptor, public IIDREF
		{
		private:
			std::auto_ptr<typename TypedPropertyDescriptor<ReturnType*>::GetSet> getset;
		  
		public:
			virtual bool isReadOnly() const;
			ReturnType* getValue(const DescribedBase*) const;
			void setValue(DescribedBase*, ReturnType*) const;
			virtual bool equalValues(const DescribedBase*, const DescribedBase*) const;
			virtual DescribedBase* getRefValue(const DescribedBase*) const;
			virtual void setRefValue(DescribedBase*, DescribedBase*) const;
			virtual void readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const;
			virtual void writeValue(const DescribedBase*, XmlElement*) const;
			virtual void assignIDREF(DescribedBase*, const InstanceHandle&) const;
#ifdef __LAYOUT_OVERLAY__ // bodies in reflection/reflection.inl; other builds use RefPropertyDescriptor's
			virtual bool isWriteOnly() const;
			virtual void getVariant(const DescribedBase*, Value&) const;
			virtual void setVariant(DescribedBase*, const Value&) const;
#endif

		public:
			template<typename GetFunction, typename SetFunction>
			RefPropDescriptor(char const* name, char const* category, typename GetFunction get, typename SetFunction set, Functionality flags)
				: RefPropertyDescriptor(Class::classDescriptor(), RefType::singleton<Class*>(), name, category, flags),
				  IIDREF(),
				  getset(PropDescriptor<Class, ReturnType*>::getset(get, set))
			{
			}
		};

		// EnumPropDescriptor
		template<typename Class, typename Enum>
		class EnumPropDescriptor : public EnumPropertyDescriptor
		{
		private:
			std::auto_ptr<typename TypedPropertyDescriptor<Enum>::GetSet> getset;
		  
		public:
			template<typename GetFunction, typename SetFunction>
			EnumPropDescriptor(char const* name, char const* category, typename GetFunction get, typename SetFunction set, Functionality flags)
				: EnumPropertyDescriptor(Class::classDescriptor(), EnumDesc<Enum>::singleton(), name, category, flags),
				  getset(PropDescriptor<Class, Enum>::getset<GetFunction, SetFunction>(get, set)),
				  enumDescPtr(&EnumDesc<Enum>::singleton())   // INFERRED: 00448220 stores a second EnumDesc<Enum>::singleton() (call_once + accessor) at +0x20 after the getset auto_ptr temporary is destroyed
			{
			}
		public:
			virtual bool isReadOnly() const
			{
				return getset->isReadOnly();
			}
			// INFERRED: slot 2 override; original 00565960 tail-jumps to getset->isWriteOnly() (getset vtable +4), same fold as RefPropDescriptor.
			virtual bool isWriteOnly() const
			{
				return getset->isWriteOnly();
			}
			Enum getValue(const DescribedBase* object) const
			{
				return getset->getValue(object);
			}
			void setValue(DescribedBase* object, Enum value) const
			{
				getset->setValue(object, value);
			}
			virtual bool equalValues(const DescribedBase* a, const DescribedBase* b) const
			{
				return getValue(a) == getValue(b);
			}
			virtual int getEnumValue(const DescribedBase* instance) const
			{
				return getValue(instance);
			}
			// Original members (setEnumValue 00448c20, getIndexValue 004aaa80, getStringValue 004483e0, setStringValue 00448610 /
			// 004487a0, readValue 00448800) all read the descriptor through enumDescPtr [this+0x20], never EnumDesc<Enum>::singleton().
			virtual bool setEnumValue(DescribedBase* instance, int intValue) const
			{
				if (static_cast<const EnumDesc<Enum>*>(enumDescPtr)->isValue(intValue))
				{
					setValue(instance, (Enum) intValue);
					return true;
				}

				return false;
			}
			virtual size_t getIndexValue(const DescribedBase* instance) const
			{
				return static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToIndex(getValue(instance));
			}
			virtual bool setIndexValue(DescribedBase* instance, unsigned index) const
			{
				Enum val;
				if (static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToValue(index, val))
				{
					setValue(instance, val);
					return true;
				}
				
				return false;
			}
			virtual bool hasStringValue() const { return true; }   // 00565950 (folded `mov al,1; ret`, vtable slot 6)
			virtual std::string getStringValue(const DescribedBase* instance) const
			{
				return static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToString(getValue(instance));
			}
			// INFERRED: 18th vtable slot (slot 16, before setStringValue(Name) = slot 17). Evidence: every original EnumPropDescriptor vtable
			// (e.g. 00832f74) has 18 slots; 00448740 (1 arg, ret 4) = convertToItem(getValue(instance)) via [this+0x20] (null when out of range).
			virtual const EnumDescriptor::Item* getEnumItem(const DescribedBase* instance) const
			{
				return static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToItem(getValue(instance));
			}
			virtual bool setStringValue(DescribedBase* instance, const Name& name) const
			{
				Enum val;
				if (static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToValue(name, val))
				{
					setValue(instance, val);
					return true;
				}

				return false;
			}
			virtual bool setStringValue(DescribedBase* instance, const std::string& text) const   // 004487a0: lookup(text.c_str())
			{
				Enum val;
				if (static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToValue(text.c_str(), val))
				{
					setValue(instance, val);
					return true;
				}

				return false;
			}
			virtual void readValue(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
			{
				if (!element->isXsiNil())
				{
					if (element->isValueType<std::string>())
					{
						std::string text;
						if (element->getValue(text))
						{
							Enum val;
							// 00448800: Name::lookup(const char*) on text.c_str(), then convertToValue(const Name&).
							if (static_cast<const EnumDesc<Enum>*>(enumDescPtr)->convertToValue(text.c_str(), val))
							{
								setValue(instance, val);
								return;
							}

							if (text.size() == 0)
							{
								if (setIndexValue(instance, 0))
								{
									return;
								}
							}
						}
					}

					int value;
					if (element->getValue(value))
					{
						setValue(instance, (Enum) value);
					}
					else
					{
						RBXASSERT(false);
					}
				}
			}
			virtual void writeValue(const DescribedBase* instance, XmlElement* element) const
			{
				element->setValue(getValue(instance));
			}
		public:
			const EnumDescriptor* enumDescPtr;   // INFERRED (header-add): evidence: asm +0x20 loaded into ecx before call to EnumDescriptor::isValue(int) 0x448450 - byte-proved by 00448c20
		public:
			bool sub_00448c20(DescribedBase* instance, int intValue) const;   // INFERRED: 00448c20, placeholder name (identity tier), body byte-proved (Inferred_00448c20.cpp)
		public:
			std::string sub_005eebd0(const DescribedBase* instance) const;   // INFERRED: 005eebd0, placeholder name (identity tier), body byte-proved (Inferred_005eebd0.cpp)
		public:
			bool sub_005ed830(DescribedBase* instance, int intValue) const;   // INFERRED: 005ed830, placeholder name (identity tier), body byte-proved (Inferred_005ed830.cpp)
		public:
			std::string sub_005ee210(const DescribedBase* instance) const;   // INFERRED: 005ee210, placeholder name (identity tier), body byte-proved (Inferred_005ee210.cpp)
		public:
			bool sub_005ee860(RBX::Reflection::DescribedBase* instance, const RBX::Name& name) const;   // INFERRED: 005ee860, placeholder name (identity tier), body byte-proved (Inferred_005ee860.cpp)
		public:
			std::string sub_004483e0(const DescribedBase* instance) const;   // INFERRED: 004483e0, placeholder name (ODR variant of the virtual that reads enumDescPtr +0x20; vt-batch1)
		public:
			bool sub_00448610(DescribedBase* instance, const Name& name) const;   // INFERRED: 00448610, placeholder name (ODR variant of the virtual that reads enumDescPtr +0x20; vt-batch1)
		public:
			bool sub_004487a0(DescribedBase* instance, const std::string& text) const;   // INFERRED: 004487a0, placeholder name (ODR variant of the virtual that reads enumDescPtr +0x20; vt-batch1)
		public:
			void sub_00448800(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const;   // INFERRED: 00448800, placeholder name (ODR variant of the virtual that reads enumDescPtr +0x20; vt-batch1)
		public:
			void sub_00565970(DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const;   // INFERRED: 00565970, placeholder name (ODR variant reading enumDescPtr; vt-batch1)
		public:
			size_t sub_004aaa80(const DescribedBase* instance) const;   // INFERRED: 004aaa80, placeholder name (ODR variant of the virtual that reads enumDescPtr +0x20; vt-batch1)
		public:
			bool sub_005d0e60(DescribedBase* instance, unsigned index) const;   // INFERRED: 005d0e60, placeholder name (ODR variant of setIndexValue reading enumDescPtr +0x20; vt-batch2)
		public:
			bool sub_0060c120(DescribedBase* instance, const std::string& text) const;   // INFERRED: 0060c120, placeholder name (ODR variant of setStringValue(string) reading enumDescPtr +0x20; vt-batch2)
		};

		// BoundFuncDesc
		// INFERRED: RBX::Reflection::Tuple (RTTI .?AUTuple@Reflection@RBX@@, 0x18 bytes; vector<Value> at +0; explicit Tuple(size_t) ctor; used as BoundFuncDesc result_type at 0058b0f0; proposal in tests/record_native_stats_service.py)
		struct Tuple
		{
			ValueCollection values;
			__forceinline explicit Tuple(size_t count) : values(count) {}   // INFERRED forceinline: 00589d60 calls the vector constructor 00589c40 directly with this = the Tuple
			Tuple(const Tuple&);            // INFERRED: 00589d60 returns the local via an out-of-line copy ctor call (0x55fed0)
			~Tuple();                       // INFERRED: 00589d60 destroys the local through a call with this = the Tuple (0x42d630)
		};
		template<typename Class, typename Function, int ArgCount>
		class BoundFuncDesc;

		// Specialised BoundFuncDesc implementations for different argument counts
		// Zero arguments
		template<typename Class, typename Function>
		class BoundFuncDesc<Class, Function, 0> : public FuncDesc<Class>
		{
		private:
			typedef typename boost::function_traits<Function>::result_type result_type;

		public:
			typedef typename result_type (Class::*FunctionSig)();

		private:
			typename FunctionSig function;
  
		private:
			void declareSignature()
			{
				signature.resultType = &Type::singleton<typename result_type>();
			}

		public:
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				Security security)
				: FuncDesc(name, security),
				  function(function)
			{
				declareSignature();
			}
		
		public:
			virtual void execute(DescribedBase* instance, Arguments& arguments) const
			{

				call<typename result_type>(boost::polymorphic_cast<Class*>(instance), arguments.returnValue);
			}

		private:
			template<typename ReturnType>
			void call(Class* o, Value& returnValue) const
			{
				returnValue = (o->*function)();
			}

			template<>
			void call<void>(Class* o, Value& returnValue) const
			{
				(o->*function)();
			}
		};

		// One argument
		template<typename Class, typename Function>
		class BoundFuncDesc<Class, Function, 1> : public FuncDesc<Class>
		{
		private:
			typedef typename boost::function_traits<Function>::result_type result_type;
			typedef typename boost::function_traits<Function>::arg1_type Arg1;

		public:
			typedef typename result_type (Class::*FunctionSig)(typename Arg1);

		private:
			typename FunctionSig function;
			Value default1;
  
		private:
			void declareSignature(const char* arg1Name)
			{
				signature.resultType = &Type::singleton<typename result_type>();
				signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
			}

		public:
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				Security security)
				: FuncDesc(name, security),
				  function(function),
				  default1()
			{
				declareSignature(arg1Name);
			}
			
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				typename Arg1 default1,
				Security security);
		
		public:
			virtual void execute(DescribedBase* instance, Arguments& arguments) const
			{
				Value arg1 = default1;
				arguments.get(1, arg1);


				call<typename result_type>(boost::polymorphic_cast<Class*>(instance), arguments.returnValue, arg1);
			}

		private:
			template<typename ReturnType>
			void call(Class* o, Value& returnValue, Value& arg1) const
			{
				returnValue = (o->*function)(arg1.convert<typename Arg1>());
			}

			template<>
			void call<void>(Class* o, Value& returnValue, Value& arg1) const
			{
				(o->*function)(arg1.convert<typename Arg1>());
			}
		};

		// Two arguments
		template<typename Class, typename Function>
		class BoundFuncDesc<Class, Function, 2> : public FuncDesc<Class>
		{
		private:
			typedef typename boost::function_traits<Function>::result_type result_type;
			typedef typename boost::function_traits<Function>::arg1_type Arg1;
			typedef typename boost::function_traits<Function>::arg2_type Arg2;

		public:
			typedef typename result_type (Class::*FunctionSig)(typename Arg1, typename Arg2);

		private:
			typename FunctionSig function;
			Value default1;
			Value default2;
  
		private:
			void declareSignature(const char* arg1Name, const char* arg2Name)
			{
				signature.resultType = &Type::singleton<typename result_type>();
				signature.addArgument(Name::declare(arg1Name, -1), Type::singleton<typename Arg1>(), default1);
				signature.addArgument(Name::declare(arg2Name, -1), Type::singleton<typename Arg2>(), default2);
			}

		public:
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				Security security);
			
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				typename Arg2 default2,
				Security security)
				: FuncDesc(name, security),
				  function(function),
				  default1(),
				  default2(default2)
			{
				declareSignature(arg1Name, arg2Name);
			}

			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				typename Arg1 default1,
				const char* arg2Name,
				typename Arg2 default2,
				Security security);
		
		public:
			virtual void execute(DescribedBase* instance, Arguments& arguments) const
			{
				Value arg1 = default1;
				arguments.get(1, arg1);
				Value arg2 = default2;
				arguments.get(2, arg2);


				call<typename result_type>(boost::polymorphic_cast<Class*>(instance), arguments.returnValue, arg1, arg2);
			}
		
		private:
			template<typename ReturnType>
			void call(Class* o, Value& returnValue, Value& arg1, Value& arg2) const
			{
				returnValue = (o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>());
			}

			template<>
			void call<void>(Class* o, Value& returnValue, Value& arg1, Value& arg2) const
			{
				(o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>());
			}
		};

		// Three arguments
		template<typename Class, typename Function>
		class BoundFuncDesc<Class, Function, 3> : public FuncDesc<Class>
		{
		private:
			typedef typename boost::function_traits<Function>::result_type result_type;
			typedef typename boost::function_traits<Function>::arg1_type Arg1;
			typedef typename boost::function_traits<Function>::arg2_type Arg2;
			typedef typename boost::function_traits<Function>::arg3_type Arg3;

		public:
			typedef typename result_type (Class::*FunctionSig)(typename Arg1, typename Arg2, typename Arg3);

		private:
			typename FunctionSig function;
			Value default1;
			Value default2;
			Value default3;
  
		private:
			void declareSignature(const char* arg1Name, const char* arg2Name, const char* arg3Name);

		public:
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				const char* arg3Name,
				Security security);
			
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				const char* arg3Name,
				typename Arg3 default3,
				Security security);

			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				typename Arg2 default2,
				const char* arg3Name,
				typename Arg3 default3,
				Security security);

			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				typename Arg1 default1,
				const char* arg2Name,
				typename Arg2 default2,
				const char* arg3Name,
				typename Arg3 default3,
				Security security);
		
		public:
			virtual void execute(DescribedBase* instance, Arguments& arguments) const;

		private:
			// Calls the function and stores its result. INFERRED: 0041c610 (DHTMLWindow Bind) goes through a separate call<void> (0041c560).
			template<typename ReturnType>
			void call(Class* o, Value& returnValue, Value& arg1, Value& arg2, Value& arg3) const
			{
				returnValue = (o->*function)(
				    arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>(), arg3.convert<typename Arg3>());
			}

			template<>
			void call<void>(Class* o, Value& returnValue, Value& arg1, Value& arg2, Value& arg3) const
			{
				(o->*function)(arg1.convert<typename Arg1>(), arg2.convert<typename Arg2>(), arg3.convert<typename Arg3>());
			}
		};

		// Four arguments
		template<typename Class, typename Function>
		class BoundFuncDesc<Class, Function, 4> : public FuncDesc<Class>
		{
		private:
			typedef typename boost::function_traits<Function>::result_type result_type;
			typedef typename boost::function_traits<Function>::arg1_type Arg1;
			typedef typename boost::function_traits<Function>::arg2_type Arg2;
			typedef typename boost::function_traits<Function>::arg3_type Arg3;
			typedef typename boost::function_traits<Function>::arg4_type Arg4;

		public:
			typedef typename result_type (Class::*FunctionSig)(typename Arg1, typename Arg2, typename Arg3, typename Arg4);

		private:
			typename FunctionSig function;
			Value default1;
			Value default2;
			Value default3;
			Value default4;
  
		private:
			void declareSignature(const char* arg1Name, const char* arg2Name, const char* arg3Name, const char* arg4Name);

		public:
			//BoundFuncDesc(const BoundFuncDesc&);
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				const char* arg3Name,
				const char* arg4Name,
				Security security);
			
			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				const char* arg3Name,
				const char* arg4Name,
				typename Arg4 default4,
				Security security);

			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				const char* arg3Name,
				typename Arg3 default3,
				const char* arg4Name,
				typename Arg4 default4,
				Security security);

			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				const char* arg2Name,
				typename Arg2 default2,
				const char* arg3Name,
				typename Arg3 default3,
				const char* arg4Name,
				typename Arg4 default4,
				Security security);

			BoundFuncDesc(
				typename FunctionSig function,
				const char* name,
				const char* arg1Name,
				typename Arg1 default1,
				const char* arg2Name,
				typename Arg2 default2,
				const char* arg3Name,
				typename Arg3 default3,
				const char* arg4Name,
				typename Arg4 default4,
				Security security);
		
		public:
			virtual void execute(DescribedBase* instance, Arguments& arguments) const;
		};
	}
}

#ifdef __LAYOUT_OVERLAY__
#include "reflection/reflection.inl"
#endif
