// 2008-06 native Reflection::Value / SignatureDescriptor default constructors (inactive). reflection/type.h declares
// both without a body. They belong to the reflection type.cpp object 00594a50..00594c05 (Type::singleton<void>
// 00594a50, Value() 00594ac0, list<Item> ctor 00594ae0, SignatureDescriptor::addArgument 00594b40, which is in
// ReflectionDescriptors.cpp: flags line copied from there).
#include "reflection/type.h"

namespace RBX
{
	namespace Reflection
	{
		// 00594ac0 ??0Value@Reflection@RBX@@QAE@XZ (registry identity-closure; called by every BoundFuncDesc ctor
		// for its default values, e.g. 00559d03, 005c50a3). _type = &Type::singleton<void>() 00594a50, empty any.
		Value::Value()
			: _type(&Type::singleton<void>())
		{
		}

		// 00594bf0 ??0SignatureDescriptor@Reflection@RBX@@QAE@XZ (registry; callers SignalDescriptor 0056baee and
		// FunctionDescriptor 005957d4): resultType = &Type::singleton<void>(), then the arguments list ctor 00594ae0.
		SignatureDescriptor::SignatureDescriptor()
			: resultType(&Type::singleton<void>())
		{
		}
	}
}

// INFERRED: operator-new-like allocator, called with one dword (size 4).
extern "C" void* fn_006a0920(int size);
// INFERRED: std::list<boost::signals::connection>::_Buynode, thiscall on the object.
extern "C" void* __fastcall fn_0041a800(void* self, int unusedEdx);

struct Node4 {
    void* owner;
};

struct Fn594ae0Obj {
    Node4* node;     // +0x00
    int pad[4];      // INFERRED: untouched by this ctor
    void* listNode;  // +0x14
    int field18;     // +0x18
};

struct Fn594ae0Holder {
    Fn594ae0Obj* ctor();
};

extern "C" Fn594ae0Obj* __fastcall fn_00594ae0(Fn594ae0Obj* self, int unusedEdx)
{
    Node4* n = (Node4*)fn_006a0920(4);
    if (n)
        n->owner = self;
    self->node = n;
    self->listNode = fn_0041a800(self, 0);
    self->field18 = 0;
    return self;
}

#include "CPropGrid.h"
#include "reflection/object.h"
#include <algorithm>
#include <boost/bind.hpp>

CPropGrid::Item::Item(const RBX::Reflection::PropertyDescriptor* descriptor, CPropGrid* owner)
    : grid(owner)
{
    addClass(&descriptor->owner);
}

void CPropGrid::Item::addClass(const RBX::Reflection::ClassDescriptor* descriptor)
{
    classes.push_back(descriptor);
    std::for_each(descriptor->derivedClasses_begin(), descriptor->derivedClasses_end(),
                  boost::bind(&Item::addClass, this, _1));
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::_bi::value<CPropGrid::Item *>;
template class boost::_mfi::mf1<void,CPropGrid::Item,RBX::Reflection::ClassDescriptor const *>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Reflection::ClassDescriptor const *> >;
template class std::_Vector_const_iterator<RBX::Reflection::ClassDescriptor const *,std::allocator<RBX::Reflection::ClassDescriptor const *> >;
template class std::_Vector_iterator<RBX::Reflection::ClassDescriptor const *,std::allocator<RBX::Reflection::ClassDescriptor const *> >;
template class std::vector<RBX::Reflection::ClassDescriptor const *,std::allocator<RBX::Reflection::ClassDescriptor const *> >;
