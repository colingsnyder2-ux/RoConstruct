// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native RBX::Reflection descriptor registries. Function-static std::vector with atexit dtor:
//   0056fef0 class registry accessor (56ff50 = jmp thunk, once-init), 0056ff60 allClassDescriptors = call_once(init, 974cb4) + accessor
//   004a7ca0 allPropertyDescriptors (static vector at 970fe8, guard 971000), 004a7d00 initPropertyRegistry = jmp 004a7ca0
// INFERRED: shape from asm: accessors have no call_once inside; the property call_once is done by the callers (dictionary ctor).
#include <vector>

namespace boost { void __cdecl call_once(void (__cdecl *func)(), long& flag); }

namespace RBX { namespace Reflection {
	class ClassDescriptor;
	class PropertyDescriptor;

	long propertyRegistryOnce;                       // 00971004
	static long classRegistryOnce;                   // 00974cb4

	__declspec(noinline) static std::vector<ClassDescriptor*>& classStorage()
	{
		static std::vector<ClassDescriptor*> all;
		return all;
	}
	static void __cdecl initClassRegistry() { classStorage(); }

	std::vector<ClassDescriptor*>& allClassDescriptors()
	{
		boost::call_once(&initClassRegistry, classRegistryOnce);
		return classStorage();
	}

	std::vector<PropertyDescriptor*>& allPropertyDescriptors()
	{
		static std::vector<PropertyDescriptor*> all;
		return all;
	}
	void initPropertyRegistry() { allPropertyDescriptors(); }
}}
