#include "port/types.h"
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x14]; GP(Node) head; };
struct TypeId { S32 val; S32 mask; };
struct V3i { S32 x, y, z; };
struct ActRec { V3i pos; S32 key; S32 f10; V3i v14; S32 f20; S32 f24; char b28; unsigned char b29; char pad2a[2]; };
struct Block { S32 key; U32 flags; };
extern "C" {
extern GP(Actors) lbl_80405778;
extern TypeId lbl_803C5D1C[];
extern GP(char) lbl_80404EDC;
extern char lbl_8034F20C[];
extern char lbl_80353D64[];
int fn_80054FD4(char*, char*);
unsigned fn_80073EAC(char*);
int fn_802A5D84(int);
Block* fn_80073918(char*, int, Block*, char*);
ActRec* fn_800738E0(char*, int, ActRec*, char*);
void fn_8009C1A0(char*, int);
void fn_8020679C(char*, V3i*);
int fn_80072810(char*, char*);
char* fn_80072BC8(char*, char*, char*, Block*, int, int);
void fn_8023AF58(char*, float);
void fn_80074810(char*, char*, char*);
}
static inline Node* Next(Node* c)
{
    Actors* a = lbl_80405778;
    if (c) return c->next;
    return a->head;
}
#define TYPE_OK(id) (((id) & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].val)
static inline void Delete(char* o, char* x)
{
    fn_8023AF58(x, 0.0f);
    fn_80074810(o, lbl_80353D64, x);
}
static inline void MaybeDelete(char* o, char* x)
{
    if (!(F(unsigned, x, 0x108) & 0x10000000)) Delete(o, x);
}
static inline int Seen(char* o, char* x, int i)
{
    return ((S32*)(x + 0x3f8))[i];
}
static inline void Restore(char* o, char* x, Block* bl, unsigned k)
{
    if (!(bl->flags & 4)) {
        fn_80072BC8(o, (char*)bl + 0x60, x, bl, k, 0);
        bl->flags |= 4;
    }
}
// Restore the actors from the save: reposition saved pickups, restore data blocks, delete actors
// that were collected (owns its literals).
extern "C" void fn_80072F18(char* o, ActRec* recs, Block* blocks)
{
    int coll = fn_80054FD4(lbl_80404EDC + 0x15c, lbl_8034F20C);
    for (Node* c = Next(0); c; c = Next(c)) {
        char* x = c->obj;
        unsigned k = fn_80073EAC(x);
        if (F(unsigned, x, 0x108) & 0x30000000) {
            switch (k) {
            case 0:
                if (fn_802A5D84(F(int, x, 0x80))) {
                    Block* bl = fn_80073918(o, F(int, F(char*, o, 0x20), 0x34), blocks, x);
                    if (bl) Restore(o, x, bl, k);
                    else if (Seen(o, x, F(int, F(char*, o, 0x20), 0x60))) MaybeDelete(o, x);
                } else if (!(F(unsigned, x, 0x108) & 0x40000000)) {
                    ActRec* r = fn_800738E0(o, F(int, F(char*, o, 0x20), 0x30), recs, x);
                    if (r) {
                        F(V3i, x, 0x34) = r->pos;
                        fn_8009C1A0(x, r->b29);
                        r->key = -1;
                        F32* s = (F32*)(x + 0x2c4);
                        if (s[0] == 1.0f && s[1] == 1.0f && s[2] == 1.0f) {
                            unsigned short v = F(unsigned short, F(char*, x, 0x80), 2);
                            fn_8020679C(x, &r->v14);
                            F(unsigned short, F(char*, x, 0x80), 2) = v;
                        }
                    } else if (Seen(o, x, F(int, F(char*, o, 0x20), 0x60)))
                        MaybeDelete(o, x);
                }
                break;
            case 1:
                if (F(int, o, 0x4c)) break;
            case 2:
            case 3: {
                Block* bl = fn_80073918(o, F(int, F(char*, o, 0x20), 0x34), blocks, x);
                if (bl) {
                    int ok;
                    if (k == 1) ok = 1;
                    else ok = fn_80072810(o, x);
                    if (ok) Restore(o, x, bl, k);
                } else {
                    int id = F(int, x, 0);
                    if (TYPE_OK(id) && Seen(o, x, F(int, F(char*, o, 0x20), 0x60))) MaybeDelete(o, x);
                    else if (TYPE_OK(id) && !Seen(o, x, coll)) MaybeDelete(o, x);
                }
                break;
            }
            }
        } else if (!(F(unsigned, x, 0x108) & 0x40000000))
            Delete(o, x);
    }
}
