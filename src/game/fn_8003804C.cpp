#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Quat { F32 x, y, z, w; };
extern "C" {
int fn_8003A998(char*);
int fn_8003A0A0(char*);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void* SceneMgr__FindSceneByType(int);
void fn_8003AA34(void*, Quat*, int);
}
static inline Quat Fade(char* p) {
    Quat c = F(Quat, p, 0xc8);
    c.w = F(float, p, 0xb8);
    return c;
}

// Command type 13 (screen fade) per-frame update: run the due script commands, then apply
// the colour (+0xc8) with the current alpha (+0xb8).
extern "C" int fn_8003804C(char* p, float t) {
    while (F(float, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(int, p, 0x20c)) {
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    Quat q = F(Quat, p, 0xc8);
    q.w = F(float, p, 0xb8);
    Quat c = q;
    fn_8003AA34(SceneMgr__FindSceneByType(0), &c, F(int, p, 0x130));
    return 1;
}
