// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// FactoryProduct<C, D, N>::creator statics (and their initializers that register the creator in getCreators()) for Decal, Texture and Message:
// the layout objects only emit them for Hint/Snap/Weld/... (FactoryProductCreatorsNames.cpp), so these three classes are missing from the
// Insert dialog's class list (original lists Decal, Message, Texture). Same body as that file.
#include "v8datamodel/Decal.h"
#include "v8datamodel/Message.h"
namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	const Name& FactoryProduct<Class, DerivedClass, ClassName>::className() { return Name::declare<ClassName>(); }

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::Creator()
	{
		getCreators()[&className()] = this;
		isConstructed = 666;
	}

	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::Creator::~Creator() { getCreators().erase(&className()); }

	template<typename Class, typename DerivedClass, const char* ClassName>
	const typename FactoryProduct<Class, DerivedClass, ClassName>::Creator FactoryProduct<Class, DerivedClass, ClassName>::creator;
}
#define CREATOR(C, D, N) template const RBX::ICreator& RBX::FactoryProduct<C, D, N>::getCreator();
CREATOR(RBX::Decal, RBX::FaceInstance, RBX::sDecal)
CREATOR(RBX::Texture, RBX::Decal, RBX::sTexture)
CREATOR(RBX::Message, RBX::Instance, RBX::sMessage)
