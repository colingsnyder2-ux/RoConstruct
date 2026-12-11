// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Node { Node* next; };
struct List { int pad; Node* head; };
struct Instance {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void visit(Node*, void*);
    void invoke(List* a, void* b);
};

void Instance::invoke(List* a, void* b)
{
    for (Node* node = a->head; node; node = node->next)
        visit(node, b);
}