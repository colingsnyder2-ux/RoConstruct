// from server: 100% by king_originala
#pragma optimize("", off)

struct Mesh {
    int* data;
    int* element(int index);
};

int* Mesh::element(int index)
{
    do {} while (0);
    do {} while (0);
    return data + index;
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
