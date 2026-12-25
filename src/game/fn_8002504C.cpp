#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void CActor_MarkForDeath(void*, float);

void CSimple_UpdateCollisionMask(void*);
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

// Script (group, mode): for every group member: 0 hide, 1 reset and show, 2 CActor_MarkForDeath(o, 0).
extern "C" void EnemyGroup__Activate(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int mode = ts_PopInt(a, b);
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
                CSimple_UpdateCollisionMask(o);
                ((Member*)o)->SetHidden(1);
                break;
            case 2:
                CActor_MarkForDeath(o, 0.0f);
                break;
            }
        }
    }
}
