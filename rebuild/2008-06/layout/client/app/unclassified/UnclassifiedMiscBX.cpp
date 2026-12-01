struct Slot { int a; int b; int c; };
extern "C" void* __stdcall fn_005875e0(void* desc);
extern "C" int __fastcall fn_004e8e70(void* self, int unusedEdx, void* a1, void* a2, void* a3, int a4);

// INFERRED: 5875e0 takes one stack arg (no ecx set); remaining 4 pushes feed 4e8e70.
extern "C" Slot* __fastcall fn_004e9020(void* self, int unusedEdx, Slot* out, void* desc, void* a3, void* a4)
{
    volatile int zero = 0;
    (void)zero;
    if (desc) {
        void* sig = fn_005875e0(desc);
        fn_004e8e70((char*)sig + 0x10, 0, out, &a4, a3, 0);
        return out;
    }
    out->b = 0;
    out->c = 0;
    *((char*)out + 0xc) = 0;
    return out;
}

extern "C" int __fastcall fn_004e7810(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e87c0(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7dc0(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508530(unsigned n);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int n);

// INFERRED: vtable of G3D Array<int>; unknown global, address-taken
extern "C" char g_00826bf4[];

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set; 16-byte Array<int> value copied via fn_004e7810
struct Arr {
    void* vt;
    int d[3];
    Arr(const Arr& o) {
        vt = (void*)g_00826bf4;
        fn_004e7810(this, 0, (int)&o);
    }
};

struct Node {
    unsigned hash;
    unsigned key;
    Arr value;
    Node* next;
};

struct Tbl {
    int pad;
    int size;
    Node** bucket;
    unsigned numBuckets;
    void set(const unsigned* key, const Arr& value);
};

extern "C" void __fastcall fn_004e9070(Tbl* self, int unusedEdx, const unsigned* key, const Arr* value) {
    self->set(key, *value);
}

void Tbl::set(const unsigned* key, const Arr& value) {
    unsigned h = *key;
    unsigned b = h % numBuckets;
    Node* n = bucket[b];
    if (!n) {
        Node* m = (Node*)fn_00508530(0x1c);
        Node* r = 0;
        if (m) {
            Arr tmp(value);
            r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, 0);
        }
        bucket[b] = r;
        ++size;
        return;
    }
    int count = 1;
    bool conflict = true;
    while (n) {
        conflict = conflict && n->hash == h;
        if (h == n->hash && n->key == h) {
            Arr* v = &n->value;
            if (v != &value) {
                fn_004d7dc0(v, 0);
                fn_004e7810(v, 0, (int)&value);
            }
            return;
        }
        n = n->next;
        ++count;
    }
    if (!conflict && count > 5 && numBuckets < (unsigned)(size * 4)) {
        fn_004e5e10(this, 0, numBuckets * 2 + 1);
    }
    b = h % numBuckets;
    Node* m = (Node*)fn_00508530(0x1c);
    Node* r = 0;
    if (m) {
        Arr tmp(value);
        r = (Node*)(void*)fn_004e87c0(m, 0, (int)*key, ((int*)&tmp)[0], ((int*)&tmp)[1], ((int*)&tmp)[2], ((int*)&tmp)[3], (int)h, (int)bucket[b]);
    }
    bucket[b] = r;
    ++size;
}

#include <stddef.h>

namespace G3D {
class System {
public:
    static void* malloc(size_t n);
};
}

// INFERRED: 16-byte value with a vptr, copy-constructed by fn_004e7880 and destroyed by fn_004d7e30.
struct TblValue;
extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);

struct TblValue {
    int d[3];
    virtual void anchor() {}
    TblValue(const TblValue& o) { fn_004e7880(this, 0, (int)&o); }
};

// INFERRED: hash node of G3D::Table: hash, key, value, next (0x1c bytes)
struct TblNode {
    unsigned hashCode;
    unsigned key;
    TblValue value;
    TblNode* next;
};

// INFERRED: G3D::Table layout
struct TblTable {
    int pad0;
    int _size;
    TblNode** bucket;
    unsigned numBuckets;
};

// node constructor: (key, value by value, hash, next)
extern "C" int __fastcall fn_004e8880(void* self, int unusedEdx, unsigned key, TblValue value, unsigned hash, TblNode* next);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int newSize);

