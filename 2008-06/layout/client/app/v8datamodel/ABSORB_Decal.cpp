// 2008-06 native RBX::Decal / RBX::Texture unit (Decal.cpp) of the application range 00594000..005a0000 (inactive),
// against the committed native v8datamodel/Decal.h and FaceInstance.h (read-only). Original unit 00597350..0059898c,
// dynamic initializers 007f4190..007f42c7, atexit 007fdae0..007fdba9. Verified by
// tests/record_native_app_unit594_2008.py (receipt work/2008-06/shared-layouts/app-unit594-2008-working.json).
// Layout (constructors 00598400 / 00598870, destructor 00597d30): texture +0x144 (TextureId, 0x20), specular +0x164
// (0.0f), shiny +0x168 (20.0f 008222f0), Texture studsPerTile +0x16c/+0x170 (2.0f 0081c434).
// The Decal / Texture constructors are the bodies of native-classes/DecalLifetime.cpp (counted by
// decal-lifetime-trial.json); they are defined here only so this unit emits the Decal / Texture vtables, ??_G and the
// ??_E adjustor thunks.
#include "AppUnit594_2008/TextureIdType2008.h"   // Type::singleton<TextureId> = singleton<ContentId> (005978a0)
#include "v8datamodel/Decal.h"

namespace RBX
{
	char sDecal[] = "Decal";      // 00949c68 (pushed by classDescriptor 00598020)
	char sTexture[] = "Texture";  // 00949c70 (pushed by classDescriptor 00598090)

