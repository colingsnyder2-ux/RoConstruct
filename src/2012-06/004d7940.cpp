// from server: 74% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD 
struct V3 { float x,y,z; V3& operator=(const V3& o){ x=o.x; y=o.y; z=o.z; return *this; } };
V3* f(V3* first, V3* last, V3* dest) { while (first != last) { *dest++ = *first++; } return dest; }

