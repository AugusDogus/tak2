#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5278[];             // frame time
extern F32 lbl_80405710, lbl_8040571C; // view extents
extern F32 lbl_8037EFA4[], lbl_8037EFA8[], lbl_8037EFAC[];
extern char lbl_803D6148[];
float fn_8018CF54(float);                // sqrtf
Vec3f fn_80211FB8(char* c, Vec3f* in);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)
void fn_80212554(Vec3f* v, char* c, Vec3f* cur, Vec3f* in);
void fn_8021428C(Vec3f* pos, Vec3f* target, char* tbl, int arg);
}

// Camera: virtual slot 5 (+0xc vptr) resets, the followed object (+0x10, vptr at +0x30) slot 10 gives
// its position.
struct Cam {
    char pad[0xc];
    VS5(a) virtual void Reset(int);
};
struct Tgt {
    char pad[0x30];
    VS8(a) VS2(b) virtual Vec3f* Pos();
};

// Per-frame camera follow update: track the target, pull the camera back inside the allowed
// distance, and ease the position/look-at vectors (+0x84/+0x90) over the remaining time at +0x80.
extern "C" void fn_80211AAC(char* c, int arg) {
    int mode = F(int, c, 0x78);
    if (mode) {
        fn_8021428C((Vec3f*)(c + 0x38), (Vec3f*)(c + 0x50), lbl_803D6148, arg);
        return;
    }
    float dt = lbl_803D5278[0];
    if (F(int, c, 0x5c) > 0) {
        ((Cam*)c)->Reset(0);
        F(int, c, 0x5c) = mode;
    }
    Tgt* t = F(Tgt*, c, 0x10);
    Vec3f d2;
    Vec3f e;
    Vec3f d = *t->Pos() - F(Vec3f, c, 0x44);
    d2 = d;
    d = fn_80211FB8(c, &d2);
    e = d;
    fn_80212554(&d, c, (Vec3f*)(c + 0x2c), &e);
    F(Vec3f, c, 0x2c) = d;
    Vec3f diff = F(Vec3f, c, 0x2c) - F(Vec3f, t, 0x34);
    float dist = diff.Length();
    float lim = fn_8018CF54(lbl_80405710 * lbl_80405710 + lbl_8040571C * lbl_8040571C) * lbl_8037EFA4[0];
    if (dist > lim) ((Cam*)c)->Reset(0);
    if (F(float, c, 0x80) > lbl_8037EFA8[0]) {
        float k = dt / F(float, c, 0x80);
        if (k > lbl_8037EFAC[0]) k = lbl_8037EFAC[0];
        Vec3f w1 = F(Vec3f, c, 0x38);
        w1 = w1 - F(Vec3f, c, 0x84);
        w1 *= k;
        w1 += F(Vec3f, c, 0x84);
        Vec3f w2 = e;
        w2 = w2 - F(Vec3f, c, 0x90);
        w2 *= k;
        w2 += F(Vec3f, c, 0x90);
        fn_8021428C(&w1, &w2, lbl_803D6148, arg);
        F(float, c, 0x80) = F(float, c, 0x80) - dt;
        F(Vec3f, c, 0x84) = w1;
        F(Vec3f, c, 0x90) = w2;
    } else {
        fn_8021428C((Vec3f*)(c + 0x38), &e, lbl_803D6148, arg);
    }
    F(Vec3f, c, 0x44) = *F(Tgt*, c, 0x10)->Pos();
    F(Vec3f, c, 0x50) = e;
}