	// Template members the shared headers only declare (same definitions as SpecialShape.cpp / Team.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// Dynamic initializers 007f4190, 007f41d0, 007f4210, 007f4250, 007f4290 (this order; "Appearance" 008329ac,
	// Functionality 5 = STANDARD).
	const Reflection::PropDescriptor<Decal, TextureId> Decal::prop_Texture("Texture", "Appearance", &Decal::getTexture, &Decal::setTexture, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Decal, float> Decal::prop_Specular("Specular", "Appearance", &Decal::getSpecular, &Decal::setSpecular, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Decal, float> Decal::prop_Shiny("Shiny", "Appearance", &Decal::getShiny, &Decal::setShiny, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Texture, float> Texture::prop_StudsPerTileU("StudsPerTileU", "Appearance", &Texture::getStudsPerTileU, &Texture::setStudsPerTileU, Reflection::PropertyDescriptor::STANDARD);
	const Reflection::PropDescriptor<Texture, float> Texture::prop_StudsPerTileV("StudsPerTileV", "Appearance", &Texture::getStudsPerTileV, &Texture::setStudsPerTileV, Reflection::PropertyDescriptor::STANDARD);

	Decal::Decal() : specular(0.0f), shiny(20.0f) { setName("Decal"); }       // 00598400
	Texture::Texture() : studsPerTile(2.0f, 2.0f) { setName("Texture"); }   // 00598870

	void Decal::setTexture(TextureId value)   // 00598610 (ret 0x20: TextureId by value)
	{
		if (texture != value)
		{
			texture = value;
			raisePropertyChanged(prop_Texture);
		}
	}

	void Decal::setSpecular(float value)      // 00598690 (`specular != value` first: fld value; fcom [this+0x164]); 0 <= value
	{
		if (specular != value && value >= 0.0f)
		{
			specular = value;
			raisePropertyChanged(prop_Specular);
		}
	}

	void Decal::setShiny(float value)         // 005986d0: 0 < value (test ah, 5)
	{
		if (shiny != value && value > 0.0f)
		{
			shiny = value;
			raisePropertyChanged(prop_Shiny);
		}
	}

	void Texture::setStudsPerTileU(float value)   // 00598710
	{
		if (studsPerTile.x != value && value > 0.0f)
		{
			studsPerTile.x = value;
			raisePropertyChanged(prop_StudsPerTileU);
		}
	}

	void Texture::setStudsPerTileV(float value)   // 00598750
	{
		if (studsPerTile.y != value && value > 0.0f)
		{
			studsPerTile.y = value;
			raisePropertyChanged(prop_StudsPerTileV);
		}
	}
}

// boost::any instantiations for the TextureId property values (boost 1.34.1 any.hpp; the unit's Value helpers use them):
//   holder<TextureId> (vtable 0083236c .?AV?$holder@VTextureId@RBX@@@any@boost@@): constructor 005973b0, type 00597410
//   (typeid(TextureId) 00949c78), clone 00597420 (new 0x24), ??_G 0059eff0 (ICF-shared with holder<MeshId>);
//   any(const TextureId&) 00597620, any::operator=(const TextureId&) 00597700, any_cast<TextureId>(any*) 00597370,
//   any_cast<const TextureId&>(const any&) 00597a00 (throws bad_any_cast through 0040a3f0).
template class boost::any::holder<RBX::TextureId>;
template boost::any::any(const RBX::TextureId&);
template boost::any& boost::any::operator=(const RBX::TextureId&);
template RBX::TextureId* boost::any_cast<RBX::TextureId>(boost::any*);
template const RBX::TextureId& boost::any_cast<const RBX::TextureId&>(const boost::any&);

// 2008-06 native Lua::ThreadRef::syncSingleton: boost::shared_ptr<boost::mutex> at 00975c6c,
// initialized with new boost::mutex() by CRT initializer 007f4110 (orig 007f4127..007f4156).
#include "script/ThreadRef.h"
#include "script/ScriptContext.h"

namespace RBX
{
	namespace Lua
	{
		boost::shared_ptr<boost::mutex> ThreadRef::syncSingleton(new boost::mutex());
	}
}

namespace RBX {
Decal::Decal() : specular(0.0f), shiny(20.0f) { setName("Decal"); }
Texture::Texture() : studsPerTile(2.0f, 2.0f) { setName("Texture"); }
}

#include "util/Sound.h"
#include "util/Utilities.h"

namespace RBX {
template<> bool StringConverter<Soundscape::SoundId>::convertToValue(const std::string& text, Soundscape::SoundId& value) { value = Soundscape::SoundId(text); return true; }
}

#include "reflection/type.h"

namespace RBX { namespace Reflection {
template<> Soundscape::SoundId& Value::convert<Soundscape::SoundId>() {
 if (isType<std::string>()) { value = Soundscape::SoundId(boost::any_cast<std::string>(value)); _type = &Type::singleton<Soundscape::SoundId>(); }
 return genericConvert<Soundscape::SoundId>();
}
}}

#include <exception>
#include <string>

// INFERRED: opaque forward declarations; the function only forwards the two arguments.
namespace G3D { class TextureManager; }

extern "C" void* fn_006a0920(unsigned int size); // operator new
extern "C" void* __fastcall fn_007ae4b0(void* self, int unusedEdx, G3D::TextureManager& mgr, const std::string& name); // RenderNew::MegaTextureProxy::MegaTextureProxy
extern "C" void* __fastcall fn_007b8fb0(void* self, int unusedEdx, G3D::TextureManager& mgr, const std::string& name); // Render::MegaTextureProxy::MegaTextureProxy

// INFERRED: global render factory type selector at 0x942ec4 (0 = RenderNew, 1 = Render)
extern int g_renderFactoryType;

extern "C" void* fn_00551a30(G3D::TextureManager& mgr, const std::string& name)
{
    if (g_renderFactoryType == 0) {
        void* mem = fn_006a0920(0x64);
        return mem ? fn_007ae4b0(mem, 0, mgr, name) : 0;
    }
    if (g_renderFactoryType == 1) {
        void* mem = fn_006a0920(0x58);
        return mem ? fn_007b8fb0(mem, 0, mgr, name) : 0;
    }
    const char* msg = "Invalid factory type";
    throw std::exception(msg);
}

#include <typeinfo>

// INFERRED: boost::function-style functor manager for a small (8-byte)
// trivially copyable functor stored in the function buffer.
// INFERRED: type_info of the functor lives at 0x00941700.
extern "C" const std::type_info fn_data_00941700;

union FunctionBufferLike {
    struct { unsigned int a; unsigned int b; } words;
    const std::type_info* type;
    void* obj_ptr;
};

extern "C" void fn_004e7100(const FunctionBufferLike* in, FunctionBufferLike* out, int op)
{
    switch (op) {
    case 3: // get type
        out->type = &fn_data_00941700;
        return;
    case 0: // clone
        if (out) {
            out->words.a = in->words.a;
            out->words.b = in->words.b;
        }
        return;
    case 1: // destroy (trivial)
        return;
    default: // check type tag
        if (*out->type == fn_data_00941700)
            out->obj_ptr = (void*)in;
        else
            out->obj_ptr = 0;
        return;
    }
}

#include <new>

namespace G3D { class TextureManager; }

// INFERRED: global selecting the render factory (0 = RenderNew, 1 = Render); name guessed.
extern int g_renderFactoryType; // 0x00942ec4

// RBX::RenderNew::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551e30(void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);
// RBX::Render::TextureProxy::TextureProxy(TextureManager&, const std::string&, bool)
extern "C" void* __fastcall fn_00551b30(void* self, int unusedEdx, G3D::TextureManager& tm, const std::string& name, bool flag);

// INFERRED: target is an unnamed TextureProxy factory; returns the new proxy (base pointer).
extern "C" void* fn_00551920(G3D::TextureManager& tm, const std::string& name, bool flag)
{
    if (g_renderFactoryType == 0)
    {
        void* p = ::operator new(0x60);
        return p ? fn_00551e30(p, 0, tm, name, flag) : 0;
    }
    if (g_renderFactoryType == 1)
    {
        void* p = ::operator new(0x54);
        return p ? fn_00551b30(p, 0, tm, name, flag) : 0;
    }
    const char* msg = "Invalid factory type";
    throw std::exception(msg);
}

// INFERRED: boost::function-style functor manager for an 8-byte small functor.
// Op 0 = clone, 1 = no-op (trivial destroy), 3 = get type, other = check type.
// Original typeinfo lives at 0x941918; the real functor type is unknown.
struct Functor8 {
    void* a;
    void* b;
};

extern "C" void fn_004e7220(const Functor8* in, void* out, int op)
{
    switch (op) {
    case 3:
        *(const std::type_info**)out = &typeid(Functor8);
        return;
    case 0:
        if (out)
            *(Functor8*)out = *in;
        return;
    case 1:
        return;
    default: {
        const std::type_info*& req = *(const std::type_info**)out;
        req = (*req == typeid(Functor8)) ? (const std::type_info*)in : 0;
        return;
    }
    }
}

#include <stddef.h>

// INFERRED: String stands in for the 28-byte std::string; its destructor is the
// MSVCP90 import called through the pointer at 0x802468.
struct String;
typedef void (__thiscall *DestroyStringFunction)(String *);
extern DestroyStringFunction destroyString;

struct String
{
    char storage[28];
    ~String();
};

inline String::~String()
{
    destroyString(this);
}

namespace RBX {
namespace LDraw2Lua {
    // INFERRED: parameter is const char* (the callee is passed a string literal).
    String resolveMapPath(const char *);
}
}

// INFERRED: argument types chosen from the call sites (context, path string, flag).
extern "C" void *fn_00551920(void *a1, const String &a2, bool a3);
extern "C" void *fn_00551a30(void *a1, const String &a2);

struct Reference;

namespace G3D {
    class Texture;
    template <class T>
    class ReferenceCountedPointer
    {
    private:
        T *m_pointer;
        void setPointer(T *x);
        friend struct ::Reference;
    };
}

struct Reference
{
    G3D::ReferenceCountedPointer<G3D::Texture> ptr;
    Reference() { ptr.m_pointer = 0; }
    ~Reference();
    void operator=(void *p)
    {
        ptr.setPointer(static_cast<G3D::Texture *>(p));
    }
};

struct Material
{
    Reference strip;
    Reference surfaces;
    Reference john;
    Reference extra;

    __forceinline Material(void *context)
    {
        surfaces = fn_00551920(
            context, RBX::LDraw2Lua::resolveMapPath("textures\\surfaces.png"), true);
        john = fn_00551920(
            context, RBX::LDraw2Lua::resolveMapPath("textures\\JohnTex.png"), false);
        strip = fn_00551a30(
            context, RBX::LDraw2Lua::resolveMapPath("textures\\SurfacesStrip.png"));
    }
};

extern "C" Material * __fastcall fn_004f0920(Material *self, int unusedEdx, void *context)
{
    // INFERRED: explicit constructor call (MSVC extension) reproduces the in-place ctor body.
    self->Material::Material(context);
    return self;
}

#include "reflection/Metadata.h"

namespace RBX { namespace Reflection { namespace Metadata {


Members::Members() {}
bool Members::askAddChild(const Instance* child) const
{
    return dynamic_cast<const Member*>(child) != NULL;
}
Member::Member() {}
Member::~Member() {}
Properties::Properties() {}
Properties::~Properties() {}
Functions::Functions() {}
Functions::~Functions() {}
Events::Events() {}
Events::~Events() {}
typedef char ItemSize[sizeof(Item) == 0x150 ? 1 : -1];
typedef char MemberSize[sizeof(Member) == 0x150 ? 1 : -1];
typedef char PropertiesSize[sizeof(Properties) == 0x130 ? 1 : -1];
typedef char FunctionsSize[sizeof(Functions) == 0x130 ? 1 : -1];
typedef char EventsSize[sizeof(Events) == 0x130 ? 1 : -1];
}}}
