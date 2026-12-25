#include "port/types.h"
#include "math/vec.h"
struct Node {   // 31 bytes; 0xff = none
    U8 parent, slot, f2;
    U8 kid[4];
    U8 f7[4];
    U8 nbr[4][4];
    U8 f1b[4];
    int Kid(int i) const { return kid[i]; }
    int Nbr(int i, int j) const { return nbr[i][j]; }
};
struct Patch { Vec3f p[8]; Vec3f n[8]; };
struct Mesh {
    char p0[0x144];
    GP(Node) nodes;
    char p148[0x14];
    GP(Patch) patches;
    Patch* GetPatch(int i) { return &patches[i]; }
};
static inline int Opposite(int j) { return j ^ 1; }
// Water mesh hierarchy pass: recurses into each child, then for every neighbour patch of child slot i adds the
// neighbour's vector on the opposite side to the child's vector and copies the sum back.
extern "C" void fn_8030351C(Mesh* o, int idx)
{
    Node* e = &o->nodes[idx];
    for (int i = 0; i < 4; i++) {
        if (e->kid[i] != 0xff) {
            fn_8030351C(o, e->kid[i]);
            for (int j = 0; j < 4; j++) {
                int b = e->Nbr(i, j);
                if (b != 0xff) {
                    Patch* pn = o->GetPatch(b);
                    Patch* pk = o->GetPatch(e->Kid(i));
                    pk->n[j] += pn->n[Opposite(j)];
                    pn->n[Opposite(j)] = pk->n[j];
                }
            }
        }
    }
}
