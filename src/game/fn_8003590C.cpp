#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8002E950(void*, int, float, float);   // particle controller init
void fn_802F8128(int, int, int, float);
void* fn_802F8F3C(int, float, float, float, float, float, int, float, float, int, int, void*);
int fn_80038530(char*);
}
struct Ctl {
    S32 kind;
    F32 a, b;
    S32 blk;
    S32 pad;
    Ctl(int k, float x, float y) { blk = 0; fn_8002E950(this, k, x, y); }
};

// Command type 8: two particle controllers (kind 5) bound to channels 0 and 1, then finish.
extern "C" int fn_8003590C(char* p) {
    F(Ctl*, p, 0x40) = new Ctl(5, 0.6667f, 0.1f);
    F(Ctl*, p, 0x44) = new Ctl(5, 2.0f, 0.1f);
    fn_802F8128(0x14, 0xf, 0, 0.0f);
    fn_802F8F3C(0, 0.5f, 0.5f, 0.0f, 0.5f, 0.0f, 0, 0.0f, 0.0f, 1, 0, F(Ctl*, p, 0x40));
    fn_802F8F3C(1, 0.5f, 0.5f, 0.0f, 0.5f, 0.0f, 0, 0.0f, 0.0f, 1, 0, F(Ctl*, p, 0x44));
    return fn_80038530(p);
}
