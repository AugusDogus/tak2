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
extern "C" int fn_8015ADD4(void*);
extern "C" int fn_8015ADDC(V* t, Vec2f* v, int get) {
    if (get) {
        v->x = F(float, t, 0x180);
        v->y = F(float, t, 0x184);
    }
    else {
        t->Update();
        F(float, t, 0x180) = v->x;
        F(float, t, 0x184) = v->y;
    }
    return fn_8015ADD4(t);
}
