#include <string>
#include <stdexcept>
#include <algorithm>

// INFERRED: this is std::_Tree<set<int>>::erase(const_iterator) from MSVC 9 (set<int>).
// INFERRED: the original was built without optimisation (frame pointer, every helper
// called out of line), so optimisation is switched off for this function.
// INFERRED: node accessors are cdecl (push arg / add esp,4 in the disassembly).

typedef void* NodePtr;

struct TreeIter {
    int   cont;   // INFERRED: checked-iterator container proxy
    void* ptr;    // INFERRED: node pointer
};

struct Local_00544780 {
    TreeIter* erase(TreeIter* ret, int whereCont, void* wherePtr);
};
struct TreeObj;

extern "C" {
    char*     fn_00542e00(NodePtr n);   // _Isnil
    NodePtr*  fn_0054c630(NodePtr n);   // _Left
    NodePtr*  fn_00541da0(NodePtr n);   // _Right
    NodePtr*  fn_0054c640(NodePtr n);   // _Parent
    char*     fn_00544720(NodePtr n);   // _Color
    NodePtr   fn_005450f0(NodePtr n);   // _Min
    NodePtr   fn_00545ae0(NodePtr n);   // _Max

    NodePtr*  __fastcall fn_005423f0(void* self, int unusedEdx);            // _Root
    NodePtr*  __fastcall fn_005508e0(void* self, int unusedEdx);            // _Lmost
    NodePtr*  __fastcall fn_0054cec0(void* self, int unusedEdx);            // _Rmost
    int       __fastcall fn_00544fc0(void* self, int unusedEdx, NodePtr n); // _Lrotate
    int       __fastcall fn_00545130(void* self, int unusedEdx, NodePtr n); // _Rrotate
    int       __fastcall fn_00545b70(void* self, int unusedEdx, NodePtr n); // destroy
    int       __fastcall fn_00543610(void* self, int unusedEdx, NodePtr n, int count); // deallocate
    TreeIter* __fastcall fn_00544730(void* self, int unusedEdx, TreeIter* ret, int cont, void* ptr); // _Make_iter

    NodePtr   __fastcall fn_0054bf70(TreeIter* self, int unusedEdx);  // _Mynode
    int       __fastcall fn_00542660(TreeIter* self, int unusedEdx);  // operator++
}

#pragma optimize("", off)

// INFERRED: 'where' iterator passed by value occupies [ebp+0xc]/[ebp+0x10]
#define WHERE ((TreeIter*)&whereCont)

