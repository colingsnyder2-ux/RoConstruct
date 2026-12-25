// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Visit.h"
#include "util/Http.h"
#include <boost/thread.hpp>
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/Seat.h"
#include "v8datamodel/Sparkles.h"
#include "util/Object.h"
#include <string>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/JointInstance.h"
#include "reflection/reflection.inl"
#include "reflection/property.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/Mouse.h"
#include "Network/Players.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/Instance.h"
#include "v8datamodel/HistoryRecord.h"
#include <G3D/ReferenceCount.h>
#include "CRenderSettings.h"

namespace RBX
{
	namespace Reflection
	{
		// N=2 ctor #1 (reflection.h declares it, no shared header defines it; same body as AppLeaves2008DHTMLWindow.cpp).
		template<typename Class, typename Function>
		BoundFuncDesc<Class, Function, 2>::BoundFuncDesc(
		    typename BoundFuncDesc<Class, Function, 2>::FunctionSig function, const char* name, const char* arg1Name,
		    const char* arg2Name, Security security)
		    : FuncDesc<Class>(name, security),
		      function(function),
		      default1(),
		      default2()
		{
			declareSignature(arg1Name, arg2Name);
		}
	}
}

// INFERRED: security value 4 is pushed by the initializers 007f5ba0 / 007f5bd0 / 007f5c00; function.h names only 0 and 1.
static RBX::Reflection::BoundFuncDesc<RBX::Visit, void(std::string), 1> UploadUrlFunction(
    &RBX::Visit::setUploadUrl, "SetUploadUrl", "url", (RBX::Reflection::FunctionDescriptor::Security)4);
static RBX::Reflection::BoundFuncDesc<RBX::Visit, std::string(void), 0> getUploadUrl(
    &RBX::Visit::getUploadUrl, "GetUploadUrl", (RBX::Reflection::FunctionDescriptor::Security)4);
static RBX::Reflection::BoundFuncDesc<RBX::Visit, void(std::string, int), 2> desc_setPing(
    &RBX::Visit::setPing, "SetPing", "pingUrl", "interval", (RBX::Reflection::FunctionDescriptor::Security)4);

// 2008-06 native rows of the Creatable / FactoryProduct block 005c0a20..005c33ff and 005c3da0..005c3ecf inside the
// application range 005bc000..005c8000. All headers are
// read-only here.
//
// The block is one run of compiler-emitted template instances, in the unit that also holds the class-registration
// constructor 005c3ca0 (it calls every Described<C>::classDescriptor() of the classes below) and ObjectValue. Each
// class has up to four bodies, in link order:
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B; counted by creatable-shared-count);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 / 122 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter()));
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the Creator vtable 0083882c..00838aac):
//     calls Creatable<Instance>::create<C>() and returns it as shared_ptr<Object>.
// Classes in link order: ClickDetector, Explosion, FlagStand, FlagStandService, ForceField, GeometryService, BodyGyro,
// BodyForce, BodyThrust, BodyPosition, BodyVelocity, BodyAngularVelocity, Rocket, DebrisService, Seat, Sparkles, and
// ObjectValue (shared_ptr 005c2b90, create 005c3da0, Creator 005c3e20). The ForceField, GeometryService and
// DebrisService shared_ptr / create rows are counted by their own receipts; only their Creator rows are built here.
// sizeof(C) comes from the native headers and is checked by the malloc size each create<C> passes.

// 007f5c40 (5 bytes): `jmp fn_005c8b00`.
// Original assembly (roc native-asm 2008-06 007f5c40):
//     007f5c40  jmp 0x5c8b00  ; fn_005c8b00 [unit? RBX::LaserTool]
// The wrapper's destructor label (??1BallBallContact@RBX@@UAE@XZ) is an INFERRED
// name and is inconsistent with the real target: 005c8b00 is a 86-byte static
// singleton/critical-section getter (returns 0x9796d4 after InitializeCriticalSection),
// not a destructor.  INFERRED: the forwarder name sub_007f5c40 and the target
// prototype name sub_005c8b00 are placeholders; identity is carried by the jump
// relocation to the original target.  No class/struct/union/extern variable is
// defined here (owner rule).
void* sub_005c8b00();

void* sub_007f5c40()
{
	return sub_005c8b00();
}

