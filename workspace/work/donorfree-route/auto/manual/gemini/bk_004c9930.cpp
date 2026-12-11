// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: node layout from the disassembly (+0 parent|color bit, +4 and +8 are links).
struct RocNode {
    unsigned int f0;
    RocNode*     f4;
    RocNode*     f8;
};

// INFERRED: the original caller pops the stack after both calls ("add esp, 4" and "add esp, 8")
// and never sets up ecx, so both callees are treated as plain cdecl here.
// This departs from the __fastcall convention given in the task.
extern "C" int fn_004c6710(RocNode** a1);
extern "C" int fn_004c6870(RocNode* a1, RocNode* a2);

// INFERRED: tree-style link-in helper; (a = new node, b = anchor node, c = header/root)
extern "C" void fn_004c9930(RocNode* a, RocNode* b, RocNode* c)
{
    RocNode* const null_node = 0;
    if (b->f4 != null_node && b->f4 != c) {
        RocNode* t = b;
        fn_004c6710(&t);
        b = t;
        b->f8 = a;
        if (b == c->f8)
            c->f8 = a;
    } else {
        b->f4 = a;
        if (b == c) {
            c->f0 = (c->f0 & 1) | (unsigned int)a;
            c->f8 = a;
        } else if (b == c->f4) {
            c->f4 = a;
        }
    }
    a->f0 = (a->f0 & 1) | (unsigned int)b;
    a->f4 = null_node;
    a->f8 = null_node;
    fn_004c6870(a, c);
}
