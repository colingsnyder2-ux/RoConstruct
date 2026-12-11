// INFERRED: the analog is a 16-byte stub that forwards its first argument to
// Accoutrement::dropAllOthers(model, 0), so the body is just that call.
// INFERRED: the header path below is a guess at where Accoutrement is declared.
#include "v8datamodel/Accoutrement.h"

extern "C" void str_match(RBX::ModelInstance* model)
{
    RBX::Accoutrement::dropAllOthers(model, 0);
}

// Inactive 2008-06 native recovery: the ChangeHistoryService.cpp unit of the application range 00588000..0058c91f
// (ChangeHistoryService, HistoryRecord, HistoryItem), one translation unit as in the original. Layout from the
// committed read-only native v8datamodel/ChangeHistoryService.h / HistoryRecord.h (0x1a4 from 004150d0, HistoryRecord
// 0x40, HistoryItem 0x38; tests/NativeChangeHistoryLayout.cpp). Bodies consolidated from the ChangeHistory* /
// HistoryItem* / HistoryRecord* native-classes (their owners' per-method trials) into one unit; the original
// Instance::event_itemChanged definition is not part of this unit (its initializer is at 007f344b) and is omitted.
// Verified by tests/record_native_app_unit588_2008.py.
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8tree/Instance.h"
#include "security/SecurityContext.h"
#include <boost/bind.hpp>
#include <boost/checked_delete.hpp>
#include <algorithm>
#include <deque>
#include <stdexcept>

// The member-pointer argument type of applyProperty / unplayProperty / mergeProperty (v8datamodel/HistoryRecord.h):
// the std::for_each body 00588240 they are bound into (callers 00588486 / 005884b1 / 0058a0de / 0058bdf4) converts
// each map element into a temporary pair<const PropertyDescriptor*, Value> through 00587710 (copy of the key, Value
// clone through its vtable slot 2, call, destroy), so the 2008 parameter type is pair<const PropertyDescriptor*, Value>.
typedef std::pair<const RBX::Reflection::PropertyDescriptor*, RBX::Reflection::Value> HistoryPropertyArg;

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator&
RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
    ++iter;
    return *this;
}


static __forceinline RBX::HistoryItem* findHistoryItem(RBX::HistoryRecord* record, RBX::Instance* instance)
{
    RBX::HistoryRecord::iterator it = record->find(instance);
    return it != record->end() ? &it->second : NULL;
}


// dup5: public: __thiscall RBX::HistoryItem::HistoryItem(class RBX::ChangeHistoryService *,class boost::shar defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: struct RBX::HistoryItem * __thiscall RBX::HistoryRecord::get(class boost::shared_ptr<class R defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: __thiscall RBX::HistoryRecord::HistoryRecord(class RBX::ChangeHistoryService *) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::captureProperty(class RBX::Reflection::PropertyDescriptor  defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::reset(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::update(class RBX::Reflection::PropertyDescriptor const *) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::captureAll(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::capture(class RBX::Reflection::Property const &) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here


// dup5: public: void __thiscall RBX::HistoryItem::play(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

static __forceinline RBX::HistoryItem* lookup(RBX::HistoryRecord* record, RBX::Instance* object)
{
    RBX::HistoryRecord::iterator it = record->find(object);
    if (it == record->end()) return NULL;
    return &it->second;
}

// dup5: public: void __thiscall RBX::HistoryItem::unplay(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::applyProperty(struct std::pair<class RBX::Reflection::Prop defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here


// dup5: public: void __thiscall RBX::HistoryItem::unplayProperty(struct std::pair<class RBX::Reflection::Pro defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryRecord::play(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryRecord::unplay(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here


// dup5: public: __thiscall RBX::HistoryItem::HistoryItem(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryItem::mergeProperty(struct std::pair<class RBX::Reflection::Prop defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: bool __thiscall RBX::HistoryRecord::empty(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::HistoryRecord::merge(struct RBX::HistoryRecord *) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::ChangeHistoryService::commit(char const *) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::ChangeHistoryService::prepare(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::ChangeHistoryService::mergeFirst(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

namespace {
class RestoreFlag {
    bool& value;
    bool previous;
public:
    explicit RestoreFlag(bool& flag) : value(flag), previous(flag) { value = true; }
    ~RestoreFlag() { value = previous; }
};
}

// dup5: public: void __thiscall RBX::ChangeHistoryService::play(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::ChangeHistoryService::unplay(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: bool __thiscall RBX::ChangeHistoryService::queryPlay(class std::basic_string<char,struct std defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: bool __thiscall RBX::ChangeHistoryService::queryUnplay(class std::basic_string<char,struct s defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

