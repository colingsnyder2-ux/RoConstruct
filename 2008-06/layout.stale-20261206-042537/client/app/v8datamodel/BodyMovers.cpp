// =============================================================================
// gyro__BodyMovers.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/gyro__BodyMovers.cpp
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

#undef _RELEASEASSERT
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8datamodel/BodyMovers.h"
#include "v8datamodel/Rocket.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8kernel/Kernel2008.h"

namespace RBX
{

	char sBodyPosition[] = "BodyPosition";               // 0095c6e8
	char sBodyVelocity[] = "BodyVelocity";               // 0095c6f8
	char sBodyGyro[] = "BodyGyro";                       // 0095c708
	char sBodyAngularVelocity[] = "BodyAngularVelocity"; // 0095c714
	char sBodyForce[] = "BodyForce";                     // 0095c728
	char sBodyThrust[] = "BodyThrust";                   // 0095c734

	// Template members the shared headers only declare (same definitions as Team.cpp / Message.cpp).
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.

	// dup5: void __cdecl RBX::registerBodyMovers(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: __thiscall RBX::BodyMover::BodyMover(char const *) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: virtual __thiscall RBX::BodyMover::~BodyMover(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: virtual bool __thiscall RBX::BodyMover::askSetParent(class RBX::Instance const *)const  defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual void __thiscall RBX::BodyMover::onServiceProvider(class RBX::ServiceProvider cons defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual void __thiscall RBX::BodyMover::onAncestorChanged(struct RBX::AncestorChanged con defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual class RBX::Body * __thiscall RBX::BodyMover::getBody(int) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: static class RBX::Reflection::BoundProp<float,1> RBX::BodyGyro::prop_kP defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<float,1> RBX::BodyGyro::prop_kD defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyGyro::prop_maxTorque defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::CoordinateFrame,1> RBX::BodyGyro::prop_cf defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: __thiscall RBX::BodyGyro::BodyGyro(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: virtual void __thiscall RBX::BodyGyro::computeForce(float,bool) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: static class RBX::Reflection::BoundProp<float,1> RBX::BodyPosition::prop_kP defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<float,1> RBX::BodyPosition::prop_kD defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyPosition::prop_maxFor defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyPosition::prop_positi defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForceOld(
		&BodyPosition::getLastForce,
		"lastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyPosition, G3D::Vector3(void), 0> func_getLastForce(
		&BodyPosition::getLastForce,
		"GetLastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);

	// dup5: public: __thiscall RBX::BodyPosition::BodyPosition(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: class G3D::Vector3 __thiscall RBX::BodyPosition::getLastForce(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: static class RBX::Reflection::BoundProp<float,1> RBX::BodyVelocity::prop_kP defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyVelocity::prop_maxFor defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyVelocity::prop_veloci defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceVOld(
		&BodyVelocity::getLastForce,
		"lastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<BodyVelocity, G3D::Vector3(void), 0> func_getLastForceV(
		&BodyVelocity::getLastForce,
		"GetLastForce",
		Reflection::FunctionDescriptor::NeedTrustedCaller);

	// dup5: public: __thiscall RBX::BodyVelocity::BodyVelocity(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::BodyVelocity::preventBodySleep(void)const  defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: class G3D::Vector3 __thiscall RBX::BodyVelocity::getLastForce(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: static class RBX::Reflection::BoundProp<float,1> RBX::BodyAngularVelocity::prop_kP defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyAngularVelocity::prop defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyAngularVelocity::prop defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: __thiscall RBX::BodyAngularVelocity::BodyAngularVelocity(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::BodyAngularVelocity::preventBodySleep(void)const  defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyForce::prop_Force defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: __thiscall RBX::BodyForce::BodyForce(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::BodyForce::preventBodySleep(void)const  defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyThrust::prop_force defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
	// dup5: public: static class RBX::Reflection::BoundProp<class G3D::Vector3,1> RBX::BodyThrust::prop_location defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: public: __thiscall RBX::BodyThrust::BodyThrust(void) defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here

	// dup5: protected: virtual bool __thiscall RBX::BodyThrust::preventBodySleep(void)const  defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
}

template class boost::weak_ptr<RBX::PartInstance>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::RunService,RBX::Stepped> *,std::allocator<RBX::Listener<RBX::RunService,RBX::Stepped> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::RunService,RBX::Stepped> *,std::allocator<RBX::Listener<RBX::RunService,RBX::Stepped> *> >;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
// dup5: char * RBX::sBodyGyro defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
// dup5: char * RBX::sBodyForce defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
// dup5: char * RBX::sBodyThrust defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
// dup5: char * RBX::sBodyPosition defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
// dup5: char * RBX::sBodyVelocity defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
// dup5: char * RBX::sBodyAngularVelocity defined in native-classes/BodyMovers.cpp (obj BodyMovers.obj); definition dropped here
