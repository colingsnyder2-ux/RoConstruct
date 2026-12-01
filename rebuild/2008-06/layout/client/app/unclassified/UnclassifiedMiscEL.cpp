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

// INFERRED: no native header for RakNet's DataStructures::List was provided,
// so a minimal layout-compatible definition is declared here.
class CommandParserInterface;

namespace DataStructures
{
    template <class list_type>
    class List
    {
    public:
        list_type& operator[](unsigned int position) const;

    private:
        list_type* listArray;
        unsigned int list_size;
        unsigned int allocation_size;
    };

    template <class list_type>
    list_type& List<list_type>::operator[](unsigned int position) const
    {
        return listArray[position];
    }
}

// Explicit instantiation of just this member to emit the symbol.
template CommandParserInterface*& DataStructures::List<CommandParserInterface*>::operator[](unsigned int) const;

// INFERRED: minimal local declaration of G3D::Win32Window. No header was
// provided, so only the virtual destructor is declared. This gives the
// mangled name ??1Win32Window@G3D@@UAE@XZ.
namespace G3D {
class Win32Window {
public:
    virtual ~Win32Window();
};
}

// INFERRED: scalar deleting destructor. It calls the base destructor
// non-virtually, then deletes the object if bit 0 of flags is set.
extern "C" G3D::Win32Window* __fastcall fn_00483240(G3D::Win32Window* self, int unusedEdx, unsigned int flags)
{
    self->G3D::Win32Window::~Win32Window();
    if (flags & 1) {
        ::operator delete(static_cast<void*>(self));
    }
    return self;
}