namespace RBX {
template<> Reflection::ClassDescriptor& Reflection::Described<ChangeHistoryService, sChangeHistoryService,
    FactoryProduct<ChangeHistoryService, Instance, sChangeHistoryService> >::classDescriptor() {
    static Reflection::ClassDescriptor descriptor(Instance::classDescriptor(), "ChangeHistoryService");
    return descriptor;
}
// The DescribedCreatable(Arg0Type) template body is defined inline in reflection/reflection.h.
template DescribedCreatable<ChangeHistoryService,Instance,sChangeHistoryService>::DescribedCreatable(const char*);
}

namespace RBX {
// dup5: public: static class RBX::ChangeHistoryService * __cdecl RBX::ServiceProvider::find<class RBX::Chang defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: void __cdecl RBX::recordCameraHistory(char const *,class RBX::Instance const *) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here
}

// dup5: public: __thiscall RBX::ChangeHistoryService::ChangeHistoryService(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: virtual __thiscall RBX::ChangeHistoryService::~ChangeHistoryService(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: virtual void __thiscall RBX::ChangeHistoryService::onHistoryAdded(class boost::shared_ptr<cl defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: virtual void __thiscall RBX::ChangeHistoryService::onHistoryRemoving(class boost::shared_ptr defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: virtual void __thiscall RBX::ChangeHistoryService::onHistoryChanged(class boost::shared_ptr< defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

typedef std::list<RBX::HistoryRecord*>::iterator HistoryIterator;
namespace std {
template<> __forceinline boost::checked_deleter<RBX::HistoryRecord> for_each(
    HistoryIterator first, HistoryIterator last, boost::checked_deleter<RBX::HistoryRecord> deleter)
{
    _Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type begin(_CHECKED_BASE(first));
    _Checked_iterator_base_helper<HistoryIterator>::_Checked_iterator_base_type end(_CHECKED_BASE(last));
    for (; begin != end; ++begin) deleter(*begin);
    return deleter;
}
}

// dup5: public: void __thiscall RBX::ChangeHistoryService::reset(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: void __thiscall RBX::ChangeHistoryService::setEnabled(bool) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

// dup5: public: virtual void __thiscall RBX::ChangeHistoryService::onServiceProvider(class RBX::ServiceProvi defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

namespace RBX { namespace Reflection {
template<class S>
SignalDescImpl<2, S>::GenericSlotAdapter::GenericSlotAdapter(GenericSlotWrapper* wrapper)
    : wrapper(wrapper)
{
}

template<class S>
void SignalDescImpl<2, S>::GenericSlotAdapter::operator()(
    typename boost::function_traits<S>::arg1_type a, typename boost::function_traits<S>::arg2_type b)
{
    std::vector<boost::any> args(2);
    args[0] = a;
    args[1] = b;
    wrapper->execute(args);
}

template<class S>
boost::signals::connection SignalDescImpl<2, S>::connectGeneric(
    SignalInstance* instance, GenericSlotWrapper* wrapper, boost::signals::connect_position pos) const
{
    return static_cast<typename TSignalDesc<S>::TSignalInstance*>(instance)->connect(GenericSlotAdapter(wrapper), pos);
}
}}


// dup5: public: void __thiscall RBX::ChangeHistoryService::start(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here

namespace RBX {
// dup5: public: void __thiscall RBX::ChangeHistoryService::initializeBase(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here
}

namespace RBX {
// dup5: public: __thiscall RBX::HistoryRecord::~HistoryRecord(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here
}

namespace RBX {
// dup5: public: __thiscall RBX::HistoryItem::~HistoryItem(void) defined in native-classes/AppUnit588_2008ChangeHistory.cpp (obj AppUnit588_2008ChangeHistory.obj); definition dropped here
}

// 007215c0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Lighting2008.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sLighting>();

