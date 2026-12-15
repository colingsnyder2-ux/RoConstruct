// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include

// INFERRED: this is std::set<int>::_Tidy() (erase(begin(), end()), destroy the
// head node's pointer fields, deallocate the head, zero the head and size).

struct Iter8 { int a; int b; };

#include <OgreQuaternion.h>
// 005409b0: Quaternion construction from AxisAngleHolder {Vector3 axis(+0), Radian* angle(+0x18)}
// (body AutoRecover_005409b0.cpp).
extern "C" Iter8* __fastcall fn_005409b0(void* self, int unusedEdx, Iter8* out)
{
    new (out) Ogre::Quaternion(*reinterpret_cast<Ogre::Radian*>(*(void**)((char*)self + 0x18)), *reinterpret_cast<Ogre::Vector3*>(self));
    return out;
}
// 0054f140: std::_Tree<_Tset_traits<int,...>>::begin() (registry ?begin@?$_Tree@V?$_Tset_traits@HU?$less@H@std@@V?$allocator@H@2@$0A@@std@@@std@@QAE?AViterator@12@XZ).
extern "C" int __fastcall fn_00542fe0(void* self, int unusedEdx, Iter8* ret, int a2, int a3, int a4, int a5);
// INFERRED: the disassembly shows "add esp,4" after these two, so they are cdecl.
// _Tree node accessors: _Left field address (+0, body AutoRecover_0054c630.cpp),
// _Parent (+4, Coll3_0054c640.cpp), _Right (+8, AutoRecover_00541da0.cpp).
extern "C" inline int fn_0054c630(int node) { return node; }
extern "C" inline int fn_0054c640(int node) { return node + 4; }
extern "C" inline int fn_00541da0(int node) { return node + 8; }
// 0054f900: std::allocator<_Node*>::destroy in _Tidy (xtree: _Alptr.destroy(&_Left/_Parent/_Right(_Myhead))).
// 00543610: std::allocator<_Node*>::deallocate for std::set<int> nodes (R2_BucketAlloc_00543610.cpp pattern).
#include <set>
typedef std::_Tree_nod<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> > SetIntNode;

extern "C" void __fastcall fn_00541ca0(void* self, int unusedEdx)
{
    char* p = (char*)self;
    Iter8 tmpEnd;
    Iter8 tmpBegin;
    Iter8 tmpRet;

    Iter8 endIt = *fn_005409b0(self, 0, &tmpEnd);
    reinterpret_cast<Iter8&>(tmpBegin) = reinterpret_cast<Iter8&>(reinterpret_cast<std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >*>(self)->begin());
    Iter8 beginIt = tmpBegin; // 0054f140

    fn_00542fe0(self, 0, &tmpRet, beginIt.a, beginIt.b, endIt.a, endIt.b);

    reinterpret_cast<std::allocator<SetIntNode*>*>(p + 0x10)->destroy(reinterpret_cast<SetIntNode**>(fn_0054c630(*(int*)(p + 0x18)))); // 0054f900
    reinterpret_cast<std::allocator<SetIntNode*>*>(p + 0x10)->destroy(reinterpret_cast<SetIntNode**>(fn_0054c640(*(int*)(p + 0x18)))); // 0054f900
    reinterpret_cast<std::allocator<SetIntNode*>*>(p + 0x10)->destroy(reinterpret_cast<SetIntNode**>(fn_00541da0(*(int*)(p + 0x18)))); // 0054f900
    reinterpret_cast<std::allocator<SetIntNode>*>(p + 0xc)->deallocate(reinterpret_cast<SetIntNode*>(*(int*)(p + 0x18)), 1); // 00543610

    *(int*)(p + 0x18) = 0;
    *(int*)(p + 0x1c) = 0;
}
