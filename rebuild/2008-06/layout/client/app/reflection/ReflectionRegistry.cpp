// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: shape from asm: accessors have no call_once inside; the property call_once is done by the callers (dictionary ctor).
#include <vector>

namespace boost { void __cdecl call_once(void (__cdecl *func)(), long& flag); }

namespace RBX { namespace Reflection {
		class ClassDescriptor;
		class PropertyDescriptor;

		long propertyRegistryOnce;                       // 00971004
		static long classRegistryOnce;                   // 00974cb4

		static std::vector<ClassDescriptor*>& classStorage()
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