// 005c4710: forwarding thunk generated from its proven jump target

// INFERRED: 005c4710 is a 5-byte jump to RBX::FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit>::~FactoryProduct<class RBX::Visit,class RBX::Instance,RBX::sVisit>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_005c4710 : RBX::FactoryProduct<class RBX::Visit, class RBX::Instance, RBX::sVisit>
{
	~Thunk_005c4710();
};

Thunk_005c4710::~Thunk_005c4710() {}

template class RBX::Reflection::BoundFuncDesc<RBX::Visit,
    void __cdecl(std::basic_string<char, std::char_traits<char>, std::allocator<char> >, int), 2>;
template class boost::function0<enum RBX::worker_thread::work_result, std::allocator<boost::function_base> >;
template class boost::scoped_ptr<RBX::worker_thread>;
template boost::shared_ptr<RBX::ClickDetector> RBX::Creatable<RBX::Instance>::create<RBX::ClickDetector>();
template boost::shared_ptr<RBX::Explosion> RBX::Creatable<RBX::Instance>::create<RBX::Explosion>();
template boost::shared_ptr<RBX::FlagStand> RBX::Creatable<RBX::Instance>::create<RBX::FlagStand>();
template boost::shared_ptr<RBX::FlagStandService> RBX::Creatable<RBX::Instance>::create<RBX::FlagStandService>();
template boost::shared_ptr<RBX::BodyGyro> RBX::Creatable<RBX::Instance>::create<RBX::BodyGyro>();
template boost::shared_ptr<RBX::BodyForce> RBX::Creatable<RBX::Instance>::create<RBX::BodyForce>();
template boost::shared_ptr<RBX::BodyThrust> RBX::Creatable<RBX::Instance>::create<RBX::BodyThrust>();
template boost::shared_ptr<RBX::BodyPosition> RBX::Creatable<RBX::Instance>::create<RBX::BodyPosition>();
template boost::shared_ptr<RBX::BodyVelocity> RBX::Creatable<RBX::Instance>::create<RBX::BodyVelocity>();
template boost::shared_ptr<RBX::BodyAngularVelocity> RBX::Creatable<RBX::Instance>::create<RBX::BodyAngularVelocity>();
template boost::shared_ptr<RBX::Rocket> RBX::Creatable<RBX::Instance>::create<RBX::Rocket>();
template boost::shared_ptr<RBX::Seat> RBX::Creatable<RBX::Instance>::create<RBX::Seat>();
template boost::shared_ptr<RBX::Sparkles> RBX::Creatable<RBX::Instance>::create<RBX::Sparkles>();
template boost::shared_ptr<RBX::ObjectValue> RBX::Creatable<RBX::Instance>::create<RBX::ObjectValue>();
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ClickDetector, RBX::Instance,
    RBX::sClickDetector>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Explosion, RBX::Instance,
    RBX::sExplosion>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::FlagStand, RBX::PartInstance,
    RBX::sFlagStand>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::FlagStandService, RBX::Instance,
    RBX::sFlagStandService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ForceField, RBX::Instance,
    RBX::sForceField>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::GeometryService, RBX::Instance,
    RBX::sGeometryService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyGyro, RBX::BodyMover,
    RBX::sBodyGyro>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyForce, RBX::BodyMover,
    RBX::sBodyForce>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyThrust, RBX::BodyMover,
    RBX::sBodyThrust>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyPosition, RBX::BodyMover,
    RBX::sBodyPosition>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyVelocity, RBX::BodyMover,
    RBX::sBodyVelocity>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::BodyAngularVelocity, RBX::BodyMover,
    RBX::sBodyAngularVelocity>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Rocket, RBX::BodyMover,
    RBX::sRocket>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::DebrisService, RBX::Instance,
    RBX::sDebrisService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Seat, RBX::PartInstance, RBX::sSeat>::Creator::create()
    const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Sparkles, RBX::Instance,
    RBX::sSparkles>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::ObjectValue, RBX::Instance,
    RBX::sObjectValue>::Creator::create() const;
template class RBX::Reflection::BoundFuncDesc<class RBX::Visit,
    class std::basic_string<char, struct std::char_traits<char>, class std::allocator<char> > __cdecl(void), 0>;

