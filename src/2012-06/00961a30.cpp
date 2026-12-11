// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Primitive;
struct Edge { char pad[0xc]; Primitive* p[2]; Primitive* getPrimitive(int i) const { return p[i]; } };
struct IStage { virtual void f0(); virtual void f1(); virtual void f2(); virtual void onEdgeAdded(Edge*); };
extern bool assertEnabled;
extern bool (*assertHook)(const char*, const char*, int);
void assertFail(bool, const char*);
#define FILE_ "C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8world\\JointStage.cpp"
#define MSG_ "edgeHasPrimitivesHere(e) file: C:\\TeamCity\\buildAgent\\work\\8348b47e373515f7\\Client\\App\\v8world\\JointStage.cpp line: 39"
struct JointStage
{
    void* vt;
    void* x;
    IStage* downstream;
    bool primHere(Edge* e, Primitive* p);
    bool edgeHasPrimitivesHere(Edge* e) { Primitive* p = e->getPrimitive(0); if (!primHere(e, p)) return false; p = e->getPrimitive(1); return primHere(e, p); }
    void onEdgeAdded(Edge* e);
};
void JointStage::onEdgeAdded(Edge* e)
{
    if (assertEnabled && !(edgeHasPrimitivesHere(e))) { if (!(assertHook && assertHook("edgeHasPrimitivesHere(e)", FILE_, 39))) assertFail(assertEnabled, MSG_); }
    downstream->onEdgeAdded(e);
}