// INFERRED: GL enum-to-name switch. Case values are the standard gl.h values.
// INFERRED: The disassembly is truncated after GL_TEXTURE_COORD_ARRAY_SIZE_EXT (0x8088). Cases past it, including 0x84f5, are not recovered.
// INFERRED: The default target 0x484719 is not visible. "UNKNOWN" is a guess.
// INFERRED: POINT_BIT's value is a guess. 0x0001 is taken by GL_ONE, so 0x0002 is used here.
extern "C" const char* fn_00483a00(unsigned int e)
{
    switch (e) {
    case 0x0002: return "GL_POINT_BIT";
    case 0x0008: return "GL_POLYGON_BIT";
    case 0x0010: return "GL_POLYGON_STIPPLE_BIT";
    case 0x0020: return "GL_PIXEL_MODE_BIT";
    case 0x0040: return "GL_LIGHTING_BIT";
    case 0x0080: return "GL_FOG_BIT";
    case 0x0003: return "GL_LINE_STRIP";
    case 0x0004: return "GL_TRIANGLES";
    case 0x0005: return "GL_TRIANGLE_STRIP";
    case 0x0006: return "GL_TRIANGLE_FAN";
    case 0x0007: return "GL_QUADS";
    case 0x0009: return "GL_POLYGON";
    case 0x0000: return "GL_ZERO";
    case 0x0001: return "GL_ONE";
    case 0x0100: return "GL_ACCUM";
    case 0x0101: return "GL_LOAD";
    case 0x0102: return "GL_RETURN";
    case 0x0103: return "GL_MULT";
    case 0x0104: return "GL_ADD";
    case 0x0200: return "GL_NEVER";
    case 0x0201: return "GL_LESS";
    case 0x0202: return "GL_EQUAL";
    case 0x0203: return "GL_LEQUAL";
    case 0x0204: return "GL_GREATER";
    case 0x0205: return "GL_NOTEQUAL";
    case 0x0206: return "GL_GEQUAL";
    case 0x0207: return "GL_ALWAYS";
    case 0x0300: return "GL_SRC_COLOR";
    case 0x0303: return "GL_ONE_MINUS_SRC_ALPHA";
    case 0x0302: return "GL_SRC_ALPHA";
    case 0x0301: return "GL_ONE_MINUS_SRC_COLOR";
    case 0x0400: return "GL_STENCIL_BUFFER_BIT";
    case 0x0401: return "GL_FRONT_RIGHT";
    case 0x0402: return "GL_BACK_LEFT";
    case 0x0403: return "GL_BACK_RIGHT";
    case 0x0404: return "GL_FRONT";
    case 0x0405: return "GL_BACK";
    case 0x0406: return "GL_LEFT";
    case 0x0407: return "GL_RIGHT";
    case 0x0408: return "GL_FRONT_AND_BACK";
    case 0x0500: return "GL_INVALID_ENUM";
    case 0x0501: return "GL_INVALID_VALUE";
    case 0x0502: return "GL_INVALID_OPERATION";
    case 0x0503: return "GL_STACK_OVERFLOW";
    case 0x0504: return "GL_STACK_UNDERFLOW";
    case 0x0505: return "GL_OUT_OF_MEMORY";
    case 0x0600: return "GL_2D";
    case 0x0601: return "GL_3D";
    case 0x0602: return "GL_3D_COLOR";
    case 0x0603: return "GL_3D_COLOR_TEXTURE";
    case 0x0604: return "GL_4D_COLOR_TEXTURE";
    case 0x0800: return "GL_VIEWPORT_BIT";
    case 0x0801: return "GL_EXP2";
    case 0x0901: return "GL_CCW";
    case 0x0900: return "GL_CW";
    case 0x0B00: return "GL_CURRENT_COLOR";
    case 0x0B50: return "GL_LIGHTING";
    case 0x0B01: return "GL_CURRENT_INDEX";
    case 0x0B02: return "GL_CURRENT_NORMAL";
    case 0x0B03: return "GL_CURRENT_TEXTURE_COORDS";
    case 0x0B04: return "GL_CURRENT_RASTER_COLOR";
    case 0x0B05: return "GL_CURRENT_RASTER_INDEX";
    case 0x0B06: return "GL_CURRENT_RASTER_TEXTURE_COORDS";
    case 0x0B07: return "GL_CURRENT_RASTER_POSITION";
    case 0x0B08: return "GL_CURRENT_RASTER_POSITION_VALID";
    case 0x0B09: return "GL_CURRENT_RASTER_DISTANCE";
    case 0x0B10: return "GL_POINT_SMOOTH";
    case 0x0B11: return "GL_POINT_SIZE";
    case 0x0B12: return "GL_POINT_SIZE_RANGE";
    case 0x0B13: return "GL_POINT_SIZE_GRANULARITY";
    case 0x0B20: return "GL_LINE_SMOOTH";
    case 0x0B21: return "GL_LINE_WIDTH";
    case 0x0BF2: return "GL_COLOR_LOGIC_OP";
    case 0x0B57: return "GL_COLOR_MATERIAL";
    case 0x0BE2: return "GL_BLEND";
    case 0x0BE0: return "GL_BLEND_DST";
    case 0x0BE1: return "GL_BLEND_SRC";
    case 0x0BC0: return "GL_ALPHA_TEST";
    case 0x0B71: return "GL_DEPTH_TEST";
    case 0x0BA1: return "GL_NORMALIZE";
    case 0x0B90: return "GL_STENCIL_TEST";
    case 0x0B42: return "GL_POLYGON_STIPPLE";
    case 0x0B41: return "GL_POLYGON_SMOOTH";
    case 0x0B24: return "GL_LINE_STIPPLE";
    case 0x0B44: return "GL_CULL_FACE";
    case 0x0BD0: return "GL_DITHER";
    case 0x0B60: return "GL_FOG";
    case 0x0BF1: return "GL_INDEX_LOGIC_OP";
    case 0x0C11: return "GL_SCISSOR_TEST";
    case 0x0C60: return "GL_TEXTURE_GEN_S";
    case 0x0D15: return "GL_RED_BIAS";
    case 0x0D16: return "GL_ZOOM_X";
    case 0x0D17: return "GL_ZOOM_Y";
    case 0x0D18: return "GL_GREEN_SCALE";
    case 0x0D19: return "GL_GREEN_BIAS";
    case 0x0D1A: return "GL_BLUE_SCALE";
    case 0x0D1B: return "GL_BLUE_BIAS";
    case 0x0D1C: return "GL_ALPHA_SCALE";
    case 0x0D1D: return "GL_ALPHA_BIAS";
    case 0x0D1E: return "GL_DEPTH_SCALE";
    case 0x0D1F: return "GL_DEPTH_BIAS";
    case 0x0D30: return "GL_MAX_EVAL_ORDER";
    case 0x0D31: return "GL_MAX_LIGHTS";
    case 0x0D32: return "GL_MAX_CLIP_PLANES";
    case 0x0D33: return "GL_MAX_TEXTURE_SIZE";
    case 0x0D34: return "GL_MAX_PIXEL_MAP_TABLE";
    case 0x0C63: return "GL_TEXTURE_GEN_Q";
    case 0x0C62: return "GL_TEXTURE_GEN_R";
    case 0x0C61: return "GL_TEXTURE_GEN_T";
    case 0x0D80: return "GL_AUTO_NORMAL";
    case 0x0D90: return "GL_MAP1_COLOR_4";
    case 0x0D91: return "GL_MAP1_INDEX";
    case 0x0D92: return "GL_MAP1_NORMAL";
    case 0x0D93: return "GL_MAP1_TEXTURE_COORD_1";
    case 0x0D94: return "GL_MAP1_TEXTURE_COORD_2";
    case 0x0D95: return "GL_MAP1_TEXTURE_COORD_3";
    case 0x0D96: return "GL_MAP1_TEXTURE_COORD_4";
    case 0x0D97: return "GL_MAP1_VERTEX_3";
    case 0x0D98: return "GL_MAP1_VERTEX_4";
    case 0x0DB0: return "GL_MAP2_COLOR_4";
    case 0x0DB1: return "GL_MAP2_INDEX";
    case 0x0DB2: return "GL_MAP2_NORMAL";
    case 0x0DB3: return "GL_MAP2_TEXTURE_COORD_1";
    case 0x0DB4: return "GL_MAP2_TEXTURE_COORD_2";
    case 0x0DB5: return "GL_MAP2_TEXTURE_COORD_3";
    case 0x0DB6: return "GL_MAP2_TEXTURE_COORD_4";
    case 0x0DB7: return "GL_MAP2_VERTEX_3";
    case 0x0DB8: return "GL_MAP2_VERTEX_4";
    case 0x0DE0: return "GL_TEXTURE_1D";
    case 0x0DE1: return "GL_TEXTURE_2D";
    case 0x1000: return "GL_TRANSFORM_BIT";
    case 0x1002: return "GL_TEXTURE_HEIGHT";
    case 0x1003: return "GL_TEXTURE_INTERNAL_FORMAT";
    case 0x1004: return "GL_TEXTURE_BORDER_COLOR";
    case 0x1005: return "GL_TEXTURE_BORDER";
    case 0x1100: return "GL_DONT_CARE";
    case 0x1101: return "GL_FASTEST";
    case 0x1102: return "GL_NICEST";
    case 0x1200: return "GL_AMBIENT";
    case 0x1201: return "GL_DIFFUSE";
    case 0x1202: return "GL_SPECULAR";
    case 0x1203: return "GL_POSITION";
    case 0x1204: return "GL_SPOT_DIRECTION";
    case 0x1205: return "GL_SPOT_EXPONENT";
    case 0x1206: return "GL_SPOT_CUTOFF";
    case 0x1207: return "GL_CONSTANT_ATTENUATION";
    case 0x1300: return "GL_COMPILE";
    case 0x1301: return "GL_COMPILE_AND_EXECUTE";
    case 0x1400: return "GL_BYTE";
    case 0x1401: return "GL_UNSIGNED_BYTE";
    case 0x1402: return "GL_SHORT";
    case 0x1403: return "GL_UNSIGNED_SHORT";
    case 0x1404: return "GL_INT";
    case 0x1405: return "GL_UNSIGNED_INT";
    case 0x1406: return "GL_FLOAT";
    case 0x1407: return "GL_2_BYTES";
    case 0x1408: return "GL_3_BYTES";
    case 0x1409: return "GL_4_BYTES";
    case 0x140A: return "GL_DOUBLE";
    case 0x1500: return "GL_CLEAR";
    case 0x1501: return "GL_AND";
    case 0x1502: return "GL_AND_REVERSE";
    case 0x1503: return "GL_COPY";
    case 0x1504: return "GL_AND_INVERTED";
    case 0x1505: return "GL_NOOP";
    case 0x1506: return "GL_XOR";
    case 0x1507: return "GL_OR";
    case 0x1508: return "GL_NOR";
    case 0x1509: return "GL_EQUIV";
    case 0x150A: return "GL_INVERT";
    case 0x150B: return "GL_OR_REVERSE";
    case 0x150C: return "GL_COPY_INVERTED";
    case 0x150D: return "GL_OR_INVERTED";
    case 0x150E: return "GL_NAND";
    case 0x150F: return "GL_SET";
    case 0x1600: return "GL_EMISSION";
    case 0x1601: return "GL_SHININESS";
    case 0x1602: return "GL_AMBIENT_AND_DIFFUSE";
    case 0x1603: return "GL_COLOR_INDEXES";
    case 0x1700: return "GL_MODELVIEW";
    case 0x1701: return "GL_PROJECTION";
    case 0x1702: return "GL_TEXTURE";
    case 0x1800: return "GL_COLOR";
    case 0x1801: return "GL_DEPTH";
    case 0x1802: return "GL_STENCIL";
    case 0x1900: return "GL_COLOR_INDEX";
    case 0x1901: return "GL_STENCIL_INDEX";
    case 0x1902: return "GL_DEPTH_COMPONENT";
    case 0x1903: return "GL_RED";
    case 0x1904: return "GL_GREEN";
    case 0x1905: return "GL_BLUE";
    case 0x1906: return "GL_ALPHA";
    case 0x1907: return "GL_RGB";
    case 0x1908: return "GL_RGBA";
    case 0x1909: return "GL_LUMINANCE";
    case 0x190A: return "GL_LUMINANCE_ALPHA";
    case 0x1A00: return "GL_BITMAP";
    case 0x1B00: return "GL_POINT";
    case 0x1B01: return "GL_LINE";
    case 0x1B02: return "GL_FILL";
    case 0x1C00: return "GL_RENDER";
    case 0x1C01: return "GL_FEEDBACK";
    case 0x1C02: return "GL_SELECT";
    case 0x1D00: return "GL_FLAT";
    case 0x1D01: return "GL_SMOOTH";
    case 0x1E00: return "GL_KEEP";
    case 0x1E01: return "GL_REPLACE";
    case 0x1E02: return "GL_INCR";
    case 0x1E03: return "GL_DECR";
    case 0x1F00: return "GL_VENDOR";
    case 0x1F01: return "GL_RENDERER";
    case 0x1F02: return "GL_VERSION";
    case 0x1F03: return "GL_EXTENSIONS";
    case 0x2000: return "GL_ENABLE_BIT";
    case 0x2001: return "GL_T";
    case 0x2002: return "GL_R";
    case 0x2003: return "GL_Q";
    case 0x2100: return "GL_MODULATE";
    case 0x2101: return "GL_DECAL";
    case 0x2200: return "GL_TEXTURE_ENV_MODE";
    case 0x2201: return "GL_TEXTURE_ENV_COLOR";
    case 0x2300: return "GL_TEXTURE_ENV";
    case 0x2400: return "GL_EYE_LINEAR";
    case 0x2401: return "GL_OBJECT_LINEAR";
    case 0x2402: return "GL_SPHERE_MAP";
    case 0x2500: return "GL_TEXTURE_GEN_MODE";
    case 0x2501: return "GL_OBJECT_PLANE";
    case 0x2502: return "GL_EYE_PLANE";
    case 0x2600: return "GL_NEAREST";
    case 0x2601: return "GL_LINEAR";
    case 0x2700: return "GL_NEAREST_MIPMAP_NEAREST";
    case 0x2701: return "GL_LINEAR_MIPMAP_NEAREST";
    case 0x2702: return "GL_NEAREST_MIPMAP_LINEAR";
    case 0x2703: return "GL_LINEAR_MIPMAP_LINEAR";
    case 0x2800: return "GL_TEXTURE_MAG_FILTER";
    case 0x2801: return "GL_TEXTURE_MIN_FILTER";
    case 0x2802: return "GL_TEXTURE_WRAP_S";
    case 0x2803: return "GL_TEXTURE_WRAP_T";
    case 0x2900: return "GL_CLAMP";
    case 0x2901: return "GL_REPEAT";
    case 0x2A00: return "GL_POLYGON_OFFSET_UNITS";
    case 0x2A01: return "GL_POLYGON_OFFSET_POINT";
    case 0x2A02: return "GL_POLYGON_OFFSET_LINE";
    case 0x3000: return "GL_CLIP_PLANE0";
    case 0x3001: return "GL_CLIP_PLANE1";
    case 0x3002: return "GL_CLIP_PLANE2";
    case 0x3003: return "GL_CLIP_PLANE3";
    case 0x3004: return "GL_CLIP_PLANE4";
    case 0x3005: return "GL_CLIP_PLANE5";
    case 0x4000: return "GL_LIGHT0";
    case 0x4001: return "GL_LIGHT1";
    case 0x4002: return "GL_LIGHT2";
    case 0x4003: return "GL_LIGHT3";
    case 0x4004: return "GL_LIGHT4";
    case 0x4005: return "GL_LIGHT5";
    case 0x4006: return "GL_LIGHT6";
    case 0x4007: return "GL_LIGHT7";
    case 0x8000: return "GL_HINT_BIT";
    case 0x8072: return "GL_TEXTURE_WRAP_R";
    case 0x812F: return "GL_CLAMP_TO_EDGE";
    case 0x8038: return "GL_POLYGON_OFFSET_FACTOR";
    case 0x8037: return "GL_POLYGON_OFFSET_FILL";
    case 0x8074: return "GL_VERTEX_ARRAY";
    case 0x8075: return "GL_NORMAL_ARRAY";
    case 0x8076: return "GL_COLOR_ARRAY";
    case 0x8077: return "GL_INDEX_ARRAY";
    case 0x8078: return "GL_TEXTURE_COORD_ARRAY";
    case 0x8079: return "GL_EDGE_FLAG_ARRAY";
    case 0x807A: return "GL_VERTEX_ARRAY_SIZE";
    case 0x807B: return "GL_VERTEX_ARRAY_TYPE";
    case 0x807C: return "GL_VERTEX_ARRAY_STRIDE";
    case 0x807E: return "GL_NORMAL_ARRAY_TYPE";
    case 0x807F: return "GL_NORMAL_ARRAY_STRIDE";
    case 0x8081: return "GL_COLOR_ARRAY_SIZE";
    case 0x8082: return "GL_COLOR_ARRAY_TYPE";
    case 0x8083: return "GL_COLOR_ARRAY_STRIDE";
    case 0x8085: return "GL_INDEX_ARRAY_TYPE";
    case 0x8086: return "GL_INDEX_ARRAY_STRIDE";
    case 0x807D: return "GL_VERTEX_ARRAY_COUNT_EXT";
    case 0x8080: return "GL_NORMAL_ARRAY_COUNT_EXT";
    case 0x8084: return "GL_COLOR_ARRAY_COUNT_EXT";
    case 0x8087: return "GL_INDEX_ARRAY_COUNT_EXT";
    case 0x8088: return "GL_TEXTURE_COORD_ARRAY_SIZE_EXT";
    default: return "UNKNOWN";
    }
}

