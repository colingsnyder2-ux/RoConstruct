// Reflection_property.cpp
// Property descriptors, reflection types, and Boost worker-thread utilities.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CPropGrid.h"
#include "Network/Players.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Workspace.h"
#include "CRenderSettings.h"
#include "v8datamodel/TimerService.h"
#include "v8datamodel/Tool.h"
#include "util/Sound.h"
#include "script/ThreadRef.h"
#include <boost/iostreams/copy.hpp>
#include "script/ScriptContext.h"
#include "v8datamodel/Selection.h"
#include "CRobloxView.h"
#include "v8datamodel/Clothing.h"
#include "reflection/Metadata.h"
#include "v8datamodel/ModelInstance.h"

namespace RBX
{
	namespace Reflection
	{
		std::vector<const EnumDescriptor*>& EnumDescriptor::allEnums()
		{
			static std::vector<const EnumDescriptor*> enums;
			return enums;
		}

		std::vector<const EnumDescriptor*>::const_iterator EnumDescriptor::enumsBegin()
		{
			return allEnums().begin();
		}

		std::vector<const EnumDescriptor*>::const_iterator EnumDescriptor::enumsEnd()
		{
			return allEnums().end();
		}

		std::map<const Name*, const EnumDescriptor*>& EnumDescriptor::allEnumsByName()
		{
			static std::map<const Name*, const EnumDescriptor*> enums;
			return enums;
		}

		EnumDescriptor::EnumDescriptor(const char* typeName, const type_info& type)
		    : Type(typeName, type, "token"), allItems(), enumCount(0), enumCountMSB(0)
		{
			allEnums().push_back(this);
			allEnumsByName()[&name] = this;
		}

		template <>
		const Type& Type::singleton<boost::shared_ptr<DescribedBase> >()
		{
			static Type type("Object", typeid(boost::shared_ptr<DescribedBase>));
			return type;
		}

		template <>
		const Type& Type::singleton<boost::shared_ptr<Instance> >()
		{
			static Type type("Instance", typeid(boost::shared_ptr<Instance>));
			return type;
		}

		template <>
		const Type& Type::singleton<boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > >()
		{
			static Type type("Objects", typeid(boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >));
			return type;
		}

		template <>
		const Type& Type::singleton<int>()
		{
			static Type type("int", typeid(int));
			return type;
		}

		template <>
		const Type& Type::singleton<bool>()
		{
			static Type type("bool", typeid(bool));
			return type;
		}

		template <>
		const Type& Type::singleton<float>()
		{
			static Type type("float", typeid(float));
			return type;
		}

		template <>
		const Type& Type::singleton<double>()
		{
			static Type type("double", typeid(double));
			return type;
		}

		template <>
		const Type& Type::singleton<ContentId>()
		{
			static Type type("Content", typeid(ContentId));
			return type;
		}

		template <>
		const Type& Type::singleton<std::string>()
		{
			static Type type("string", typeid(std::string));
			return type;
		}

		template <>
		const Type& Type::singleton<G3D::Vector3>()
		{
			static Type type("Vector3", typeid(G3D::Vector3));
			return type;
		}

		template <>
		const Type& Type::singleton<G3D::Vector2int16>()
		{
			static Type type("Vector2int16", typeid(G3D::Vector2int16));
			return type;
		}

		template <>
		const Type& Type::singleton<G3D::Color3>()
		{
			static Type type("Color3", typeid(G3D::Color3));
			return type;
		}

		template <>
		const Type& Type::singleton<ValueCollection>()
		{
			static Type type("Table", typeid(ValueCollection));
			return type;
		}

		template <>
		const Type& Type::singleton<BrickColor>()
		{
			static Type type("BrickColor", typeid(BrickColor), "int");
			return type;
		}