namespace RBX
{
	namespace
	{
		// INFERRED: the original inlines Http's constructor and destructor; the destructor is out of line in
		// the header, so this file-local mirror of the Http layout (two std::string members at offsets 0 and
		// 0x1c, no vtable) is used instead, and Http::get is called through a cast.
		struct PingHttp
		{
			std::string url;
			std::string extra;

			PingHttp(const std::string& u) : url(u), extra() {}
		};
	}

	worker_thread::work_result Visit::ping(std::string url, int interval)
	{
		try
		{
			std::string message;
			PingHttp h(url);
			reinterpret_cast<Http*>(&h)->get(message);
		}
		catch (...)
		{
			// INFERRED: the 2008 handler is an empty catch(...) that resumes at 005c464b (no failure message)
		}

		boost::xtime xt;
		boost::xtime_get(&xt, boost::TIME_UTC);

		xt.sec += interval;

		boost::thread::sleep(xt);

		return worker_thread::more;
	}
}

// ---- END AppUnit5BC_2008Creators.cpp ----

namespace RBX
{
	template const Name& Name::declare<sExplosion>();
	template const Name& Name::declare<sFlagStandService>();
	template const Name& Name::declare<sObjectValue>();

	namespace Reflection
	{
		template ClassDescriptor& Described<Explosion, sExplosion,
		    FactoryProduct<Explosion, Instance, sExplosion> >::classDescriptor();
		template ClassDescriptor& Described<FlagStandService, sFlagStandService,
		    FactoryProduct<FlagStandService, Instance, sFlagStandService> >::classDescriptor();
		template ClassDescriptor& Described<Visit, sVisit, FactoryProduct<Visit, Instance, sVisit> >::classDescriptor();
		template ClassDescriptor& Described<JointInstance, sJointInstance,
		    NonFactoryProduct<Instance, sJointInstance> >::classDescriptor();
		template ClassDescriptor& Described<ObjectValue, sObjectValue,
		    FactoryProduct<ObjectValue, Instance, sObjectValue> >::classDescriptor();
	}

	// ---- END AppUnit5BC_2008Descriptors.cpp ----

	// Template members the shared headers only declare (same definitions as ClickDetector.cpp / Team.cpp).

	Visit::Visit() : uploadUrl("NoVisit")
	{
		setName("Visit");
	}

	Visit::~Visit() {}

	void Visit::setPing(std::string url, int interval)
	{
		if (url != "")
		{
			pingThread.reset(new worker_thread(boost::bind(&Visit::ping, url, interval), "rbx_visit"));
		}
		else
		{
			pingThread.reset();
		}
	}

}

// ---- END AppUnit5BC_2008Visit.cpp ----

namespace RBX
{
	template boost::shared_ptr<Object> FactoryProduct<Visit, Instance, sVisit>::Creator::create() const;
}

// ---- merged from TPDDouble.cpp ----
namespace RBX
{
	namespace Reflection
	{
		template<>
		bool TypedPropertyDescriptor<double>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			const double value = getValue(a);
			return getValue(b) == value;
		}

		template<>
		void TypedPropertyDescriptor<double>::writeValue(const DescribedBase* instance, XmlElement* element) const
		{
			element->setValue(getValue(instance));
		}

		template<>
		void TypedPropertyDescriptor<double>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			if (!element->isXsiNil())
			{
				double value;
				if (element->getValue(value))
					getset->setValue(instance, value);
			}
		}

		template class TypedPropertyDescriptor<
		    double>; // emits the in-class equalValues specialization through the vtable

	}
}

// ---- merged from RefPropDescriptorBatchB.cpp ----
namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* object) const
		{
			return getset->getValue(object);
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* object) const
		{
			return getValue(object);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::assignIDREF(
		    DescribedBase* instance, const InstanceHandle& handle) const
		{
			boost::shared_ptr<Instance> target = handle.getTarget();
			// INFERRED: static_cast (no pointer adjustment, no RTTI): every instance is identical-code folded with the
			getset->setValue(instance, static_cast<ReturnType*>(target.get()));
		}

#define INSTANTIATE(C, R)                                                                                              \
	template DescribedBase* RefPropDescriptor<C, R>::getRefValue(const DescribedBase*) const;                          \
	template void RefPropDescriptor<C, R>::assignIDREF(DescribedBase*, const InstanceHandle&) const;
		INSTANTIATE(AutoJoint, PartInstance)
		INSTANTIATE(Camera, Instance)
		INSTANTIATE(Humanoid, PartInstance)
		INSTANTIATE(ModelInstance, PartInstance)
		INSTANTIATE(Mouse, PartInstance)
		INSTANTIATE(ObjectValue, Instance)
		INSTANTIATE(Network::Player, ModelInstance)
		INSTANTIATE(Network::Players, Network::Player)
		INSTANTIATE(Rocket, PartInstance)
		INSTANTIATE(VelocityMotor, Hole)
		INSTANTIATE(Workspace, Camera)
#undef INSTANTIATE
	}
}

