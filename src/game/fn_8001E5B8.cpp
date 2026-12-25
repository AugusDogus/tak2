#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gDinkMeters;   // meters HUD
extern GP(char) gActorMgr;   // object lists
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

extern char lbl_8034685C[];   // "%s%d"
extern char gDataPath[];   // named point table
extern S32 lbl_80405F88;      // random seed
extern F32 lbl_803469EC[], lbl_803469F0[];
int sprintf(char*, const char*, ...);     // sprintf
Vec3f* NamedPoint__FindByName(void*, const char*, int);  // find named point
int Rand__RangeInt(S32*, int, int);              // random int in [lo, hi]
}

// Script (name, skipNearest): collect points name1..name10, optionally drop the one nearest
// the caller, and push a random one.
extern "C" void DinkPhoenix__FindRandomNamedPoint(char* a, void* b) {
    Vec3f r(lbl_803469EC[0], lbl_803469EC[0], lbl_803469EC[0]);
    int pad;
    int own;
    char* name = ts_PopString(a, b, &own);
    int skip = ts_PopInt(a, b) != 0;
    int n = 0;
    Vec3f pts[10];
    if (n <= 9) do {
        char buf[0x100];
        sprintf(buf, lbl_8034685C, name, n + 1);
        Vec3f* p = NamedPoint__FindByName(gDataPath, buf, 0);
        if (!p) break;
        pts[n++] = *p;
    } while (n <= 9);
    if (skip) {
        char* self = F(char*, a, 0xc8);
        float best = lbl_803469F0[0];
        int bi = -1;
        int i;
        for (i = 0; i < n; i++) {
            Vec3f d = pts[i] - F(Vec3f, self, 0x34);
            float dd = (d * d).Ref().Sum();
            if (dd < best) { best = dd; bi = i; }
        }
        for (i = bi + 1; i < n; i++) pts[i - 1] = pts[i];
        n--;
    }
    Vec3f* pr = &r;
    r = pts[Rand__RangeInt(&lbl_80405F88, 0, n - 1)];
    if (own && name) delete[] name;
    ts_PushFloat(a, b, r.x);
    ts_PushFloat(a, b, pr->y);
    ts_PushFloat(a, b, pr->z);
}
