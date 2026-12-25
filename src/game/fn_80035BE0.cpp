#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Quat { F32 x, y, z, w; };
extern "C" {
extern const F32 lbl_8034BAFC[];     // 0.0
void* SceneMgr__FindSceneByType(int);
void fn_8029D2B0(void*, void*, void*);
int fn_8003A498(char*);
int fn_80038374(char*, int, int, int); // read next token of the given kind
int fn_80038530(char*);
}

// Command type 13: register the stored range, optional value (unused) and flags, then finish.
extern "C" int fn_80035BE0(char* p) {
    fn_8029D2B0(SceneMgr__FindSceneByType(0), p + 0x11c, p + 0x12c);
    fn_8003A498(p);
    Quat q = F(Quat, p, 0xc8);
    q.w = lbl_8034BAFC[0];
    if (fn_80038374(p, 0x33, -1, -1)) q.w = F(float, p, 0x1a4);
    if (fn_80038374(p, 0x23, -1, -1)) F(unsigned, p, 0x130) |= F(unsigned, p, 0x1a0);
    return fn_80038530(p);
}