// ---- merged from StdMapInstancePtrHistoryItem.cpp ----
// INFERRED: no class headers were provided, so the layout is reconstructed from the disassembly offsets.
// Unwind state numbers and exact byte output have not been checked against the original.

struct type_info;

struct GraphicsModeDesc
{
	void* vtbl;          // 0x00 (set after the EnumDescriptor base ctor)
	char base[0x2c];     // EnumDescriptor base remainder
	char mapA[0x20];     // 0x30 std::map-like tree
	char mapB[0x20];     // 0x50 std::map-like tree
	char lists[5][0x18]; // 0x70, 0x88, 0xa0, 0xb8, 0xd0
};

extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const type_info* ti);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" char g_00815ed4[];          // vtable
extern "C" const type_info g_00931434; // INFERRED: typeid(GraphicsMode)

// INFERRED: 5 small list-like members, each with a 4-byte sentinel node pointing back at the owner
static inline void initList(char* p)
{
	int* node = (int*)::operator new(4);
	int* head;
	if (node != 0)
	{
		*node = (int)p;
		head = node;
	}
	else
	{
		head = 0;
	}
	int* L = (int*)p;
	L[0] = (int)head;
	L[3] = 0;
	L[4] = 0;
	L[5] = 0;
}

extern "C" GraphicsModeDesc* __fastcall fn_004471e0(GraphicsModeDesc* self, int unusedEdx)
{
	char t1, t2;
	fn_0056c590(self, 0, "GraphicsMode", &g_00931434);
	self->vtbl = g_00815ed4;
	fn_00446110(self->mapA, 0, &t2, &t1);
	fn_00446110(self->mapB, 0, &t2, &t1);
	for (int i = 0; i < 5; ++i)
		initList(self->lists[i]);
	fn_0064d530(self, 0, 1, "Automatic");
	fn_0064d530(self, 0, 2, "OpenGL stable");
	fn_0064d530(self, 0, 3, "Direct3D experimental");
	fn_0064d530(self, 0, 4, "OpenGL experimental");
	fn_0064d530(self, 0, 5, "No Graphics");
	return self;
}

// INFERRED: callee is Ogre::Quaternion(const Radian&, const Vector3&); no native def, declared as fn_ extern.
// INFERRED: self+0xc holds a pointer to the Radian; self itself is the axis Vector3.
struct Fn540630Self
{
	int pad[3];
	void* radian; // +0xc
};

extern "C" void* __fastcall fn_005426f0(void* out, int unusedEdx, void* radian, void* axis);

extern "C" void* __fastcall fn_00540630(Fn540630Self* self, int unusedEdx, void* out)
{
	fn_005426f0(out, 0, self->radian, self);
	return out;
}

extern "C" int __fastcall fn_00540ed0(void* self, int unusedEdx, int a1);

namespace Wml
{
	template<class Real>
	class ConvexHull2
	{
	public:
		struct SortedVertex
		{
			bool operator!=(const SortedVertex& rhs) const;
		};
	};

	// INFERRED: operator!= is !(*this == rhs); fn_00540ed0 is operator==.
	template<>
	bool ConvexHull2<float>::SortedVertex::operator!=(const SortedVertex& rhs) const
	{
		return !(fn_00540ed0((void*)this, 0, (int)&rhs) & 0xFF);
	}
}

// INFERRED: mangled name puts the class under PlayerNativeMaterial, not RBX::ViewNew; layout follows 004d7460.
// INFERRED: self-contained G3D refcount stand-ins; the header chain needs OgreMaterial.h, which is not on the include path.
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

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