TreeIter* Local_00544780::erase(TreeIter* ret, int whereCont, void* wherePtr)
{
    TreeObj* self = (TreeObj*)this;
    if (*fn_00542e00(fn_0054bf70(WHERE, 0)) != 0)
        throw std::out_of_range("invalid map/set<T> iterator");

    NodePtr _Erasednode = fn_0054bf70(WHERE, 0);
    fn_00542660(WHERE, 0);

    NodePtr _Fixnode;
    NodePtr _Pnode = _Erasednode;
    NodePtr _Fixnodeparent;

    if (*fn_00542e00(*fn_0054c630(_Pnode)) != 0)
        _Fixnode = *fn_00541da0(_Pnode);
    else if (*fn_00542e00(*fn_00541da0(_Pnode)) != 0)
        _Fixnode = *fn_0054c630(_Pnode);
    else {
        _Pnode = fn_0054bf70(WHERE, 0);
        _Fixnode = *fn_00541da0(_Pnode);
    }

    if (_Pnode == _Erasednode) {
        _Fixnodeparent = *fn_0054c640(_Erasednode);
        if (*fn_00542e00(_Fixnode) == 0)
            *fn_0054c640(_Fixnode) = _Fixnodeparent;

        if (*((NodePtr*(__thiscall*)(void*))fn_005423f0)(self) == _Erasednode)
            *((NodePtr*(__thiscall*)(void*))fn_005423f0)(self) = _Fixnode;
        else if (*fn_0054c630(_Fixnodeparent) == _Erasednode)
            *fn_0054c630(_Fixnodeparent) = _Fixnode;
        else
            *fn_00541da0(_Fixnodeparent) = _Fixnode;

        if (*((NodePtr*(__thiscall*)(void*))fn_005508e0)(self) == _Erasednode)
            *((NodePtr*(__thiscall*)(void*))fn_005508e0)(self) = (*fn_00542e00(_Fixnode) != 0) ? _Fixnodeparent : fn_005450f0(_Fixnode);

        if (*((NodePtr*(__thiscall*)(void*))fn_0054cec0)(self) == _Erasednode)
            *((NodePtr*(__thiscall*)(void*))fn_0054cec0)(self) = (*fn_00542e00(_Fixnode) != 0) ? _Fixnodeparent : fn_00545ae0(_Fixnode);
    } else {
        *fn_0054c640(*fn_0054c630(_Erasednode)) = _Pnode;
        *fn_0054c630(_Pnode) = *fn_0054c630(_Erasednode);

        if (_Pnode == *fn_00541da0(_Erasednode))
            _Fixnodeparent = _Pnode;
        else {
            _Fixnodeparent = *fn_0054c640(_Pnode);
            if (*fn_00542e00(_Fixnode) == 0)
                *fn_0054c640(_Fixnode) = _Fixnodeparent;
            *fn_0054c630(_Fixnodeparent) = _Fixnode;
            *fn_00541da0(_Pnode) = *fn_00541da0(_Erasednode);
            *fn_0054c640(*fn_00541da0(_Erasednode)) = _Pnode;
        }

        if (*((NodePtr*(__thiscall*)(void*))fn_005423f0)(self) == _Erasednode)
            *((NodePtr*(__thiscall*)(void*))fn_005423f0)(self) = _Pnode;
        else if (*fn_0054c630(*fn_0054c640(_Erasednode)) == _Erasednode)
            *fn_0054c630(*fn_0054c640(_Erasednode)) = _Pnode;
        else
            *fn_00541da0(*fn_0054c640(_Erasednode)) = _Pnode;

        *fn_0054c640(_Pnode) = *fn_0054c640(_Erasednode);
        std::swap(*fn_00544720(_Pnode), *fn_00544720(_Erasednode));
    }

    if (*fn_00544720(_Erasednode) == 1) {
        for (; _Fixnode != *((NodePtr*(__thiscall*)(void*))fn_005423f0)(self) && *fn_00544720(_Fixnode) == 1;
             _Fixnodeparent = *fn_0054c640(_Fixnode))
        {
            if (_Fixnode == *fn_0054c630(_Fixnodeparent)) {
                _Pnode = *fn_00541da0(_Fixnodeparent);
                if (*fn_00544720(_Pnode) == 0) {
                    *fn_00544720(_Pnode) = 1;
                    *fn_00544720(_Fixnodeparent) = 0;
                    ((int(__thiscall*)(void*, NodePtr))fn_00544fc0)(self, _Fixnodeparent);
                    _Pnode = *fn_00541da0(_Fixnodeparent);
                }
                if (*fn_00542e00(_Pnode) != 0)
                    _Fixnode = _Fixnodeparent;
                else if (*fn_00544720(*fn_0054c630(_Pnode)) == 1
                      && *fn_00544720(*fn_00541da0(_Pnode)) == 1) {
                    *fn_00544720(_Pnode) = 0;
                    _Fixnode = _Fixnodeparent;
                } else {
                    if (*fn_00544720(*fn_00541da0(_Pnode)) == 1) {
                        *fn_00544720(*fn_0054c630(_Pnode)) = 1;
                        *fn_00544720(_Pnode) = 0;
                        ((int(__thiscall*)(void*, NodePtr))fn_00545130)(self, _Pnode);
                        _Pnode = *fn_00541da0(_Fixnodeparent);
                    }
                    *fn_00544720(_Pnode) = *fn_00544720(_Fixnodeparent);
                    *fn_00544720(_Fixnodeparent) = 1;
                    *fn_00544720(*fn_00541da0(_Pnode)) = 1;
                    ((int(__thiscall*)(void*, NodePtr))fn_00544fc0)(self, _Fixnodeparent);
                    break;
                }
            } else {
                _Pnode = *fn_0054c630(_Fixnodeparent);
                if (*fn_00544720(_Pnode) == 0) {
                    *fn_00544720(_Pnode) = 1;
                    *fn_00544720(_Fixnodeparent) = 0;
                    ((int(__thiscall*)(void*, NodePtr))fn_00545130)(self, _Fixnodeparent);
                    _Pnode = *fn_0054c630(_Fixnodeparent);
                }
                if (*fn_00542e00(_Pnode) != 0)
                    _Fixnode = _Fixnodeparent;
                else if (*fn_00544720(*fn_00541da0(_Pnode)) == 1
                      && *fn_00544720(*fn_0054c630(_Pnode)) == 1) {
                    *fn_00544720(_Pnode) = 0;
                    _Fixnode = _Fixnodeparent;
                } else {
                    if (*fn_00544720(*fn_0054c630(_Pnode)) == 1) {
                        *fn_00544720(*fn_00541da0(_Pnode)) = 1;
                        *fn_00544720(_Pnode) = 0;
                        ((int(__thiscall*)(void*, NodePtr))fn_00544fc0)(self, _Pnode);
                        _Pnode = *fn_0054c630(_Fixnodeparent);
                    }
                    *fn_00544720(_Pnode) = *fn_00544720(_Fixnodeparent);
                    *fn_00544720(_Fixnodeparent) = 1;
                    *fn_00544720(*fn_0054c630(_Pnode)) = 1;
                    ((int(__thiscall*)(void*, NodePtr))fn_00545130)(self, _Fixnodeparent);
                    break;
                }
            }
        }
        *fn_00544720(_Fixnode) = 1;
    }

    fn_00545b70((char*)self + 0xc, 0, _Erasednode);
    fn_00543610((char*)self + 0xc, 0, _Erasednode, 1);

    if (*(unsigned int*)((char*)self + 0x1c) > 0)
        *(unsigned int*)((char*)self + 0x1c) = *(unsigned int*)((char*)self + 0x1c) - 1;

    ((TreeIter*(__thiscall*)(void*, TreeIter*, int, void*))fn_00544730)(self, ret, whereCont, wherePtr);
    return ret;
}