// INFERRED: placeholder has a virtual destructor and no fields accessed here.
namespace boost {
class any {
public:
    class placeholder {
    public:
        virtual ~placeholder() {}
    };
};
}

// INFERRED: The compiler-generated deleting destructor cannot be named directly.
extern "C" void* __fastcall fn_0048b250(boost::any::placeholder* self, int unusedEdx, unsigned int flags)
{
    self->boost::any::placeholder::~placeholder();
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}

// INFERRED: G3D Table<MeshDirectedEdgeKey, Array<int>>::set. Node layout and
// helper roles are guessed from the disassembly; I did not compile or diff this.

extern "C" int __fastcall fn_004e7880(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e8940(void* self, int unusedEdx, int a1, int a2, int a3, int a4, int a5, int a6, int a7);
extern "C" int __fastcall fn_004d7e30(void* self, int unusedEdx);
extern "C" void* __cdecl fn_00508530(unsigned int size);
extern "C" void __fastcall fn_004e5e10(void* self, int unusedEdx, int newSize);

// INFERRED: vtable of the 16-byte Array<int> temporary
extern "C" void* g_00826c0c[];

struct ArrayInt { // INFERRED: 16-byte G3D Array<int> with vtable
    void* vtbl; int a, b, c;
};

struct Node {
    unsigned int hashCode; // INFERRED
    unsigned int key;
    ArrayInt value;
    Node* next;
};

struct EdgeTable {
    void* vtbl;
    int count;
    Node** bucket;
    unsigned int numBuckets;
};

extern "C" void __fastcall fn_004e93b0(EdgeTable* self, int unusedEdx, const unsigned int* key, const ArrayInt* value)
{
    unsigned int hash = *key;
    unsigned int b = hash % self->numBuckets;
    Node* n = self->bucket[b];

    if (n == 0) {
        void* mem = fn_00508530(0x1c);
        Node* nn = 0;
        if (mem) {
            ArrayInt tmp;
            tmp.vtbl = g_00826c0c;
            fn_004e7880(&tmp, 0, (int)value);
            nn = (Node*)fn_004e8940(mem, 0, tmp.a, 0, 0, 0, 0, 0, 0);
        }
        self->bucket[b] = nn;
        ++self->count;
        return;
    }

    bool found = false;
    int depth = 1;
    Node* p = n;
    do {
        found = (p->hashCode == hash);
        if (hash == p->hashCode && p->key == hash) {
            if (&p->value != value) {
                fn_004d7e30(&p->value, 0);
                fn_004e7880(&p->value, 0, (int)value);
            }
            return;
        }
        p = p->next;
        ++depth;
    } while (p);

    if (!found && depth > 5 && self->numBuckets < (unsigned)(self->count * 20)) {
        fn_004e5e10(self, 0, self->numBuckets * 2 + 1);
    }
    b = hash % self->numBuckets;
    void* mem = fn_00508530(0x1c);
    Node* nn = 0;
    if (mem) {
        ArrayInt tmp;
        tmp.vtbl = g_00826c0c;
        fn_004e7880(&tmp, 0, (int)value);
        nn = (Node*)fn_004e8940(mem, 0, tmp.a, hash, (int)self->bucket[b], 0, 0, 0, 0);
    }
    self->bucket[b] = nn;
    ++self->count;
}

// INFERRED: the CRT header in this toolchain does not declare this, so declare the MSVCR90 import here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: layouts reconstructed from raw offsets in the disassembly.
struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
    int data[5];       // +0xc .. +0x1f (key/value storage)
    char color;        // +0x20
    char isnil;        // +0x21
};

