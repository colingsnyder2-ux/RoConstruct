// 005e1780: explicit instantiation of the class the body at 005e1780 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Lighting2008.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Lighting,double __cdecl(void),0>;

#include <string>
#include <sstream>
#include <boost/lexical_cast.hpp>

// INFERRED: this is boost::lexical_cast<unsigned short>(const std::string&) instantiated out of line.
// The disassembly shows the usual steps: stringstream, unsetf(skipws), precision(5),
// operator<<(string), operator>>(unsigned short), get()==EOF check, and a bad_lexical_cast throw otherwise.
extern "C" unsigned short fn_005e01b0(const std::string& s)
{
    return boost::lexical_cast<unsigned short>(s);
}

extern "C" char g_0097a900[];   // PropertyDescriptor for ColorShift_Top
// boost::signal1<void,bool,...>::operator() (0x005e1f00); first stack arg is the hidden return buffer.
extern "C" void __fastcall fn_005e1f00(void* signal, int unusedEdx, void* retBuf, bool arg);
extern "C" int fn_004651c0(int a1);

namespace RBX {

// INFERRED: minimal declaration of RunService (header not available).
class RunService
{
public:
    void invalidateRunViews();
};

namespace {
// INFERRED: access helper to reach the protected SignalDescriptor::findSignalInstance.
struct SignalDescAccess : public Reflection::SignalDescriptor
{
    typedef Reflection::SignalInstance* (Reflection::SignalDescriptor::*FindFn)(const Reflection::SignalSource*) const;
    static FindFn find() { return &SignalDescAccess::findSignalInstance; }
};
}

// INFERRED: the binary writes the ColorShift_Top group (+0x270), not ambientTop (+0x228).
void Lighting::setAmbientTop(G3D::Color3 value)
{
    if (colorShiftTop != value)
    {
        colorShiftTop = value;

        raisePropertyChanged(
            *reinterpret_cast<const Reflection::PropertyDescriptor*>(g_0097a900));

        // INFERRED: inlined fireLightingChanged(false)
        const Reflection::SignalSource* source = this;
        const Reflection::SignalDescriptor& desc = event_LightingChanged;
        Reflection::SignalInstance* inst = (desc.*SignalDescAccess::find())(source);
        if (inst)
        {
            char retBuf;
            fn_005e1f00((char*)inst + 0x10, 0, &retBuf, false);
        }

        RunService* runService = (RunService*)fn_004651c0((int)this);
        if (runService)
            runService->invalidateRunViews();
    }
}

}

#include "v8datamodel/Sky.h"

// INFERRED: Instructions match with relocations masked; relocation targets remain unverified.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt", "Appearance", &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD);

// 005e0150: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Value.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sFloatValue>();

// 004b21c0 ?create@Creator@?$FactoryProduct@VLighting@RBX@@VInstance@2@$1?sLighting@2@3PADA@RBX@@UBE?AV?$shared_ptr@VObject@RBX@@@b: explicit template instantiation (template_instances.py, byte-proved standalone)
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
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Lighting, RBX::Instance, RBX::sLighting>::Creator::create() const;

// 00432520 ??$create@VAccoutrement@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VAccoutrement@RBX@@@boost@@XZ: explicit template instantiation (template_instances.py, byte-proved standalone)
#include "v8datamodel/Accoutrement.h"

template boost::shared_ptr<RBX::Accoutrement> RBX::Creatable<RBX::Instance>::create<RBX::Accoutrement>();
