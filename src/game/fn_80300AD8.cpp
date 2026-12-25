// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=0 PPC_POKE=0x92000144=0x92100000,0x92200004=0x000000ff,0x92200008=0x02ff0300
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=1 PPC_POKE=0x92000144=0x92100000,0x92200004=0x00000001,0x92200008=0x02030400
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=2 PPC_POKE=0x92000144=0x92100000,0x92200004=0x00000001,0x92200008=0xff03ff00
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=3 PPC_POKE=0x92000144=0x92100000,0x92200004=0x000000ff,0x92200008=0xffffff00
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=3 PPC_POKE=0x92000144=0x92100000,0x92200004=0x00000007,0x92200008=0x08090a00 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=5,a3=0x92200000,a4=4 PPC_POKE=0x92000144=0x92100000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0xff,a3=0x92200000,a4=0 PPC_POKE=0x92000144=0x92100000,0x92200004=0x000000ff,0x92200008=0xffffff00
#include "port/types.h"
extern "C" {
extern const U8 lbl_80407118[4];         // quadrant masks of the four corner slots
}
// Quadtree node of a terrain patch: children, neighbours, and per quadrant the four cells that share each corner.
struct Node { U8 parent, slot, level, kids[4], side[4], corner[4][4], shared[4]; };
struct Terrain { char pad[0x144]; GP(Node) nodes; Node& At(int i) { return nodes[i]; } };
// Fills the corner table of quadrant q of node n (index `node`): b holds the neighbour whose child touches the corner, a the cell found.
extern "C" void fn_80300AD8(Terrain* t, U8 node, Node* n, U8 q)
{
    U8 i;
    U8 a[4] = { 0xff, 0xff, 0xff, 0xff };
    U8 b[4] = { 0xff, 0xff, 0xff, 0xff };
    switch (q) {
    case 0: a[0] = 0xff; a[2] = 0xff; a[3] = a[1] = node; b[2] = n->side[2]; b[0] = n->side[0]; break;
    case 1: a[1] = 0xff; a[2] = 0xff; a[3] = a[0] = node; b[2] = n->side[2]; b[1] = n->side[1]; break;
    case 2: a[0] = 0xff; a[3] = 0xff; a[2] = a[1] = node; b[3] = n->side[3]; b[0] = n->side[0]; break;
    case 3: a[1] = 0xff; a[3] = 0xff; a[2] = a[0] = node; b[3] = n->side[3]; b[1] = n->side[1]; break;
    }
    for (i = 0; i <= 3; i++) {
        if (b[i] != 0xff) a[i] = t->At(b[i]).kids[n->slot ^ lbl_80407118[i]];
    }
    n->shared[q] = 0;
    for (i = 0; i <= 3; i++) {
        if (a[i] != 0xff) {
            n->corner[q][i] = t->At(a[i]).kids[lbl_80407118[i] ^ q];
            if (n->corner[q][i] != 0xff) n->shared[q]++;
        } else {
            n->corner[q][i] = 0xff;
        }
    }
}