template class std::_Tree<std::_Tmap_traits<RBX::Instance*, RBX::HistoryItem, std::less<RBX::Instance*>,
    std::allocator<std::pair<RBX::Instance* const, RBX::HistoryItem> >, 0> >;

// ---- merged from EnumPropDescriptorCRenderSettingsMethods.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::BevelMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::ShadowMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AASamples const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: MSVCR90 import (called via indirect [0x802890]); not declared by the headers used here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is std::vector<T*>::resize(n, val) with MSVC 2008 checked iterators.
// Layout: +0 proxy/container, +0xc _Myfirst, +0x10 _Mylast.
struct VecIter
{
	void* proxy;
	int* ptr;
};

struct PtrVector
{
	void* proxy; // +0
	int pad[2];  // +4, +8
	int* first;  // +0xc
	int* last;   // +0x10
};

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+(ptrdiff_t)
extern "C" VecIter* __fastcall fn_0064a900(VecIter* self, int unusedEdx, VecIter* ret, int n);
// INFERRED: vector::erase(first, last)
extern "C" void __fastcall fn_00445dc0(PtrVector* self, int unusedEdx, VecIter* ret, VecIter f, VecIter l);

extern "C" void __fastcall fn_004c7d20(PtrVector* self, int unusedEdx, unsigned int newSize, int val)
{
	int* first = self->first;
	int* last = self->last;
	unsigned int size = (unsigned int)(last - first);

	if (newSize > size)
	{
		if (first > last)
			_invalid_parameter_noinfo();
		fn_004c7a90(
		    self, 0, (int)self->proxy, (int)last, (int)(newSize - (unsigned int)(self->last - self->first)), (int)&val);
		return;
	}
	if (newSize < size)
	{
		if (first > last)
			_invalid_parameter_noinfo();
		void* proxy = self->proxy;
		int* b = self->first;
		if (b > self->last)
			_invalid_parameter_noinfo();
		VecIter it;
		it.proxy = self->proxy;
		it.ptr = b;
		VecIter tmp;
		VecIter* r = fn_0064a900(&it, 0, &tmp, (int)newSize);
		VecIter lastIt;
		lastIt.proxy = proxy;
		lastIt.ptr = last;
		VecIter out;
		fn_00445dc0(self, 0, &out, *r, lastIt);
	}
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::restore (+ inlined link).
struct Local_004c9930_Node;

struct Local_004c9930_ParentRef
{
	unsigned int* r;

	operator Local_004c9930_Node*() const { return (Local_004c9930_Node*)(*r & ~1u); }

	Local_004c9930_ParentRef& operator=(Local_004c9930_Node* p)
	{
		*r = (unsigned int)p | (*r & 1u);
		return *this;
	}
};

struct Local_004c9930_Node
{
	unsigned int parentcolor_;
	Local_004c9930_Node* left_;
	Local_004c9930_Node* right_;

	Local_004c9930_ParentRef parent()
	{
		Local_004c9930_ParentRef p;
		p.r = &parentcolor_;
		return p;
	}

	Local_004c9930_Node*& left() { return left_; }

	Local_004c9930_Node*& right() { return right_; }
};

extern "C" void fn_004c6710(Local_004c9930_Node*& x);
extern "C" void fn_004c6870(Local_004c9930_Node* x, Local_004c9930_ParentRef root);

static inline void link_node(
    Local_004c9930_Node* x, bool to_right, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
	if (!to_right)
	{
		position->left() = x;
		if (position == header)
		{
			header->parent() = x;
			header->right() = x;
		}
		else if (position == header->left())
		{
			header->left() = x;
		}
	}
	else
	{
		position->right() = x;
		if (position == header->right())
		{
			header->right() = x;
		}
	}
	x->parent() = position;
	x->left() = 0;
	x->right() = 0;
	fn_004c6870(x, header->parent());
}

extern "C" void fn_004c9930(Local_004c9930_Node* x, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
	if (position->left() == 0 || position->left() == header)
	{
		link_node(x, false, position, header);
	}
	else
	{
		fn_004c6710(position);
		link_node(x, true, position, header);
	}
}

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::FrameRateManagerMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::AntialiasingMode>;

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::GraphicsMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::BevelMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::ShadowMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::AASamples>;
