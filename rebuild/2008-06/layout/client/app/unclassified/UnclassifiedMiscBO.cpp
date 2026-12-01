// INFERRED: the disassembly pushes no stack arguments before the call, so the
// callee is declared with none, despite the "2 stack args" hint.
extern "C" int __fastcall fn_00550de0(void* self, int unusedEdx);

// INFERRED: the class is unknown, so the object is treated as an opaque struct.
struct Unknown543650;

extern "C" int __fastcall fn_00543650(Unknown543650* self, int unusedEdx)
{
    // INFERRED: forwards the sub-object at this+0x14 and returns the callee's eax.
    return fn_00550de0(reinterpret_cast<char*>(self) + 0x14, unusedEdx);
}

#include <string>
#include <stdexcept>

// INFERRED: this is the checked std::set<int>::erase(iterator) tree-removal
// routine (VC9 _Tree::erase), with one proxy dword and one node dword per
// iterator.

struct Local_00543670Iter {
    int proxy;
    int node;
};

struct Local_00543670Tree {
    char pad[0xc];
    char alloc[0x10];   // allocator subobject at +0xc
    unsigned size;      // +0x1c
};

extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);          // iterator::_Mynode
extern "C" int __fastcall fn_005428f0(void* self, int unusedEdx);          // iterator::operator++
extern "C" int fn_00541d90(int a1);                                        // _Isnil
extern "C" int fn_00541da0(int a1);                                        // _Right
extern "C" int fn_0054c630(int a1);                                        // _Left
extern "C" int fn_0054c640(int a1);                                        // _Parent
extern "C" int fn_00543630(int a1);                                        // _Color
extern "C" int fn_00545510(int a1);                                        // _Min
extern "C" int fn_005454d0(int a1);                                        // _Max
extern "C" int __fastcall fn_004024a0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_005423f0(void* self, int unusedEdx);          // _Root
extern "C" int __fastcall fn_005508e0(void* self, int unusedEdx);          // _Lmost
extern "C" int __fastcall fn_0054cec0(void* self, int unusedEdx);          // _Rmost
extern "C" int __fastcall fn_00550900(void* self, int unusedEdx, int a1);  // _Lrotate
extern "C" int __fastcall fn_00544070(void* self, int unusedEdx, int a1);  // _Rrotate
extern "C" int __fastcall fn_005442d0(void* self, int unusedEdx, int a1);  // destroy
extern "C" int __fastcall fn_00543610(void* self, int unusedEdx, int a1, int a2); // deallocate
extern "C" int __fastcall fn_00544730(void* self, int unusedEdx, int a1, int a2, int a3); // _Make_iter
extern "C" void* __fastcall fn_00543670(Local_00543670Tree* self, int unusedEdx, int retSlot, int proxy, int node);

#define ISNIL(n)   (*(char*)fn_00541d90(n))
#define RIGHT(n)   (*(int*)fn_00541da0(n))
#define LEFT(n)    (*(int*)fn_0054c630(n))
#define PARENT(n)  (*(int*)fn_0054c640(n))
#define COLOR(n)   (*(char*)fn_00543630(n))

