#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_8023AF58(void*, float);

void fn_8020B34C(void*);
}
struct RingEnt { GP(char) obj; char pad[0x14]; };
struct Ring {
    GP(RingEnt) data;
    S32 count;
    int Count() const { return count; }
    int Wrap(int k) const {
        int c = count;
        while (k < 0) k += c;
        while (k >= c) k -= c;
        return k;
    }
    RingEnt& Get(int i) const { i = Wrap(i); return data[i]; }
};
struct Group { S32 pad; Ring ring; };
extern "C" Group* fn_800B6220(int);   // find group by id
struct Member {
    char pad[0x30];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void SetHidden(int);   // +0x60
};

// Script (group, mode): for every group member: 0 hide, 1 reset and show, 2 fn_8023AF58(o, 0).
extern "C" void fn_8002504C(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int mode = fn_802AB650(a, b);
    Group* g = fn_800B6220(id);
    if (g) {
        for (int i = 0; i < g->ring.Count(); i++) {
            char* o = g->ring.Get(i).obj;
            switch (mode) {
            case 0:
                F(int, o, 0x24c) = mode;
                ((Member*)o)->SetHidden(0);
                break;
            case 1:
                F(int, o, 0x250) = 0;
                F(int, o, 0x24c) = mode;
                fn_8020B34C(o);
                ((Member*)o)->SetHidden(1);
                break;
            case 2:
                fn_8023AF58(o, 0.0f);
                break;
            }
        }
    }
}
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000 PPC_RETSEQ=fn_802AB650=1/0 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000 PPC_RETSEQ=fn_802AB650=1/1 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000 PPC_RETSEQ=fn_802AB650=1/2 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_800B6220=0x92600000 PPC_POKE=0x92600004=0x92610000,0x92600008=2,0x92610000=0x92620000,0x92610018=0x92621000 PPC_RETSEQ=fn_802AB650=1/3 PPC_VRET=0
// ppcdiff-run: PPC_RET=fn_800B6220=0 PPC_RETSEQ=fn_802AB650=1/0
