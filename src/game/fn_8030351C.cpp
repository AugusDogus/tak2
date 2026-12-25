// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x92000000=0x00000001,0x92000004=0x02ff0000,0x92000008=0x0000ff01,0x9200000c=0x02ff0000,0x92000010=0x00ff0000
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x9200003c=0x00000001,0x92000040=0x02ffff00,0x92000044=0x01020000,0x92000048=0x00000000,0x9200004c=0x01ff0203
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x92000000=0x00000001,0x92000004=0x02ff0000,0x92000008=0x0000ff01,0x9200000c=0x02ff0000,0x92000010=0x00ff0000
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x9200001c=0x000000ff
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
