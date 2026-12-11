// INFERRED: no class header available; callees declared by address. Target is a
// __thiscall member with one stack arg, written as __fastcall(self, edx, arg) -> ret 4.

struct ArrayAndFlags {
    unsigned char array[0xc];   // G3D::Array<Vector4>
    unsigned char flagA;        // +0xc
    unsigned char flagB;        // +0xd
};

extern "C" int   fn_00574fe0(void* self);                                           // cdecl, returns mode 0..4
extern "C" ArrayAndFlags* fn_00577690();                                            // cdecl, no args
extern "C" void  __fastcall fn_00576f90(void* dst, int unusedEdx, const void* src); // G3D::Array<Vector4>::operator=
extern "C" void* __fastcall fn_004125d0(void* self, int unusedEdx);                 // ServiceProvider::find<Players>
extern "C" void  __fastcall fn_004995d0(void* players, int unusedEdx, ArrayAndFlags* arg);
extern "C" void* fn_0049ac80(void* instance);                                       // Players::findLocalPlayer (static, cdecl)
extern "C" void  __fastcall fn_004930d0(void* player, int unusedEdx, ArrayAndFlags* arg);

extern "C" void __fastcall fn_00578c20(void* self, int unusedEdx, ArrayAndFlags* arg)
{
    switch (fn_00574fe0(self)) {
    case 0:
        if (self) {
            void* players = fn_004125d0(self, 0);
            if (players)
                fn_004995d0(players, 0, arg);
        }
        break;
    case 1:
    case 2: {
        void* player = fn_0049ac80(self);
        if (player)
            fn_004930d0(player, 0, arg);
        break;
    }
    case 3:
    case 4: {
        ArrayAndFlags* src = fn_00577690();
        fn_00576f90(arg, 0, src);
        arg->flagA = src->flagA;
        arg->flagB = src->flagB;
        break;
    }
    }
}

// 0057f310: explicit instantiation of the class the body at 0057f310 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "v8datamodel/Selection.h"
#include "v8datamodel/ModelInstance.h"

template class RBX::FilteredSelection<class RBX::ModelInstance>;

#include "v8datamodel/Sky.h"

// INFERRED: Static initialization generates the target atexit destructor.
RBX::Reflection::BoundProp<RBX::TextureId, 1> RBX::Sky::prop_SkyRt(
    "SkyboxRt",
    "Appearance",
    &RBX::Sky::skyRt,
    RBX::Reflection::PropertyDescriptor::STANDARD
);

// 0057b040: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "v8datamodel/DataModel.h"
#include "util/Name.h"

namespace RBX {

void __thiscall DataModel::onDescendentAdded(Instance* instance)
{
	ServiceProvider::onDescendentAdded(instance);
	setDirty(true);
}

}

// INFERRED: RBX::Workspace::sub_005a0e30 (placeholder name for 005a0e30 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Workspace.h"
#include "v8world/World.h"

void RBX::Workspace::sub_005a0e30()
{
    world->update();
}

// 00579920: explicit instantiation of the class the body at 00579920 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::DataModel,void __cdecl(void),0>;

// 2008-06 DataModel "HttpGet" function descriptor of the v8datamodel/DataModel.cpp object (inactive).
//
// 007f3530 ??__EhttpGetFunction@RBX@@YAXXZ (49 B): dynamic initializer of the static descriptor object 00974e68.
//   push 4 (security) / push 0 (default2 = false) / push "synchronous" 00830470 / push "url" 0080f08c /
//   push "HttpGet" 00830468 / push 0, push 0057bc00 (8-byte member pointer: DataModel has multiple bases) /
//   mov ecx, 00974e68 / call 00579360 (BoundFuncDesc<DataModel, std::string(std::string, bool), 2> ctor with
//   default2, 177 B, ret 0x1c) / atexit(007fd4e0 ??__FhttpGetFunction@RBX@@YAXXZ).
// Donor tools/rbxgs/Client/App/v8datamodel/DataModel.cpp line 23 declares the same static (httpGetFunction,
// &DataModel::httpGet, "HttpGet", "url", "synchronous"); the 2008-06 binary also passes default2 = false and
// security 4 (the Visit/Players units cast the same value), so it uses the default2 constructor.
// 0057bc00 is DataModel::httpGet(std::string url, bool synchronous) (donor DataModel.cpp line 137: it tests
// synchronous first, then copies url for doHttpGet 00575060).
//
// BLOCKED: the core native v8datamodel/DataModel.h does not declare DataModel::httpGet (proposal:
//   std::string httpGet(std::string url, bool synchronous);   // 0057bc00
// ). Measured against a scratch DataModel.h with only that line added: 007f3530 and 007fd4e0 are exact, and the
// reference 007f3530 -> 00579360 establishes the DataModel identity of the 00579360 BoundFuncDesc constructor.
// Define RBX_NATIVE_DATAMODEL_HTTPGET (or drop the guard) once the core header declares it.
#ifdef RBX_NATIVE_DATAMODEL_HTTPGET
#include <string>

namespace RBX
{
	// 007f3530 (initializer) / 007fd4e0 (atexit destructor): object 00974e68
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> httpGetFunction(&DataModel::httpGet, "HttpGet", "url", "synchronous", false, static_cast<Reflection::FunctionDescriptor::Security>(4));
}
#endif

// 00575060 ?doHttpGet@DataModel@RBX@@CA?AV?$basic_string@...@std@@V34@@Z and 00575120 ?doHttpPost@DataModel@RBX@@CA...V34@0@Z
// (registry; private statics, the httpGet / httpPost workers of the same DataModel.cpp object). Donor
// tools/rbxgs/Client/App/v8datamodel/DataModel.cpp doHttpGet / doHttpPost. 2008 shape: the result string, a
// temporary Http(url.c_str()) (url +0, additionalHeaders +0x1c, both destroyed inline: /I{headers}/http-native has
// the implicit inline ctor/dtor) and Http::get 00569ae0; doHttpPost builds Http(url), an istringstream of data and
// Http::post(istream&, true, result).
// BLOCKED: the core v8datamodel/DataModel.h does not declare them. Proposal, in its private section:
//     static std::string doHttpGet(std::string url);                     // 00575060
//     static std::string doHttpPost(std::string url, std::string data);  // 00575120
// Measured batch 32 against a scratch DataModel.h with those two lines: 00575060 (180 B) and 00575120 (281 B)
// IDENTICAL (relocs masked). Define RBX_NATIVE_DATAMODEL_DOHTTP once the header declares them.
#ifdef RBX_NATIVE_DATAMODEL_DOHTTP
#include "util/Http.h"
#include <sstream>

namespace RBX
{
	// 00575060
	std::string DataModel::doHttpGet(std::string url)
	{
		std::string result;
		Http(url.c_str()).get(result);
		return result;
	}

	// 00575120
	std::string DataModel::doHttpPost(std::string url, std::string data)
	{
		std::string result;
		Http(url).post(std::istringstream(data), true, result);
		return result;
	}
}
#endif