extern "C" void* __fastcall fn_00543670(Local_00543670Tree* self, int unusedEdx, int retSlot, int proxy, int node)
{
    Local_00543670Iter where;
    where.proxy = proxy;
    where.node = node;

    if (ISNIL(fn_0054bf70(&where, 0)))
        throw std::out_of_range(std::string("invalid map/set<T> iterator"));

    int erased = fn_0054bf70(&where, 0);
    fn_005428f0(&where, 0);

    int pnode = erased;
    int fixnode;
    int fixnodeparent;

    if (ISNIL(LEFT(pnode)))
        fixnode = RIGHT(pnode);
    else if (ISNIL(RIGHT(pnode)))
        fixnode = LEFT(pnode);
    else {
        pnode = fn_0054bf70(&where, 0);
        fixnode = RIGHT(pnode);
    }

    if (pnode == erased) {
        fixnodeparent = PARENT(erased);
        if (!ISNIL(fixnode))
            PARENT(fixnode) = fixnodeparent;
        if (*(int*)fn_005423f0(self, 0) == erased)
            *(int*)fn_005423f0(self, 0) = fixnode;
        else if (LEFT(fixnodeparent) == erased)
            LEFT(fixnodeparent) = fixnode;
        else
            RIGHT(fixnodeparent) = fixnode;

        if (*(int*)fn_005508e0(self, 0) == erased)
            *(int*)fn_005508e0(self, 0) = ISNIL(fixnode) ? fixnodeparent : fn_00545510(fixnode);
        if (*(int*)fn_0054cec0(self, 0) == erased)
            *(int*)fn_0054cec0(self, 0) = ISNIL(fixnode) ? fixnodeparent : fn_005454d0(fixnode);
    } else {
        PARENT(LEFT(erased)) = pnode;
        LEFT(pnode) = LEFT(erased);
        if (pnode == RIGHT(erased))
            fixnodeparent = pnode;
        else {
            fixnodeparent = PARENT(pnode);
            if (!ISNIL(fixnode))
                PARENT(fixnode) = fixnodeparent;
            LEFT(fixnodeparent) = fixnode;
            RIGHT(pnode) = RIGHT(erased);
            PARENT(RIGHT(erased)) = pnode;
        }
        if (*(int*)fn_005423f0(self, 0) == erased)
            *(int*)fn_005423f0(self, 0) = pnode;
        else if (LEFT(PARENT(erased)) == erased)
            LEFT(PARENT(erased)) = pnode;
        else
            RIGHT(PARENT(erased)) = pnode;
        PARENT(pnode) = PARENT(erased);
        char t = COLOR(pnode);
        COLOR(pnode) = COLOR(erased);
        COLOR(erased) = t;
    }

    if (COLOR(erased) == 1) {
        for (; fixnode != *(int*)fn_005423f0(self, 0) && COLOR(fixnode) == 1;
             fixnodeparent = PARENT(fixnode)) {
            if (fixnode == LEFT(fixnodeparent)) {
                pnode = RIGHT(fixnodeparent);
                if (COLOR(pnode) == 0) {
                    COLOR(pnode) = 1;
                    COLOR(fixnodeparent) = 0;
                    fn_00550900(self, 0, fixnodeparent);
                    pnode = RIGHT(fixnodeparent);
                }
                if (ISNIL(pnode))
                    fixnode = fixnodeparent;
                else if (COLOR(LEFT(pnode)) == 1 && COLOR(RIGHT(pnode)) == 1) {
                    COLOR(pnode) = 0;
                    fixnode = fixnodeparent;
                } else {
                    if (COLOR(RIGHT(pnode)) == 1) {
                        COLOR(LEFT(pnode)) = 1;
                        COLOR(pnode) = 0;
                        fn_00544070(self, 0, pnode);
                        pnode = RIGHT(fixnodeparent);
                    }
                    COLOR(pnode) = COLOR(fixnodeparent);
                    COLOR(fixnodeparent) = 1;
                    COLOR(RIGHT(pnode)) = 1;
                    fn_00550900(self, 0, fixnodeparent);
                    break;
                }
            } else {
                pnode = LEFT(fixnodeparent);
                if (COLOR(pnode) == 0) {
                    COLOR(pnode) = 1;
                    COLOR(fixnodeparent) = 0;
                    fn_00544070(self, 0, fixnodeparent);
                    pnode = LEFT(fixnodeparent);
                }
                if (ISNIL(pnode))
                    fixnode = fixnodeparent;
                else if (COLOR(RIGHT(pnode)) == 1 && COLOR(LEFT(pnode)) == 1) {
                    COLOR(pnode) = 0;
                    fixnode = fixnodeparent;
                } else {
                    if (COLOR(LEFT(pnode)) == 1) {
                        COLOR(RIGHT(pnode)) = 1;
                        COLOR(pnode) = 0;
                        fn_00550900(self, 0, pnode);
                        pnode = LEFT(fixnodeparent);
                    }
                    COLOR(pnode) = COLOR(fixnodeparent);
                    COLOR(fixnodeparent) = 1;
                    COLOR(LEFT(pnode)) = 1;
                    fn_00544070(self, 0, fixnodeparent);
                    break;
                }
            }
        }
        COLOR(fixnode) = 1;
    }

    fn_005442d0(self->alloc, 0, erased);
    fn_00543610(self->alloc, 0, erased, 1);
    if (self->size > 0)
        --self->size;

    fn_00544730(self, 0, retSlot, where.proxy, where.node);
    return (void*)retSlot;
}

