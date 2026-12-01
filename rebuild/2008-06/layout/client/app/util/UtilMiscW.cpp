// 0040d290: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "boost/shared_ptr.hpp"
#include "util/Name.h"

namespace RBX {

template<> template<>
boost::shared_ptr<DHTMLWindowService> Creatable<Instance>::create<DHTMLWindowService>()
{
	return boost::shared_ptr<DHTMLWindowService>(new DHTMLWindowService(), Deleter());
}

}

// 0040d740 ?create@Creator@?$FactoryProduct@VFunctions@Metadata@Reflection@RBX@@VMembers@234@$1?sFunctions@234@3PADA@RBX@@UBE?AV?$s: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "reflection/Metadata.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (definition as in AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Reflection::Metadata::Functions, RBX::Reflection::Metadata::Members, RBX::Reflection::Metadata::sFunctions>::Creator::create() const;

#include <string.h>
#include <boost/shared_ptr.hpp>
#include "v8datamodel/DebugSettings.h"
#include "v8tree/Instance.h"
#include "util/StandardOut.h"

#include <fmod.h>
#include <fmod_errors.h>   // static FMOD_ErrorString: the original passes errcode in eax (file-local copy)

// INFERRED: this is the ERRCHECK(FMOD_RESULT) helper from the FMOD vendor code.
// INFERRED: the settings class is DebugSettings. Its flag byte at +0x133 is read by raw offset.
extern "C" void fn_005b87a0(FMOD_RESULT result)
{
    if (result != FMOD_OK)
    {
        char* settings = reinterpret_cast<char*>(&RBX::DebugSettings::singleton());
        if (settings[0x133])
        {
            char buf[512];
            strncpy(buf, FMOD_ErrorString(result), 512);
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "FMOD %d: %s", result, buf);
        }
    }
}