#undef WHERE

#pragma optimize("", on)

extern "C" int __fastcall fn_00545bd0(void* self, int unusedEdx, int a1);

// INFERRED: layout from the disassembly: three dwords, a sub-object at +0xc, two bytes at +0x14/+0x15.
struct Fn00545a10Obj {
    int f0;
    int f4;
    int f8;
    int sub;
    unsigned char b14;
    unsigned char b15;
};

extern "C" Fn00545a10Obj* __fastcall fn_00545a10(Fn00545a10Obj* self, int unusedEdx, int a1, int a2, int a3, int a4, unsigned char a5)
{
    self->f0 = a1;
    self->f4 = a2;
    self->f8 = a3;
    fn_00545bd0(&self->sub, 0, a4);
    self->b14 = a5;
    self->b15 = 0;
    return self;
}

// INFERRED: the target is a free cdecl function that takes two checked vector
// iterators and a third value by value, and returns an iterator by value
// (hidden return pointer at [ebp+8]). It looks like an STL algorithm wrapper
// of the form "first = _Checked_assign_from_base(first, f(_Checked_base(first),
// _Checked_base(last), val))".
// The mangled callee names are truncated in the disassembly, so they use the
// fn_<address> convention.
// The disassembly's "add esp, 4" after each _Checked_base call suggests a
// calling convention this declaration does not reproduce exactly.

struct VecIter {
    int proxy;
    int ptr;
};

extern "C" int fn_005534c0(VecIter* it, int extra);
extern "C" int fn_005468c0(VecIter* dst, int* src);
extern "C" int fn_00546880(int a1);