		// Serializes the property to an XML element, returning null if it may not be written.
		XmlElement* PropertyDescriptor::write(const DescribedBase* instance, bool ignoreWriteProtection) const
		{
			if (!ignoreWriteProtection)
			{
				if (isReadOnly())
				{
					return NULL;
				}

				if (!canStreamWrite())
				{
					return NULL;
				}
			}

			XmlElement* element = new XmlElement(type.tag);

			element->addAttribute<const RBX::Name*>(name_name, &name);

			writeValue(instance, element);

			return element;
		}

		PropertyDescriptor::PropertyDescriptor(ClassDescriptor& classDescriptor, const Type& type, const char* name,
		    const char* category, Functionality flags)
		    : MemberDescriptor(classDescriptor, name, category),
		      bIsPublic(flags & UI),
		      bCanStreamWrite((flags & STREAMING) >> 2),
		      type(type)
		{
			classDescriptor.PropertyContainer::declare(this);
		}

		EnumDescriptor::~EnumDescriptor()
		{
			allEnums().erase(std::find(allEnums().begin(), allEnums().end(), this));
		}

		std::string PropertyDescriptor::getStringValue(const DescribedBase* instance) const
		{
			hasStringValue();
			return std::string("");
		}

		// INFERRED: ModelInstance* is a reference-typed value; the Type is the generic "Object" type of the reference
		// family
		template <>
		const Type& Type::singleton<ModelInstance*>()
		{
			static Type type("Object", typeid(ModelInstance*));
			return type;
		}

		// An enum property's type descriptor is the enum's own descriptor.
		template <>
		const Type& Type::singleton<HopperBin::BinType>()
		{
			return EnumDesc<HopperBin::BinType>::singleton();
		}
	}

	template <>
	std::string StringConverter<G3D::Vector2int16>::convertToString(const G3D::Vector2int16& value)
	{
		std::string result = StringConverter<int>::convertToString(value.x);
		result += ", ";
		result += StringConverter<int>::convertToString(value.y);
		return result;
	}

	namespace Reflection
	{
		// INFERRED: header-inline in the exe (no address); returns the member.
		const SignatureDescriptor& SignalDescriptor::getSignature() const
		{
			return signature;
		}

		bool PropertyDescriptor::isPublic() const
		{
			return bIsPublic;
		}

		bool EnumPropertyDescriptor::isWriteOnly() const
		{
			return false;
		}
		void EnumPropertyDescriptor::getVariant(const DescribedBase* instance, Value& value) const
		{
			value = getEnumValue(instance);
		}
		void EnumPropertyDescriptor::setVariant(DescribedBase* instance, const Value& value) const
		{
			setEnumValue(instance, value.get<int>());
		}
	}

	SimBody::~SimBody() {}

	namespace Reflection
	{
		bool PropertyDescriptor::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

// INFERRED: generates the dynamic atexit destructor.

		void PropertyDescriptor::read(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			readValue(instance, element, binder);
		}

		template<>
		const Type& Type::singleton<const PropertyDescriptor*>()
		{
			static Type type("Property", typeid(const PropertyDescriptor*));
			return type;
		}

		template<>
		const Type& Type::singleton<Lua::FunctionRef>()
		{
			static Type type("Function", typeid(Lua::FunctionRef));
			return type;
		}

		template<>
		const Type& Type::singleton<void>()
		{
			static Type type("void", typeid(void));
			return type;
		}

		template<>
		const Type& Type::singleton<G3D::CoordinateFrame>()
		{
			static Type type("CoordinateFrame", typeid(G3D::CoordinateFrame));
			return type;
		}

		Value::Value() : _type(&Type::singleton<void>()) {}

		SignatureDescriptor::SignatureDescriptor() : resultType(&Type::singleton<void>()) {}

		void SignatureDescriptor::addArgument(const Name& name, const Type& type, const Value& defaultValue)
		{
			Item item = {&name, &type, defaultValue};
			arguments.push_back(item);
		}
	}
}

inline CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner) : grid(owner)
{
	addClass(&descriptor->owner);
}

