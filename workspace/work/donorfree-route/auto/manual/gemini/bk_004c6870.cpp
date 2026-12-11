// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// Red-black tree insert fixup. Parent pointers carry the colour in bit 0:
// bit set = black, bit clear = red.
struct RbNode {
    unsigned parentColor;
    RbNode*  left;
    RbNode*  right;
};

// INFERRED: the callees are the rotations. The disassembly shows plain cdecl calls
// (push header, push node, add esp, 8), so they are declared cdecl here.
extern "C" void fn_004c6770(RbNode* node, RbNode* header);
extern "C" void fn_004c67f0(RbNode* node, RbNode* header);

#define RB_PTR(w) ((RbNode*)((w) & 0xfffffffeu))

extern "C" void fn_004c6870(RbNode* x, RbNode* header)
{
    x->parentColor &= 0xfffffffeu;
    while (x != RB_PTR(header->parentColor)) {
        if (RB_PTR(x->parentColor)->parentColor & 1)
            break;
        RbNode* uncle;
        if (RB_PTR(x->parentColor) == RB_PTR(RB_PTR(x->parentColor)->parentColor)->left) {
            uncle = RB_PTR(RB_PTR(x->parentColor)->parentColor)->right;
            if (uncle && !(uncle->parentColor & 1))
                goto recolor;
            if (x == RB_PTR(x->parentColor)->right) {
                x = RB_PTR(x->parentColor);
                fn_004c6770(x, header);
            }
            RB_PTR(x->parentColor)->parentColor |= 1;
            RB_PTR(RB_PTR(x->parentColor)->parentColor)->parentColor &= 0xfffffffeu;
            fn_004c67f0(RB_PTR(RB_PTR(x->parentColor)->parentColor), header);
            continue;
        } else {
            uncle = RB_PTR(RB_PTR(x->parentColor)->parentColor)->left;
            if (uncle && !(uncle->parentColor & 1))
                goto recolor;
            if (x == RB_PTR(x->parentColor)->left) {
                x = RB_PTR(x->parentColor);
                fn_004c67f0(x, header);
            }
            RB_PTR(x->parentColor)->parentColor |= 1;
            RB_PTR(RB_PTR(x->parentColor)->parentColor)->parentColor &= 0xfffffffeu;
            fn_004c6770(RB_PTR(RB_PTR(x->parentColor)->parentColor), header);
            continue;
        }
    recolor:
        RB_PTR(x->parentColor)->parentColor |= 1;
        uncle->parentColor |= 1;
        RB_PTR(RB_PTR(x->parentColor)->parentColor)->parentColor &= 0xfffffffeu;
        x = RB_PTR(RB_PTR(x->parentColor)->parentColor);
    }
    RB_PTR(header->parentColor)->parentColor |= 1;
}
