You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004ec220 at 0x004ec220   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004ec220 push ebp
004ec221 mov ebp, esp
004ec223 and esp, 0xfffffff8
004ec226 push -1
004ec228 push 0x7caab8
004ec22d mov eax, dword ptr fs:[0]
004ec233 push eax
004ec234 mov dword ptr fs:[0], esp
004ec23b sub esp, 0x84
004ec241 push ebx
004ec242 push ebp
004ec243 push esi
004ec244 push edi
004ec245 push 0x97273c
004ec24a push 0x4d9750
004ec24f call 0x557330 ; ?call_once@boost@@YAXP6AXXZAAJ@Z
004ec254 mov ebx, dword ptr [0x972724]
004ec25a lea ecx, [ebx + 0x10]
004ec25d add esp, 8
004ec260 mov dword ptr [esp + 0x14], ebx
004ec264 mov dword ptr [esp + 0x28], ecx
004ec268 call 0x563090 ; ?lock@GuidRegistryMutex@RBX@@QAEXXZ
004ec26d mov byte ptr [esp + 0x2c], 1
004ec272 mov esi, dword ptr [ebx + 0xc]
004ec275 mov ecx, dword ptr [ebx + 8]
004ec278 xor edi, edi
004ec27a mov dword ptr [esp + 0x9c], edi
004ec281 mov dword ptr [esp + 0x50], ebx
004ec285 mov dword ptr [esp + 0x54], esi
004ec289 mov dword ptr [esp + 0x58], ecx
004ec28d cmp esi, edi
004ec28f jne 0x4ec297
004ec291 mov eax, dword ptr [esp + 0x4c]
004ec295 jmp 0x4ec2ce
004ec297 mov eax, dword ptr [ecx]
004ec299 mov dword ptr [esp + 0x48], edi
004ec29d mov dword ptr [esp + 0x4c], eax
004ec2a1 mov byte ptr [esp + 0x5c], 0
004ec2a6 test eax, eax
004ec2a8 jne 0x4ec2d3
004ec2aa lea ebx, [ebx]
004ec2b0 inc edi
004ec2b1 cmp edi, esi
004ec2b3 jge 0x4ec2c6
004ec2b5 mov eax, dword ptr [ecx + edi*4]
004ec2b8 test eax, eax
004ec2ba je 0x4ec2b0
004ec2bc mov dword ptr [esp + 0x4c], eax
004ec2c0 mov dword ptr [esp + 0x48], edi
004ec2c4 jmp 0x4ec2e4
004ec2c6 mov dword ptr [esp + 0x4c], eax
004ec2ca mov dword ptr [esp + 0x48], edi
004ec2ce mov byte ptr [esp + 0x5c], 1
004ec2d3 cmp byte ptr [esp + 0x5c], 1
004ec2d8 jne 0x4ec2e4
004ec2da cmp ebx, dword ptr [esp + 0x50]
004ec2de je 0x4ec3ed
004ec2e4 mov edi, dword ptr [eax + 0x14]
004ec2e7 mov esi, dword ptr [eax + 0x10]
004ec2ea lea ebp, [eax + 8]
004ec2ed mov dword ptr [esp + 0x38], ebp
004ec2f1 mov dword ptr [esp + 0x3c], edi
004ec2f5 mov dword ptr [esp + 0x40], esi
004ec2f9 test edi, edi
004ec2fb jne 0x4ec303
004ec2fd mov eax, dword ptr [esp + 0x34]
004ec301 jmp 0x4ec335
004ec303 mov eax, dword ptr [esi]
004ec305 xor ecx, ecx
004ec307 mov dword ptr [esp + 0x30], ecx
004ec30b mov dword ptr [esp + 0x34], eax
004ec30f mov byte ptr [esp + 0x44], cl
004ec313 test eax, eax
004ec315 jne 0x4ec33a
004ec317 inc ecx
004ec318 cmp ecx, edi
004ec31a jge 0x4ec32d
004ec31c mov eax, dword ptr [esi + ecx*4]
004ec31f test eax, eax
004ec321 je 0x4ec317
004ec323 mov dword ptr [esp + 0x34], eax
004ec327 mov dword ptr [esp + 0x30], ecx
004ec32b jmp 0x4ec34b
004ec32d mov dword ptr [esp + 0x34], eax
004ec331 mov dword ptr [esp + 0x30], ecx
004ec335 mov byte ptr [esp + 0x44], 1
004ec33a cmp byte ptr [esp + 0x44], 1
004ec33f jne 0x4ec34b
004ec341 cmp ebp, dword ptr [esp + 0x38]
004ec345 je 0x4ec3d4
004ec34b lea edi, [eax + 0x10]
004ec34e mov ebx, 4
004ec353 cmp dword ptr [edi], 0
004ec356 je 0x4ec3b0
004ec358 mov eax, dword ptr [edi]
004ec35a add eax, 4
004ec35d mov eax, dword ptr [eax]
004ec35f cmp eax, 1
004ec362 jne 0x4ec3b0
004ec364 mov eax, dword ptr [edi]
004ec366 test eax, eax
004ec368 je 0x4ec3b0
004ec36a add eax, 4
004ec36d push eax
004ec36e call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ec374 test eax, eax
004ec376 jne 0x4ec3aa
004ec378 mov ecx, dword ptr [edi]
004ec37a mov esi, dword ptr [ecx + 8]
004ec37d test esi, esi
004ec37f je 0x4ec39c
004ec381 mov ecx, dword ptr [esi]
004ec383 mov edx, dword ptr [ecx]
004ec385 mov eax, dword ptr [edx + 4]
004ec388 call eax
004ec38a mov eax, esi
004ec38c mov esi, dword ptr [esi + 4]
004ec38f push eax
004ec390 call 0x6a067a ; ??3@YAXPAX@Z
004ec395 add esp, 4
004ec398 test esi, esi
004ec39a jne 0x4ec381
004ec39c mov ecx, dword ptr [edi]
004ec39e test ecx, ecx
004ec3a0 je 0x4ec3aa
004ec3a2 mov edx, dword ptr [ecx]
004ec3a4 mov eax, dword ptr [edx]
004ec3a6 push 1
004ec3a8 call eax
004ec3aa mov dword ptr [edi], 0
004ec3b0 add edi, 4
004ec3b3 sub ebx, 1
004ec3b6 jne 0x4ec353
004ec3b8 push ebx
004ec3b9 lea ecx, [esp + 0x64]
004ec3bd push ecx
004ec3be lea ecx, [esp + 0x38]
004ec3c2 call 0x4e6c30 ; func_004e6c30
004ec3c7 mov eax, dword ptr [esp + 0x34]
004ec3cb mov ebx, dword ptr [esp + 0x14]
004ec3cf jmp 0x4ec33a
004ec3d4 push 0
004ec3d6 lea edx, [esp + 0x7c]
004ec3da push edx
004ec3db lea ecx, [esp + 0x50]
004ec3df call 0x4e6c90 ; func_004e6c90
004ec3e4 mov eax, dword ptr [esp + 0x4c]
004ec3e8 jmp 0x4ec2d3
004ec3ed mov ecx, dword ptr [esp + 0x14]
004ec3f1 mov eax, dword ptr [ecx + 0x34]
004ec3f4 mov ebx, dword ptr [eax]
004ec3f6 mov esi, dword ptr [ecx + 0x1c]
004ec3f9 mov ebp, dword ptr [0x802890] ; MSVCR90!_invalid_parameter_noinfo
004ec3ff mov dword ptr [esp + 0x1c], ebx
004ec403 mov dword ptr [esp + 0x18], esi
004ec407 jmp 0x4ec410
004ec409 lea esp, [esp]
004ec410 mov ecx, dword ptr [esp + 0x14]
004ec414 mov edi, dword ptr [ecx + 0x34]
004ec417 mov eax, dword ptr [ecx + 0x1c]
004ec41a test esi, esi
004ec41c je 0x4ec422
004ec41e cmp esi, eax
004ec420 je 0x4ec428
004ec422 call ebp
004ec424 mov ecx, dword ptr [esp + 0x14]
004ec428 cmp ebx, edi
004ec42a je 0x4ec4ff
004ec430 test esi, esi
004ec432 jne 0x4ec4ea
004ec438 call ebp
004ec43a xor eax, eax
004ec43c cmp ebx, dword ptr [eax + 0x18]
004ec43f jne 0x4ec443
004ec441 call ebp
004ec443 cmp dword ptr [ebx + 0x1c], 0
004ec447 lea edi, [ebx + 0x1c]
004ec44a je 0x4ec4d4
004ec450 test esi, esi
004ec452 jne 0x4ec4f1
004ec458 call ebp
004ec45a cmp ebx, dword ptr [esi + 0x18]
004ec45d jne 0x4ec461
004ec45f call ebp
004ec461 mov eax, dword ptr [edi]
004ec463 add eax, 4
004ec466 mov eax, dword ptr [eax]
004ec468 cmp eax, 1
004ec46b jne 0x4ec4d4
004ec46d mov eax, dword ptr [esp + 0x18]
004ec471 test eax, eax
004ec473 jne 0x4ec4f8
004ec479 call ebp
004ec47b xor eax, eax
004ec47d mov ecx, dword ptr [esp + 0x1c]
004ec481 cmp ecx, dword ptr [eax + 0x18]
004ec484 jne 0x4ec488
004ec486 call ebp
004ec488 mov eax, dword ptr [edi]
004ec48a test eax, eax
004ec48c je 0x4ec4d4
004ec48e add eax, 4
004ec491 push eax
004ec492 call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ec498 test eax, eax
004ec49a jne 0x4ec4ce
004ec49c mov edx, dword ptr [edi]
004ec49e mov esi, dword ptr [edx + 8]
004ec4a1 test esi, esi
004ec4a3 je 0x4ec4c0
004ec4a5 mov ecx, dword ptr [esi]
004ec4a7 mov eax, dword ptr [ecx]
004ec4a9 mov edx, dword ptr [eax + 4]
004ec4ac call edx
004ec4ae mov eax, esi
004ec4b0 mov esi, dword ptr [esi + 4]
004ec4b3 push eax
004ec4b4 call 0x6a067a ; ??3@YAXPAX@Z
004ec4b9 add esp, 4
004ec4bc test esi, esi
004ec4be jne 0x4ec4a5
004ec4c0 mov ecx, dword ptr [edi]
004ec4c2 test ecx, ecx
004ec4c4 je 0x4ec4ce
004ec4c6 mov eax, dword ptr [ecx]
004ec4c8 mov edx, dword ptr [eax]
004ec4ca push 1
004ec4cc call edx
004ec4ce mov dword ptr [edi], 0
004ec4d4 lea ecx, [esp + 0x18]
004ec4d8 call 0x4d7240 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@W4Number@BrickColor@RBX@@VColor4@G3D@@U?$less
004ec4dd mov ebx, dword ptr [esp + 0x1c]
004ec4e1 mov esi, dword ptr [esp + 0x18]
004ec4e5 jmp 0x4ec410
004ec4ea mov eax, dword ptr [esi]
004ec4ec jmp 0x4ec43c
004ec4f1 mov esi, dword ptr [esi]
004ec4f3 jmp 0x4ec45a
004ec4f8 mov eax, dword ptr [eax]
004ec4fa jmp 0x4ec47d
004ec4ff mov eax, dword ptr [ecx + 0x54]
004ec502 mov ebx, dword ptr [eax]
004ec504 mov esi, dword ptr [ecx + 0x3c]
004ec507 mov dword ptr [esp + 0x24], ebx
004ec50b mov dword ptr [esp + 0x20], esi
004ec50f nop
004ec510 mov edi, dword ptr [ecx + 0x54]
004ec513 mov eax, dword ptr [ecx + 0x3c]
004ec516 test esi, esi
004ec518 je 0x4ec51e
004ec51a cmp esi, eax
004ec51c je 0x4ec520
004ec51e call ebp
004ec520 cmp ebx, edi
004ec522 je 0x4ec5fe
004ec528 test esi, esi
004ec52a jne 0x4ec5e9
004ec530 call ebp
004ec532 xor eax, eax
004ec534 cmp ebx, dword ptr [eax + 0x18]
004ec537 jne 0x4ec53b
004ec539 call ebp
004ec53b cmp dword ptr [ebx + 0x24], 0
004ec53f lea edi, [ebx + 0x24]
004ec542 je 0x4ec5cf
004ec548 test esi, esi
004ec54a jne 0x4ec5f0
004ec550 call ebp
004ec552 cmp ebx, dword ptr [esi + 0x18]
004ec555 jne 0x4ec559
004ec557 call ebp
004ec559 mov eax, dword ptr [edi]
004ec55b add eax, 4
004ec55e mov eax, dword ptr [eax]
004ec560 cmp eax, 1
004ec563 jne 0x4ec5cf
004ec565 mov eax, dword ptr [esp + 0x20]
004ec569 test eax, eax
004ec56b jne 0x4ec5f7
004ec571 call ebp
004ec573 xor eax, eax
004ec575 mov ecx, dword ptr [esp + 0x24]
004ec579 cmp ecx, dword ptr [eax + 0x18]
004ec57c jne 0x4ec580
004ec57e call ebp
004ec580 mov eax, dword ptr [edi]
004ec582 test eax, eax
004ec584 je 0x4ec5cf
004ec586 add eax, 4
004ec589 push eax
004ec58a call dword ptr [0x8021ac] ; KERNEL32!InterlockedDecrement
004ec590 test eax, eax
004ec592 jne 0x4ec5c9
004ec594 mov edx, dword ptr [edi]
004ec596 mov esi, dword ptr [edx + 8]
004ec599 test esi, esi
004ec59b je 0x4ec5bb
004ec59d lea ecx, [ecx]
004ec5a0 mov ecx, dword ptr [esi]
004ec5a2 mov eax, dword ptr [ecx]
004ec5a4 mov edx, dword ptr [eax + 4]
004ec5a7 call edx
004ec5a9 mov eax, esi
004ec5ab mov esi, dword ptr [esi + 4]
004ec5ae push eax
004ec5af call 0x6a067a ; ??3@YAXPAX@Z
004ec5b4 add esp, 4
004ec5b7 test esi, esi
004ec5b9 jne 0x4ec5a0
004ec5bb mov ecx, dword ptr [edi]
004ec5bd test ecx, ecx
004ec5bf je 0x4ec5c9
004ec5c1 mov eax, dword ptr [ecx]
004ec5c3 mov edx, dword ptr [eax]
004ec5c5 push 1
004ec5c7 call edx
004ec5c9 mov dword ptr [edi], 0
004ec5cf lea ecx, [esp + 0x20]
004ec5d3 call 0x438770 ; ?_Inc@const_iterator@?$_Tree@V?$_Tmap_traits@PBVClassDescriptor@Reflection@RBX@@V?$vector@
004ec5d8 mov ebx, dword ptr [esp + 0x24]
004ec5dc mov esi, dword ptr [esp + 0x20]
004ec5e0 mov ecx, dword ptr [esp + 0x14]
004ec5e4 jmp 0x4ec510
004ec5e9 mov eax, dword ptr [esi]
004ec5eb jmp 0x4ec534
004ec5f0 mov esi, dword ptr [esi]
004ec5f2 jmp 0x4ec552
004ec5f7 mov eax, dword ptr [eax]
004ec5f9 jmp 0x4ec575
004ec5fe mov ecx, dword ptr [esp + 0x28]
004ec602 mov dword ptr [esp + 0x9c], 0xffffffff
004ec60d call 0x5630e0 ; ?unlock@GuidRegistryMutex@RBX@@QAEXXZ
004ec612 mov ecx, dword ptr [esp + 0x94]
004ec619 pop edi
004ec61a mov dword ptr fs:[0], ecx
004ec621 pop esi
004ec622 pop ebp
004ec623 pop ebx
004ec624 mov esp, ebp
004ec626 pop ebp
004ec627 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_004e6c30: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e6c30(void* self, int unusedEdx, int a1, int a2);
fn_004e6c90: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none


