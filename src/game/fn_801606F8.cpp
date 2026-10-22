#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct V {
    char pad[0x4];
    virtual void Update_pad0();
    virtual void Update_pad1();
    virtual void Update_pad2();
    virtual void Update_pad3();
    virtual void Update_pad4();
    virtual void Update();
};
extern "C" int fn_801606F0(void*);
extern "C" int fn_801606F8(V* t, Vec2f* v, int get) {
    if (get) {
        v->x = F(float, t, 0x160);
        v->y = F(float, t, 0x164);
    }
    else {
        t->Update();
        F(float, t, 0x160) = v->x;
        F(float, t, 0x164) = v->y;
    }
    return fn_801606F0(t);
}