// 2008-06 native Creatable / FactoryProduct / Name template instances of the application range 00418000..00424000
// (inactive). Verified by tests/record_native_app_unit418_2008.py. All headers are read-only here.
//
// Two COMDAT runs of compiler-emitted template instances, each class with, in link order:
//   * boost::detail::shared_count(C*, Creatable<Instance>::Deleter) (131 B; counted by creatable-shared-count);
//   * boost::shared_ptr<C>(C*, Creatable<Instance>::Deleter) (171 B, the enable_shared_from_this hook-up);
//   * Creatable<Instance>::create<C>() (120 / 122 B: malloc(sizeof(C)), C(), shared_ptr<C>(p, Deleter()));
//   * FactoryProduct<C, D, N>::Creator::create() const (175 B, slot 0 of the one-slot Creator vtable).
// The DHTMLWindowService run 0041ba00..0041cf5f (sizeof 0x130) and the insert-verb run 0041e100..0041ed5f: Decal
// (0x16c), Texture (0x174), PartInstance (0x404; its constructor takes the virtual-base flag, push 1) and SpecialShape;
// the ContentProvider rows of that run are built in AppUnit418_2008Content.cpp. sizeof(C) comes from the native
// headers and is checked against the malloc size by the recorder.
// Name::doDeclare<sC>() / callDoDeclare<sC>() (inline in native util/Name.h, instantiated through Name::declare<sC>())
// for Decal 0041de20, Texture 0041de90 and Part 0041df00 / 0041e0d0.
// DHTMLWindowService2008.h includes MFC and must precede the headers that include windows.h (afxv_w32.h C1189).
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}

	template const Name& Name::declare<sDecal>();
	template const Name& Name::declare<sTexture>();
	template const Name& Name::declare<sPart>();
}

template boost::shared_ptr<DHTMLWindowService> RBX::Creatable<RBX::Instance>::create<DHTMLWindowService>();
template boost::shared_ptr<RBX::Decal> RBX::Creatable<RBX::Instance>::create<RBX::Decal>();
template boost::shared_ptr<RBX::Texture> RBX::Creatable<RBX::Instance>::create<RBX::Texture>();
template boost::shared_ptr<RBX::PartInstance> RBX::Creatable<RBX::Instance>::create<RBX::PartInstance>();
template boost::shared_ptr<RBX::SpecialShape> RBX::Creatable<RBX::Instance>::create<RBX::SpecialShape>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<DHTMLWindowService, RBX::Instance, sDHTMLWindowService>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Decal, RBX::FaceInstance, RBX::sDecal>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Texture, RBX::Decal, RBX::sTexture>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::PartInstance, RBX::PVInstance, RBX::sPart>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::SpecialShape, RBX::Instance, RBX::sSpecialShape>::Creator::create() const;

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<DHTMLWindowService>;
template class boost::shared_ptr<RBX::SpecialShape>;
template class boost::shared_ptr<RBX::Texture>;

// 2008-06 native rows of the Creatable / FactoryProduct template instances for the Feature.cpp classes (Hole,
// MotorFeature, VelocityMotor) that the StandardVerbs / command verbs translation unit (0057d250..005831ff) emits at
// the start of the application range 00580000..00584000, inactive. Verified by tests/record_native_app_unit580.py.
// Every header is a committed native header, read-only here.
//
// The rows (COMDAT run of the verbs unit, link order):
//   * FactoryProduct<MotorFeature, Feature, sMotorFeature>::Creator::create() const 00580040 (175 B; calls
//     Creatable<Instance>::create<MotorFeature> 0057ffc0);
//   * shared_ptr<Hole>(Hole*, Creatable<Instance>::Deleter) 00580180 (171 B; calls the shared_count instance 005800f0,
//     counted by creatable-shared-count), Creatable<Instance>::create<Hole>() 00580230 (120 B: new 0x150 =
//     sizeof(Hole), Hole() 0060c840) and FactoryProduct<Hole, Feature, sHole>::Creator::create() const 005802b0;
//   * shared_ptr<VelocityMotor>(VelocityMotor*, Deleter) 005803f0 (shared_count instance 00580360), create<VelocityMotor>
//     005804a0 (new 0x170 = sizeof(VelocityMotor), VelocityMotor() 0060bbb0) and the VelocityMotor Creator 00580520.
// v8datamodel/Feature.h declares the const char class-name arrays the RTTI names (3QBDB). The Creator::create
// definition is the one native-classes/AppUnit578_2008Creators.cpp uses for the declaration in util/Object.h.
#include "v8datamodel/Feature.h"


template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();
template boost::shared_ptr<RBX::VelocityMotor> RBX::Creatable<RBX::Instance>::create<RBX::VelocityMotor>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance, RBX::sVelocityMotor>::Creator::create() const;

// 2008-06 native DataModel::doHttpGet 00575060 and doHttpPost 00575120 (static workers behind httpGet/httpPost). Bodies from
// donor tools/rbxgs Client/App/v8datamodel/DataModel.cpp:115 / :123.
#include "v8datamodel/DataModel.h"
#include "util/Http.h"
#include <sstream>

namespace RBX
{
	// dup5: public: static class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> defined in native-classes/DataModelDoHttp.cpp (obj DataModelDoHttp.obj); definition dropped here

	// dup5: public: static class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> defined in native-classes/DataModelDoHttp.cpp (obj DataModelDoHttp.obj); definition dropped here
}