## Your previous attempt failed to compile. Compiler errors:
[{'source': 'C:\\Users\\colin\\RoConstruct\\rebuild\\2008-06\\native-classes\\AutoRecover_004ec220.cpp', 'error': 'inputs changed during compile; rerun'}]
## Previous source:
```cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: layouts guessed from the disassembly; the registry is a singleton with a mutex
// at +0x10, a hash container at +8/+0xc, and two std::map-like trees at +0x1c and +0x3c.
#include <windows.h>

extern "C" int __fastcall fn_004e6c30(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e6c90(void* self, int unusedEdx, int a1, int a2);
extern "C" void fn_00557330(void (*once)(), long* flag);
extern "C" void __fastcall fn_00563090(void* mutex);
extern "C" void __fastcall fn_005630e0(void* mutex);
extern "C" void fn_004d9750();

struct RefBase { virtual void destroy(int del) = 0; };
struct RefNode { RefBase* obj; RefNode* next; };
struct RefCount { void* vt; long count; RefNode* nodes; };

static void releaseRef(RefCount** slot)
{
    RefCount* rc = *slot;
    if (!rc) return;
    if (*(long*)((char*)rc + 4) != 1) { *slot = 0; return; }
    if (InterlockedDecrement((long*)((char*)rc + 4)) == 0) {
        RefNode* n = rc->nodes;
        while (n) {
            RefNode* cur = n;
            n = n->next;
            n->obj;
            operator delete(cur);
        }
        if (*slot) (*(void (**)(RefCount*, int))(*(void***)*slot))(*slot, 1);
    }
    *slot = 0;
}

struct TreeNode {
    TreeNode* left; TreeNode* parent; TreeNode* right;
    char pad[0x10];
    RefCount* value;
};

struct Registry {
    char pad0[8];
    void** buckets;      // +8
    int bucketCount;     // +0xc
    char mutex[0x10];    // +0x10 (lock object)
    char pad1[0x0c - 0x0c];
};

extern Registry* g_registry;   // 0x972724
extern long g_registryOnce;    // 0x97273c

extern "C" void fn_004ec220()
{
    fn_00557330(fn_004d9750, &g_registryOnce);
    Registry* r = g_registry;
    fn_00563090((char*)r + 0x10);

    // hash container walk: release the 4 slots of every bucket entry
    void** buckets = *(void***)((char*)r + 8);
    int count = *(int*)((char*)r + 0xc);
    for (int i = 0; i < count; ++i) {
        char* entry = (char*)buckets[i];
        if (!entry) continue;
        RefCount** slots = (RefCount**)(entry + 0x10);
        for (int k = 0; k < 4; ++k)
            releaseRef(&slots[k]);
    }

    // first tree: head at +0x34, value at node+0x1c
    TreeNode* head = *(TreeNode**)((char*)r + 0x34);
    for (TreeNode* n = *(TreeNode**)head; n != head; n = n->right)
        releaseRef((RefCount**)((char*)n + 0x1c));

    // second tree: head at +0x54, value at node+0x24
    head = *(TreeNode**)((char*)r + 0x54);
    for (TreeNode* n = *(TreeNode**)head; n != head; n = n->right)
        releaseRef((RefCount**)((char*)n + 0x24));

    fn_005630e0((char*)r + 0x10);
}

```
Fix and answer with the full corrected file in one cpp fenced block.