extern "C" void __fastcall fn_004e9210(TblTable* self, int unusedEdx, const unsigned* key, const TblValue* value)
{
    unsigned code = *key;
    unsigned b = code % self->numBuckets;
    TblNode* node = self->bucket[b];

    if (node == 0) {
        TblNode* n = (TblNode*)G3D::System::malloc(sizeof(TblNode));
        if (n) {
            fn_004e8880(n, 0, *key, *value, code, (TblNode*)0);
            self->bucket[b] = n;
        } else {
            self->bucket[b] = 0;
        }
        ++self->_size;
        return;
    }

    int len = 1;
    bool allSame = true;
    do {
        allSame = allSame && (code == node->hashCode);
        if (code == node->hashCode && node->key == code) {
            if (&node->value != value) {
                fn_004d7e30(&node->value, 0);
                fn_004e7880(&node->value, 0, (int)value);
            }
            return;
        }
        node = node->next;
        ++len;
    } while (node);

    if (!allSame && len > 5 && (int)self->numBuckets < self->_size * 20) {
        fn_004e5e10(self, 0, (int)(self->numBuckets * 2 + 1));
    }

    b = code % self->numBuckets;
    TblNode* n = (TblNode*)G3D::System::malloc(sizeof(TblNode));
    if (n) {
        fn_004e8880(n, 0, *key, *value, code, self->bucket[b]);
        self->bucket[b] = n;
    } else {
        self->bucket[b] = 0;
    }
    ++self->_size;
}

// INFERRED: partial draft. The disassembly was truncated at 0x4da584, so the tail after the '.raw' append is guessed.
#include <string>

// INFERRED: ContentId = string followed by a Name pointer at +0x1c.
struct ContentIdLike : std::string {
    const void* name;
};

struct SkyFace {
    std::string path;
    const void* name;
};

struct ServiceProviderLike;
struct ContentProviderLike;
struct SkyOwner {
    char pad[0x14];
    ServiceProviderLike* serviceProvider; // +0x14
};

extern "C" int __fastcall fn_004b3870(void* self, int unusedEdx);
extern "C" const void* fn_00554270();                 // Name::getNullName
extern "C" ContentIdLike* fn_0055bd80(ContentIdLike* out, const char* s); // ContentId::fromAssets
extern "C" ContentProviderLike* __fastcall fn_0041eea0(ServiceProviderLike* sp, int unusedEdx); // create<ContentProvider>
extern "C" std::string* __fastcall fn_00561e30(ContentProviderLike* cp, int unusedEdx, std::string* out, const SkyFace* id); // getFile
extern "C" int fn_0050edb0(const std::string& path); // GImage::resolveFormat
extern "C" void fn_0055d0b0(std::string* out, const char* s); // LDraw2Lua::resolveMapPath

static const char* const kFormatExt[8] = { ".raw", ".raw", ".raw", ".raw", ".raw", ".raw", ".raw", ".raw" }; // INFERRED

static ContentProviderLike* getCP(SkyOwner* self)
{
    return self->serviceProvider ? fn_0041eea0(self->serviceProvider, 0) : 0;
}

extern "C" void __fastcall fn_004d9e00(SkyOwner* self, int unusedEdx, int arg1)
{
    std::string files[6];
    char* sky = 0;
    if (self->serviceProvider)
        sky = (char*)(size_t)fn_004b3870(self->serviceProvider, 0);

    SkyFace faces[6];
    for (int i = 0; i < 6; ++i)
        faces[i].name = fn_00554270();

    static const char* const names[6] = {
        "Sky\\null_plainsky512_up.jpg", "Sky\\null_plainsky512_lf.jpg",
        "Sky\\null_plainsky512_rt.jpg", "Sky\\null_plainsky512_bk.jpg",
        "Sky\\null_plainsky512_ft.jpg", "Sky\\null_plainsky512_dn.jpg"
    };
    static const int offs[6] = { 0x130, 0x150, 0x170, 0x190, 0x1b0, 0x1d0 };

    char* skyObj = sky ? *(char**)(sky + 0x2d4) : 0;
    if (!skyObj) {
        for (int i = 0; i < 6; ++i) {
            ContentIdLike tmp;
            ContentIdLike* c = fn_0055bd80(&tmp, names[i]);
            faces[i].path = *c;
            faces[i].name = c->name;
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            ContentIdLike* c = (ContentIdLike*)(skyObj + offs[i]);
            faces[i].path = *c;
            faces[i].name = c->name;
        }
    }

    // INFERRED: order of getFile calls follows the disassembly (dn, bk... pairs by face).
    static const int order[6] = { 5, 3, 1, 2, 4, 0 };
    for (int i = 0; i < 6; ++i) {
        SkyFace id = faces[order[i]];
        std::string tmp;
        files[i] = *fn_00561e30(getCP(self), 0, &tmp, &id);
    }

    std::string dir, base;
    // Ogre::StringUtil::splitFilename(files[0], dir, base) is an rgmain import; omitted here.
    if (dir.find(".raw", 0, 1) == std::string::npos) {
        int fmt = fn_0050edb0(files[0]);
        std::string ext;
        if (fmt >= 0 && fmt < 8)
            ext = std::string(".raw") + kFormatExt[fmt];
        else
            ext = ".raw";
        // INFERRED: remaining tail (map path resolution) not visible in the truncated disassembly.
        static const int rorder[6] = { 4, 5, 3, 2, 0, 1 };
        for (int i = 0; i < 6; ++i) {
            std::string tmp;
            fn_0055d0b0(&tmp, names[rorder[i]]);
            files[i] = tmp;
        }
    }
}