extern "C" VecIter fn_00545d40(VecIter first, VecIter last, int val)
{
    int base = fn_005534c0(&last, val);
    int base2 = fn_005534c0(&first, base);
    int res = fn_00546880(base2);
    fn_005468c0(&first, &res);

    VecIter out;
    out.proxy = first.proxy;
    out.ptr = first.ptr;
    return out;
}

// INFERRED: args are two 8-byte by-value iterator structs (ebp+8, ebp+0x10); real types unknown.
struct Iter { int a; int b; };

struct Self545da0 {
    unsigned int count;   // [0]
    unsigned int modulo;  // [4]
};

extern "C" void __fastcall fn_00540f50(Iter* self, int unusedEdx);
extern "C" bool __fastcall fn_00540f20(Iter* self, int unusedEdx, Iter* other);
extern "C" void* __fastcall fn_005462c0(Iter* self, int unusedEdx);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" int __fastcall fn_00546290(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00546210(void* self, int unusedEdx, int* a1);

extern "C" void __fastcall fn_00545da0(Self545da0* self, int unusedEdx, Iter cur, Iter end)
{
    unsigned int i = 0;
    for (;; fn_00540f50(&cur, 0)) {
        if (!fn_00540f20(&cur, 0, &end))
            break;
        int q = fn_00540e80(fn_005462c0(&cur, 0), 0);
        int* p = &q;
        char* e = (char*)fn_00546290((char*)self + 8, 0, (int)i);
        fn_00546210(e + 0xc, 0, p);
        i = (i + 1) % self->modulo;
        self->count++;
    }
}

// INFERRED: callee names are mislabeled analogs; real types unknown. Treat as
// "ctor(self, other): self->field0 = 0; self->setPointer(other->count())".
struct Obj545e30 {
    int field0;
};

extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00598fa0(Obj545e30* self, int unusedEdx, int value);

extern "C" Obj545e30* __fastcall fn_00545e30(Obj545e30* self, int unusedEdx, void* arg1)
{
    self->field0 = 0;
    fn_00598fa0(self, 0, fn_00540e80(arg1, 0));
    return self;
}

// INFERRED: layout and helper signatures taken from the disassembly only; not compiled or diffed.
extern "C" int __fastcall fn_00540fb0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00540ce0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int __fastcall fn_005410d0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005400f0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_0053f470(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00541030(void* self);
extern "C" int __fastcall fn_0071f210(int self, int unusedEdx, void* out);
extern "C" void __fastcall fn_004e6c00(int self);
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, int a1);
extern "C" void __fastcall fn_00502a70(void* self);

struct Tmp8 { int a, b; };

extern "C" void __fastcall fn_0053f580(char* self, int unusedEdx, int arg)
{
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, arg);
        fn_00540ce0(self + 0x28, 0, (int)&t);
        fn_00541030(&t);
    }
    {
        Tmp8 t;
        fn_00540fb0(&t, 0, arg);
        fn_00540ce0(self + 0x48, 0, (int)&t);
        fn_00541030(&t);
    }
    int ptr[4];
    int r = fn_0071f210(arg, 0, ptr);
    fn_004e6c00(r + 0x20);
    if ((unsigned char)fn_00402410(ptr, 0)) {
        int tmp;
        int copy = fn_005410d0(&tmp, 0, (int)ptr);
        fn_005400f0(self, 0, copy);
        fn_004d8320(self, 0, arg);
    } else {
        fn_004d8320(self, 0, arg);
    }
    fn_0053f470(self, 0, arg);
    fn_00502a70(ptr);
}

// INFERRED: std::allocator<T>::max_size() for 4-byte T (0x1fffffff = UINT_MAX/8 style bound), max(1, n) form.
struct Allocator550de0 {};

extern "C" unsigned int __fastcall fn_00550de0(Allocator550de0* self, int unusedEdx)
{
    unsigned int count = 0x1fffffff;
    return count > 0 ? count : 1;
}
