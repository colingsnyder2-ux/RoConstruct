// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Replicator
{
    void g(int, int, int);
};
struct ClientReplicator : Replicator
{
    void h(int, int, int);
    void f(int, int, int);
};

void ClientReplicator::f(int a, int b, int c)
{
    h(a, b, c);
    Replicator::g(a, b, c);
}