// INFERRED: std::map<K,V>::insert(hint, value) in debug-iterator form (_HAS_ITERATOR_DEBUGGING-style
// proxy check). Layout from the disassembly: +0 proxy, +8 comparator, +0x18 head node, +0x1c size.
// _invalid_parameter_noinfo checks are omitted; the debug-iterator proxy checks are not reproduced.

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    int key[1];          // key lives at +0xc
    char pad[0x29 - 0x10];
    char isnil;          // +0x29
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreeMap {
    void* proxy;
    int unused4;
    char cmp[0x10];      // comparator at +8
    TreeNode* head;      // +0x18
    int size;            // +0x1c
};

extern "C" int __fastcall fn_004e7cd0(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
extern "C" int __fastcall fn_004e61a0(void* self, int unusedEdx, int a1, int a2);
extern "C" TreeIter* __fastcall fn_004e8d50(void* self, int unusedEdx, int a1, int a2);
extern "C" void __fastcall fn_004386e0(TreeIter* it);   // _Dec
extern "C" void __fastcall fn_00438770(TreeIter* it);   // _Inc
extern "C" bool __fastcall fn_005ecca0(TreeIter* a, int unusedEdx, TreeIter* b);   // operator==

extern "C" TreeIter* __fastcall fn_004e9a30(TreeMap* self, int unusedEdx,
                                            TreeIter* out, void* hintProxy,
                                            TreeNode* hintNode, int key)
{
    void* cmp = self->cmp;
    TreeNode* head = self->head;

    if (self->size == 0) {
        fn_004e7cd0(self, 0, (int)out, 1, (int)head, key);
        return out;
    }

    if (hintNode == head->left) {
        if (fn_004e61a0(cmp, 0, key, (int)&hintNode->key[0])) {
            fn_004e7cd0(self, 0, (int)out, 1, (int)hintNode, key);
            return out;
        }
    } else if (hintNode == head) {
        TreeNode* last = head->right;
        if (fn_004e61a0(cmp, 0, (int)&last->key[0], key)) {
            fn_004e7cd0(self, 0, (int)out, 0, (int)last, key);
            return out;
        }
    } else {
        TreeIter it;
        it.proxy = hintProxy;
        it.node = hintNode;
        if (fn_004e61a0(cmp, 0, key, (int)&hintNode->key[0])) {
            fn_004386e0(&it);
            TreeNode* prev = it.node;
            if (fn_004e61a0(cmp, 0, (int)&prev->key[0], key)) {
                if (prev->right->isnil)
                    fn_004e7cd0(self, 0, (int)out, 0, (int)prev, key);
                else
                    fn_004e7cd0(self, 0, (int)out, 1, (int)hintNode, key);
                return out;
            }
        }
        if (fn_004e61a0(cmp, 0, (int)&hintNode->key[0], key)) {
            TreeIter end;
            end.proxy = self->proxy;
            end.node = self->head;
            it.proxy = hintProxy;
            it.node = hintNode;
            fn_00438770(&it);
            TreeNode* next = it.node;
            if (fn_005ecca0(&it, 0, &end) ||
                fn_004e61a0(cmp, 0, key, (int)&next->key[0])) {
                if (hintNode->right->isnil)
                    fn_004e7cd0(self, 0, (int)out, 0, (int)hintNode, key);
                else
                    fn_004e7cd0(self, 0, (int)out, 1, (int)next, key);
                return out;
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = fn_004e8d50(self, 0, (int)&tmp, key);
    out->proxy = r->proxy;
    out->node = r->node;
    return out;
}
