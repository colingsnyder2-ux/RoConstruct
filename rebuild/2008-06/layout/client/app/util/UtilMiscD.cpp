// INFERRED: sub_00440c70 (placeholder name for 00440c70 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "v8datamodel/BodyMovers.h"
#include "v8tree/Instance.h"
#include "util/Object.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00440c70()
{
	return Creatable<Instance>::create<BodyPosition>();
}

}

// INFERRED: sub_004904d0 (placeholder name for 004904d0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004904d0()
{
	return Creatable<Instance>::create<Teams>();
}

}

// INFERRED: sub_004b21c0 (placeholder name for 004b21c0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "script/Script.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004b21c0()
{
	return Creatable<Instance>::create<Script>();
}

}

// INFERRED: sub_004d8d10 (placeholder name for 004d8d10 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Sky.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_004d8d10()
{
	return Creatable<Instance>::create<Sky>();
}

}

// INFERRED: sub_00578160 (placeholder name for 00578160 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00578160()
{
    return Creatable<Instance>::create<BodyGyro>();
}

}

// INFERRED: sub_00578210 (placeholder name for 00578210 from the identity tier; body byte-proved against the native headers by the placeholder lane)

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00578210()
{
	return Creatable<Instance>::create<Script>();
}

}

// 00440a00 ?create@Creator@?$FactoryProduct@VSoundService@Soundscape@RBX@@VInstance@3@$1?sSoundService@23@3PADA@RBX@@UBE?AV?$shared: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "SoundChannel/SoundChannel.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Soundscape::SoundService, RBX::Instance, RBX::Soundscape::sSoundService>::Creator::create() const;

// 0041cda0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Metadata.h"

namespace RBX {

template boost::shared_ptr<Reflection::Metadata::Functions> Creatable<Instance>::create<Reflection::Metadata::Functions>();

}

// INFERRED: sub_0042adb0 (placeholder name for 0042adb0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <windows.h>
#include <oaidl.h>

HRESULT __stdcall sub_0042adb0(IUnknown* self, REFIID riid, void** ppv)
{
	HRESULT hr = 0;
	*ppv = 0;
	if (IsEqualGUID(riid, IID_IUnknown))
		*ppv = self;
	else if (IsEqualGUID(riid, IID_IDispatch))
		*ppv = self;
	else
		hr = (HRESULT)0x80004002L;
	if (hr >= 0)
		self->AddRef();
	return hr;
}
