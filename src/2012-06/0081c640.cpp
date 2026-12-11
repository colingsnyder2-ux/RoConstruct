// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Node { virtual int v0(); virtual int kind(); int next_pad; Node* next; char payload[1]; };
struct S { char pad[0xac]; Node* head; char* f(); };
char* S::f()
{
    Node* n = head;
    while (n->kind() != 7) n = n->next;
    return n->payload + 4;
}