#include <new>

// INFERRED: object layout unknown; allocator lives at self+0xc (ecx+0xc passed to allocate).
extern "C" int __fastcall fn_00550e10(void* alloc, int unusedEdx, int count);
extern "C" int __fastcall fn_00545a10(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5);

// INFERRED: target is unnamed; the disassembly shows 5 stack args read from [ebp+8..0x18] (last one a byte).
extern "C" void* __fastcall fn_005441a0(char* self, int unusedEdx, int a1, int a2, int a3, int a4, unsigned char a5)
{
    void* where = (void*)fn_00550e10(self + 0xc, 0, 1);
    void* mem = ::operator new(0x18, where);
    void* node = 0;
    if (mem)
        node = (void*)fn_00545a10(mem, 0, a1, a2, a3, a4, a5);
    return node;
}

extern "C" int __fastcall fn_005425f0(void* self, int unusedEdx, int a1);

// INFERRED: object layout unknown; first dword is zeroed
struct Obj {
    int first;
};

extern "C" Obj* __fastcall fn_00544320(Obj* self, int unusedEdx, int* arg)
{
    self->first = 0;
    fn_005425f0(self, 0, *arg);
    return self;
}

// INFERRED: constructor-like wrapper; ecx passed through to fn_00545770, which takes 2 stack args per inferred convention but the disassembly pushes none, so declared with no extra args here.
extern "C" int __fastcall fn_00545770(void* self, int unusedEdx);

extern "C" void* __fastcall fn_005443a0(void* self, int unusedEdx)
{
    fn_00545770(self, 0);
    return self;
}

#include <set>

extern "C" int __fastcall fn_0053f4e0(void* self, int unusedEdx, int a1);

// INFERRED: object owns a std::set<int> at offset 8; element values are used as object pointers.
struct fn_0053f470_Owner {
    char pad[8];
    std::set<int> items;
};

// INFERRED: the stack argument is passed through unchanged to fn_0053f4e0; the return value is unused.
extern "C" void __fastcall fn_0053f470(fn_0053f470_Owner* self, int unusedEdx, int arg)
{
    std::set<int>::iterator it = self->items.begin();
    std::set<int>::iterator last = self->items.end();
    for (; it != last; ++it) {
        if (fn_0053f4e0((void*)(*it), 0, arg))
            break;
    }
}

// INFERRED: this is the std::_Tree iterator increment (_Inc) with a checked-iterator
// validity test in front. The node accessors are helpers (_Isnil, _Right, _Min, _Parent).

// The call goes through an import-table slot, so declare it dllimport.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

struct TreeIter {
    int _unused0;
    int _Ptr; // node pointer at +4
};

// INFERRED: no stack argument is pushed at the call site, so the a1 parameter is dropped.
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int fn_00541d90(int a1);
extern "C" int fn_00541da0(int a1);
extern "C" int fn_00545510(int a1);
// INFERRED: the call site pushes one arg and the caller cleans up (cdecl), despite the
// thiscall guess in the hint.
extern "C" int fn_0054c640(int a1);

extern "C" void __fastcall fn_005445d0(TreeIter* self, int unusedEdx)
{
    if (!fn_00402410(self, 0))
        _invalid_parameter_noinfo();

    if (*(char*)fn_00541d90(self->_Ptr) != 0) {
        _invalid_parameter_noinfo();
        return;
    }

    int right = *(int*)fn_00541da0(self->_Ptr);
    if (*(char*)fn_00541d90(right) == 0) {
        self->_Ptr = fn_00545510(*(int*)fn_00541da0(self->_Ptr));
        return;
    }

    int node;
    for (;;) {
        node = *(int*)fn_0054c640(self->_Ptr);
        if (*(char*)fn_00541d90(node) != 0)
            break;
        if (self->_Ptr != *(int*)fn_00541da0(node))
            break;
        self->_Ptr = node;
    }
    self->_Ptr = node;
}
