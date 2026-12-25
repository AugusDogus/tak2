#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { S32 val; S32 mask; };
struct V3i { S32 x, y, z; };
struct ActorBase { S32 id; char pad4[0x30 - 4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual int SaveSize(); virtual int Serialize(char*, int); };
struct Actor : ActorBase { V3i pos; char pad40[0x108 - 0x40]; U32 key; char pad10c[0x124 - 0x10c]; S32 f124; };
static inline int IsType(ActorBase* a, TypeId* t) { return (a->id & t->mask) == t->val; }
struct Block {
    S32 key; U32 flags; S32 total; S32 pad0c; S32 kind; S32 vals[4]; V3i pos; S32 link;
    U16 asz; U16 sz; unsigned char coll; char name[0x20]; char pad59[7]; char data[1];
    void SetPos(const V3i& p) { pos = p; }
};
extern "C" {
extern TypeId lbl_803C5D1C[];
extern GP(char) lbl_804056A0;
extern char lbl_80353CA4[];
extern char lbl_80353CC8[];
extern char lbl_80353CE0[];
extern char lbl_80353D14[];
extern char lbl_80353D3C[];
void* memset(void*, int, unsigned long);
int fn_802A5328(int, int);
int fn_80074364(char*, Actor*);
int fn_80072810(char*, Actor*);
void fn_801B77D8(char*, ...);
int fn_800883AC(char*, Actor*);
int fn_80088418(char*, int);
void fn_80088498(char*, int, char*);
int fn_80190D44(const char*, const char*);
void fn_80190DEC(char*, const char*);
void fn_801C1A48(char*, char*, ...);
int fn_8025265C(Actor*);
void fn_80252418(Actor*);
}
// Save (saving != 0) or restore one actor's data block; returns the address after its data.
extern "C" char* fn_80072BC8(char* o, char* cur, Actor* x, Block* b, int kind, int saving)
{
    if (saving) {
        memset(b->name, 0, 0x20);
        b->key = x->key;
        b->link = -1;
        b->asz = 0;
        b->sz = 0;
        for (int i = 0; i <= 3; i++) b->vals[i] = fn_802A5328(F(int, x, 0x80), i);
        b->kind = kind;
        b->total = 0;
        b->flags = 0;
        b->SetPos(x->pos);
        b->coll = fn_80074364(o, x);
        if (F(int, x, 0x18c) == 0) b->flags &= ~8;
        else b->flags |= 8;
        char* d = b->data;
        cur = d;
        if (fn_80072810(o, x)) {
            char* xname = (char*)x + 0x1b8;
            if ((x->id & lbl_803C5D1C[0].mask) == lbl_803C5D1C[0].val && (x->key & 0x10000000)) {
                fn_801B77D8(lbl_80353CA4, xname, F(int, F(char*, x, 0x80), 0x94) + 0x20, x->key);
                if (F(int, F(char*, o, 0x38), 4)) {
                    int h = fn_800883AC(F(char*, o, 0x38), x);
                    int s = fn_80088418(F(char*, o, 0x38), h);
                    b->sz = s;
                    b->asz = s + (((s ^ 0xf) + 1) & 0xf);
                    b->total += b->asz;
                    fn_80088498(F(char*, o, 0x38), h, cur);
                    fn_801B77D8(lbl_80353CC8);
                } else
                    fn_801B77D8(lbl_80353CE0);
            }
            if (IsType(x, lbl_803C5D1C)) {
                if (fn_80190D44(xname, (char*)x + 0x1d8)) fn_80190DEC(b->name, (char*)x + 0x1d8);
                b->link = F(int, x, 0x408);
            }
            if (F(int, o, 0x50) == 0) {
                b->total += x->Serialize(d + b->asz, 1);
                x->SaveSize();
            }
            fn_801C1A48(lbl_804056A0, lbl_80353D14, xname, F(char*, x, 0x80) + 0xd0, x->key);
        }
        cur = d + b->total;
    } else {
    if (fn_80072810(o, x)) {
        x->f124 = F(int, o, 0x14);
        fn_801C1A48(lbl_804056A0, lbl_80353D3C, (char*)x + 0x1b8, F(char*, x, 0x80) + 0xd0, x->key);
        x->Serialize(cur + b->asz, 0);
        if ((b->flags & 8) && fn_8025265C(x)) fn_80252418(x);
    }
    cur += b->total;
    }
    return cur;
}
// ppcdiff-run: PPC_ARGS=a6=1 PPC_POKE=0x803C5D1C=0x12340000,0x803C5D20=0xffff0000,a3+0=0x12345678,a3+0x108=0x10000000,a1+0x38=0x92600000,0x92600004=1,a1+0x50=0 PPC_RET=fn_80072810=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a6=1 PPC_POKE=0x803C5D1C=0x12340000,0x803C5D20=0xffff0000,a3+0=0x12345678,a3+0x108=0x10000000,a1+0x38=0x92600000,0x92600004=0 PPC_RET=fn_80072810=1
// ppcdiff-run: PPC_ARGS=a6=0 PPC_POKE=a4+4=8 PPC_RET=fn_80072810=1,fn_8025265C=1
