#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
struct V3i { S32 x, y, z; };
struct Scale {
    F32 x, y, z;
};
struct Actor {
    S32 id;
    char pad4[0x34 - 4];
    V3i pos;
    char pad40[0x80 - 0x40];
    GP(char) def;
    char pad84[0x108 - 0x84];
    U32 flags;
    char pad10c[0x2c4 - 0x10c];
    Scale scale;
    char pad2d0[0x3f8 - 0x2d0];
    S32 seen[1];
};
struct Node { GP(Actor) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors {
    char pad[0x14];
    GP(Node) head;
};
struct ActRec { V3i pos; S32 key; S32 f10; V3i v14; S32 f20; S32 f24; char b28; U8 b29; char pad2a[2]; };
struct Block { S32 key; U32 flags; char pad8[0x60 - 8]; char data[1]; };
struct Header { char pad0[0x30]; S32 nsaved; S32 nblocks; char pad38[0x60 - 0x38]; S32 slot; };
struct Saver { char pad0[0x20]; GP(Header) hdr; char pad24[0x4c - 0x24]; S32 f4c; };
extern "C" {
extern GP(Actors) lbl_80405778;
extern TypeId lbl_803C5D1C[];
extern GP(char) lbl_80404EDC;
int fn_80054FD4(char*, const char*);
int fn_80073EAC(Actor*);
int fn_802A5D84(char*);
Block* fn_80073918(Saver*, int, Block*, Actor*);
ActRec* fn_800738E0(Saver*, int, ActRec*, Actor*);
void fn_8009C1A0(Actor*, int);
void fn_8020679C(Actor*, V3i*);
int fn_80072810(Saver*, Actor*);
char* fn_80072BC8(Saver*, char*, Actor*, Block*, int, int);
void fn_8023AF58(Actor*, float);
void fn_80074810(Saver*, const char*, Actor*);
}
static inline Node* Next(Node* c)
{
    Actors* a = lbl_80405778;
    if (c) return c->next;
    return a->head;
}
static inline int IsType(Actor* a, TypeId* t) { return (a->id & t->mask) == t->val; }
// Restore the actors from the save: reposition saved pickups, restore data blocks, delete actors
// that were collected.
extern "C" void fn_80072F18(Saver* o, ActRec* recs, Block* blocks)
{
    U32 saved = 0x30000000;
    int phase = fn_80054FD4(lbl_80404EDC + 0x15c, "phase");
    for (Node* c = Next(0); c; c = Next(c)) {
        Actor* x = c->obj;
        U32 k = fn_80073EAC(x);
        if (x->flags & saved) {
            switch (k) {
            case 0:
                if (fn_802A5D84(x->def)) {
                    Block* bl = fn_80073918(o, o->hdr->nblocks, blocks, x);
                    if (bl) {
                        if (!(bl->flags & 4)) {
                            fn_80072BC8(o, bl->data, x, bl, k, 0);
                            bl->flags |= 4;
                        }
                    } else if (x->seen[o->hdr->slot]) {
                        if (!(x->flags & 0x10000000)) {
                            fn_8023AF58(x, 0.0f);
                            fn_80074810(o, "- Deleting Env Actor -", x);
                        }
                    }
                } else if (!(x->flags & 0x40000000)) {
                    ActRec* r = fn_800738E0(o, o->hdr->nsaved, recs, x);
                    if (r) {
                        x->pos = r->pos;
                        fn_8009C1A0(x, r->b29);
                        r->key = -1;
                        Scale& s = x->scale;
                        if (s.x == 1.0f && s.y == 1.0f && s.z == 1.0f) {
                            U16 v = F(U16, x->def, 2);
                            fn_8020679C(x, &r->v14);
                            F(U16, x->def, 2) = v;
                        }
                    } else if (x->seen[o->hdr->slot]) {
                        if (!(x->flags & 0x10000000)) {
                            fn_8023AF58(x, 0.0f);
                            fn_80074810(o, "- Deleting Env Actor -", x);
                        }
                    }
                }
                break;
            case 1:
                if (o->f4c) break;
            case 2:
            case 3: {
                Block* bl = fn_80073918(o, o->hdr->nblocks, blocks, x);
                if (bl) {
                    int ok = 0;
                    if (k == 1) ok = 1;
                    else ok = fn_80072810(o, x);
                    if (ok) {
                        if (!(bl->flags & 4)) {
                            fn_80072BC8(o, bl->data, x, bl, k, 0);
                            bl->flags |= 4;
                        }
                    }
                } else if ((x->id & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].val && x->seen[o->hdr->slot]) {
                    if (!(x->flags & 0x10000000)) {
                        fn_8023AF58(x, 0.0f);
                        fn_80074810(o, "- Deleting Env Actor -", x);
                    }
                } else if (IsType(x, lbl_803C5D1C) && !x->seen[phase]) {
                    if (!(x->flags & 0x10000000)) {
                        fn_8023AF58(x, 0.0f);
                        fn_80074810(o, "- Deleting Env Actor -", x);
                    }
                }
                break;
            }
            }
        } else if (!(x->flags & 0x40000000)) {
            fn_8023AF58(x, 0.0f);
            fn_80074810(o, "- Deleting Env Actor -", x);
        }
    }
}
