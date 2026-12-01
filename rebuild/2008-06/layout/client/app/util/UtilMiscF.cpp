// INFERRED: sub_00580520 (placeholder name for 00580520 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/Feature.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00580520()
{
	return Creatable<Instance>::create<VelocityMotor>();
}

}

// INFERRED: sub_005c1f60 (placeholder name for 005c1f60 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c1f60()
{
	return Creatable<Instance>::create<Script>();
}

}

// INFERRED: sub_005c2440 (placeholder name for 005c2440 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c2440()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// INFERRED: sub_005c26b0 (placeholder name for 005c26b0 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_005c26b0()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// INFERRED: sub_0048ea80 (placeholder name for 0048ea80 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Hopper.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_0048ea80()
{
	return Creatable<Instance>::create<LegacyHopperService>();
}

}

// 005fadd0: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include <math.h>
#pragma float_control(precise, off)
#pragma intrinsic(sqrt)

struct Data {
    char reserved0[4];
    int count;
    char reserved1[0x20];
    int value;
};

struct S {
    char reserved[0x10];
    Data* data;
    int sub_005fadd0();
};

int S::sub_005fadd0()
{
    return (int)sqrt(sqrt((double)(data->count * 6 + data->value + 4))) + 1;
}

// 00657c60: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "boost/algorithm/string/detail/classification.hpp"

namespace boost {
namespace algorithm {
namespace detail {

template<typename ForwardIteratorT, typename PredicateT>
ForwardIteratorT trim_begin(ForwardIteratorT InBegin, ForwardIteratorT InEnd, PredicateT IsSpace)
{
	ForwardIteratorT It = InBegin;
	for (; It != InEnd; ++It)
	{
		if (!IsSpace(*It))
			return It;
	}
	return It;
}

template std::string::iterator trim_begin<std::string::iterator, is_classifiedF>(std::string::iterator, std::string::iterator, is_classifiedF);

}
}
}

// INFERRED: Ogre::RbxEntity::sub_007a9c40 (placeholder name for 007a9c40 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "OgreRbx/RbxEntity2008.h"

void Ogre::RbxEntity::sub_007a9c40(Ogre::AxisAlignedBox box)
{
	mBounds = box;
}