struct TreeIter {
    void* proxy;
    TreeNode* node;
};

struct TreeObj {
    void* proxy;       // +0
    int pad4;          // +4
    int comp;          // +8 (comparator, address passed as 'this')
    int pad0c[3];      // +0xc
    TreeNode* head;    // +0x18
    unsigned size;     // +0x1c
};

extern "C" int __fastcall fn_004e7ad0(void* self, int unusedEdx, TreeIter* ret, int addLeft, TreeNode* where, const int* val);
extern "C" int __fastcall fn_004e6170(void* self, int unusedEdx, const void* a1, const void* a2);
extern "C" TreeIter* __fastcall fn_004e8c40(void* self, int unusedEdx, TreeIter* out, const int* val);
extern "C" void __fastcall fn_004e6270(TreeIter* it);   // const_iterator::_Dec
extern "C" void __fastcall fn_004d7240(TreeIter* it);   // const_iterator::_Inc
extern "C" char __fastcall fn_005ecca0(TreeIter* self, int unusedEdx, TreeIter* other); // iterator ==

extern "C" TreeIter* __fastcall fn_004e9c50(TreeObj* self, int unusedEdx, TreeIter* ret,
                                            void* hintProxy, TreeNode* hintNode, const int* val)
{
    TreeObj* t = self;
    if (t->size == 0) {
        fn_004e7ad0(t, 0, ret, 1, t->head, val);
        return ret;
    }

    TreeNode* begin = t->head->left;
    if (!hintProxy || hintProxy != t->proxy)
        _invalid_parameter_noinfo();

    if (hintNode == begin) {
        int a = val[3];
        int b = hintNode->data[3];
        bool less;
        if (a < b)
            less = true;
        else if (a > b)
            less = false;
        else
            less = (const void*)val < (const void*)&hintNode->data[0];
        if (less) {
            fn_004e7ad0(t, 0, ret, 1, hintNode, val);
            return ret;
        }
    } else {
        TreeNode* head = t->head;
        if (!hintProxy || hintProxy != t->proxy)
            _invalid_parameter_noinfo();

        if (hintNode == head) {
            TreeNode* last = t->head->right;
            if (fn_004e6170(&t->comp, 0, &last->data[0], val) & 0xff) {
                fn_004e7ad0(t, 0, ret, 0, last, val);
                return ret;
            }
        } else {
            bool tryNext = true;
            if (fn_004e6170(&t->comp, 0, val, &hintNode->data[0]) & 0xff) {
                TreeIter it;
                it.proxy = hintProxy;
                it.node = hintNode;
                fn_004e6270(&it);
                TreeNode* prev = it.node;
                if (fn_004e6170(&t->comp, 0, &prev->data[0], val) & 0xff) {
                    if (prev->right->isnil)
                        fn_004e7ad0(t, 0, ret, 0, prev, val);
                    else
                        fn_004e7ad0(t, 0, ret, 1, hintNode, val);
                    return ret;
                }
                tryNext = true;
            }
            if (tryNext && (fn_004e6170(&t->comp, 0, &hintNode->data[0], val) & 0xff)) {
                TreeIter its[2];
                its[0].proxy = hintProxy;
                its[0].node = hintNode;
                its[1].proxy = t->proxy;
                its[1].node = t->head;
                fn_004d7240(&its[0]);
                char atEnd = fn_005ecca0(&its[0], 0, &its[1]);
                TreeNode* next = its[0].node;
                if (atEnd || (fn_004e6170(&t->comp, 0, val, &next->data[0]) & 0xff)) {
                    if (hintNode->right->isnil)
                        fn_004e7ad0(t, 0, ret, 0, hintNode, val);
                    else
                        fn_004e7ad0(t, 0, ret, 1, next, val);
                    return ret;
                }
            }
        }
    }

    TreeIter tmp;
    TreeIter* r = fn_004e8c40(t, 0, &tmp, val);
    ret->proxy = r->proxy;
    ret->node = r->node;
    return ret;
}
