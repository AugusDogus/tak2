// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=1507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=3007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=4507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=6007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=7507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=9007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=10507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=0,0x803D5270=12007
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0x92200000,0x92200000=0x92210000,0x92210000=0,0x9221017c=0x92220000,0x92220000=0,0x9222017c=0,0x92000450=1,0x803D5270=13507
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000a0=0x92100000,0x92100000=0
// ppcdiff-plain: off the node list is random memory (endless walks); the runs build a three-node list
#include "port/types.h"
#include "math/vec.h"
struct Node {
    GP(Node) child;
    char p4[0x17c - 4];
    GP(Node) next;
};
struct Model { GP(Node) root; };
extern "C" {
struct Clock { U32 ms; char p4[12]; };
extern Clock lbl_803D5270;               // time in ms
void fn_801BDBF0(Vec3f* a, Vec3f* b, int c, int d, int e);   // debug box
void fn_80229490(void* p, int v);
void fn_80239E6C(Model*, Vec3f*, Vec3f*, int);   // model bounds
void fn_80241E34(Node* n, int j, int flag);
void fn_8024F700(Node* n, int k, int flag);
}
struct Obj {
    char p0[0xa0];
    GP(Model) model;
    char pa4[0x138 - 0xa4];
    char shape[0x450 - 0x138];
    S32 showShape;
};
static inline Node* Next(Node* n)
{
    if (n->child) return n->child;
    return n->next;
}
// Debug display of an object's model (o): the collision shape is drawn when +0x450 is set, the model's
// bounds as a box, and the nodes of the model cycle every 1.5 s through: all node frames, all node
// shapes, nothing, then each node on its own (frame, then shape).
extern "C" void fn_8009F958(Obj* o)
{
    if (o->showShape) fn_80229490(o->shape, 0);
    if (!o->model) return;
    PORT_TEMP0(Vec3f, lo);
    PORT_TEMP0(Vec3f, hi);
    fn_80239E6C(o->model, &lo, &hi, 0);
    fn_801BDBF0(&lo, &hi, 0, 0, 6);
    int cnt = 0;
    for (Node* n = o->model->root; n; n = Next(n)) cnt++;
    if (cnt == 0) return;
    U32 k = (lbl_803D5270.ms / 1500) % (cnt * 2 + 3);
    if (k == 0) {
        int i = 0;
        for (Node* n = o->model->root; n; n = Next(n)) fn_80241E34(n, i++, 0);
    } else if (k == 1) {
        int i = 0;
        for (Node* n = o->model->root; n; n = Next(n)) fn_8024F700(n, i++, 0);
    } else if (k != 2) {
        k -= 3;
        if ((k & 1) == 0) {
            k >>= 1;
            int i = 0;
            for (Node* n = o->model->root; n; n = Next(n)) {
                if (k == i) {
                    fn_80241E34(n, i, 1);
                    return;
                }
                i++;
            }
        } else {
            k >>= 1;
            int i = 0;
            for (Node* n = o->model->root; n; n = Next(n)) {
                if (k == i) {
                    fn_8024F700(n, i, 1);
                    return;
                }
                i++;
            }
        }
    }
}