namespace RBX
{
	namespace boost_detail
	{
		boost::thread_specific_ptr<std::string>* foo;
		boost::once_flag once_init_foo = BOOST_ONCE_INIT;

		void init_foo()
		{
			static boost::thread_specific_ptr<std::string> value;
			foo = &value;
		}
	}

	void set_thread_name(const char* name);

	class ThreadPrioritySetter
	{
	private:
		const int old;
		bool success;

	public:
		ThreadPrioritySetter(int priority)
		    : old(GetThreadPriority(GetCurrentThread())),
		      success(SetThreadPriority(GetCurrentThread(), priority) == TRUE)
		{
		}

		~ThreadPrioritySetter()
		{
			if (success)
				SetThreadPriority(GetCurrentThread(), old);
		}
	};

	// Thread entry that names the thread, sets its priority and runs the function, catching exceptions.
	// INFERRED signature, the thread priority (ebp+0x28) follows the by-value name.
	void run_in_background(const boost::function0<void>& threadfunc, std::string name, int priority)
	{
		try
		{
			set_thread_name(name.c_str());

			ThreadPrioritySetter set(priority);
			threadfunc();
		}
		catch (std::exception& ex)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Crashed via C++ exception in thread_function:", ex.what());
		}
	}
}

extern const char* defaultThreadName;

// Returns the current thread's name, or the default name if none was set.
const char* currentThreadName()
{
	boost::call_once(&RBX::boost_detail::init_foo, RBX::boost_detail::once_init_foo);
	std::string* name = RBX::boost_detail::foo->get();
	return name ? name->c_str() : defaultThreadName;
}

const char* defaultThreadName = "rbx_thread";

namespace RBX
{
	bool threadNamingEnabled;

	// Thread naming hook; its guarded body is empty here.
	void SetThreadName(DWORD, const char*)
	{
		if (threadNamingEnabled)
		{
			__try
			{
			}
			__except (EXCEPTION_CONTINUE_EXECUTION)
			{
			}
		}
	}

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority); // INFERRED: 2008 takes a thread priority

	worker_thread::worker_thread(const boost::function0<enum work_result>& work_function, const char* name)
	    : _data(new data()), thread(background_function(boost::bind(&threadProc, _data, work_function), name, -1))
	{
	}

	// Asks the worker thread to stop and wakes it.
	worker_thread::~worker_thread()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->endRequest = true;
		_data->wakeCondition.notify_all();
	}

	// Asks the worker thread to stop and waits for it to finish.
	void worker_thread::join()
	{
		{
			boost::mutex::scoped_lock scoped_lock(_data->sync);
			_data->endRequest = true;
			_data->wakeCondition.notify_all();
		}

		thread.join();
	}

	void worker_thread::wake()
	{
		boost::mutex::scoped_lock scoped_lock(_data->sync);
		_data->wakeCondition.notify_all();
	}

	static bool keepRunning(bool endRequest)
	{
		if (endRequest)
			return false;
		return true;
	}

	// Runs the work function until told to end, sleeping when there is nothing more to do.
	void worker_thread::threadProc(
	    boost::shared_ptr<data> data, const boost::function0<enum work_result>& work_function)
	{
		while (true)
		{
			if (!keepRunning(data->endRequest))
				break;
			if (work_function() == more)
				continue;
			boost::mutex::scoped_lock scoped_lock(data->sync);
			data->wakeCondition.wait(scoped_lock);
		}
	}

	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name, int priority)
	{
		return boost::bind(&run_in_background, threadfunc, std::string(name), priority);
	}

	// Stores the thread name in thread-local storage and tells the debugger.
	void set_thread_name(const char* name)
	{
		std::string* value = new std::string(name);
		boost::call_once(&boost_detail::init_foo, boost_detail::once_init_foo);
		boost_detail::foo->reset(value);
		SetThreadName(GetCurrentThreadId(), name);
	}
}
