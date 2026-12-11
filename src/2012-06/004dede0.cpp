// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
#include <vector>
namespace Ogre {
	class Texture;
	__declspec(dllimport) void deallocateBytes(void*);
	enum SharedPtrFreeMethod
	{
		SPFM_DELETE,
		SPFM_DELETE_T,
		SPFM_FREE
	};
	template<class T> class SharedPtr
	{
	protected:
		T* pRep;
		unsigned int* pUseCount;
		SharedPtrFreeMethod useFreeMethod; 
	public:
		SharedPtr() : pRep(0), pUseCount(0), useFreeMethod(SPFM_DELETE)
        {
        }
		SharedPtr(const SharedPtr& r)
            : pRep(0), pUseCount(0), useFreeMethod(SPFM_DELETE)
		{
            if(true)
            {
			    pRep = r.pRep;
			    pUseCount = r.pUseCount; 
				useFreeMethod = r.useFreeMethod;
			    if(pUseCount)
			    {
				    ++(*pUseCount); 
			    }
            }
		}
		SharedPtr& operator=(const SharedPtr& r) {
			if (pRep == r.pRep)
				return *this;
			SharedPtr<T> tmp(r);
			swap(tmp);
			return *this;
		}
		virtual ~SharedPtr() {
            release();
		}
    protected:
        inline void release(void)
        {
			bool destroyThis = false;
            if(true)
			{
				if (pUseCount)
				{
					if (--(*pUseCount) == 0) 
					{
						destroyThis = true;
	                }
				}
            }
			if (destroyThis)
				destroy();
        }
        virtual void destroy(void)
        {
            deallocateBytes((void*)pUseCount);
        }
		virtual void swap(SharedPtr<T> &other) 
		{
			std::swap(pRep, other.pRep);
			std::swap(pUseCount, other.pUseCount);
			std::swap(useFreeMethod, other.useFreeMethod);
		}
	};
    class __declspec( dllimport ) TexturePtr : public SharedPtr<Texture> 
    {
    public:
        TexturePtr() : SharedPtr<Texture>() {}
        TexturePtr(const TexturePtr& r) : SharedPtr<Texture>(r) {} 
    };
}
struct E {
    float a;
    float b;
    Ogre::TexturePtr tex;
};
template void std::_Uninit_fill_n<E*, unsigned int, E, std::allocator<E> >(E*, unsigned int, const E&, std::allocator<E>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
