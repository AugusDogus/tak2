#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const float lbl_80406F68;         // pi
extern char lbl_803D5340[];              // message hub
extern char lbl_80364A18[], lbl_80364A28[];   // model property names
extern char lbl_8034BA74[];              // "main"
char* fn_8015C2BC(char*);                // object to pick up
void fn_80130734(void*);
void fn_80252418(char*);
void fn_8010F194(void*, void*);
float fn_8018C24C(float, float);         // atan2
float fn_8018CF54(float);                // sqrt
void fn_801187FC(char*, int, int, int, int, int);   // start player animation
void fn_8023B8C8(char*, int, int, int, int);        // play animation
int fn_802ABAD4(char*, int, char*);      // model int property
void fn_8023B958(void*, const char*, char*);         // out a3=1
void fn_801CA6EC(void*, int, void*, void*, void*);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float t = a * b;
    return t;
}
// Carry power: enter (per-frame part: fn_8015B434). Picks the object (or ends the power when there is none), takes
// it over, turns the player to face it and stands 0.6 in front of it, starts the lift animations (player 0x6500,
// object 0x300), reads the object's two carry properties and announces the pick-up.
extern "C" void fn_8015AF5C(char* s)
{
    char* c = fn_8015C2BC(F(GP(char), s, 0));
    F(GP(char), s, 0x120) = c;
    if (c == 0) {
        fn_80130734(F(GP(char), s, 0xf0));
        return;
    }
    fn_80252418(c);
    char* m = F(GP(char), F(GP(char), s, 0x120), 0x80);
    F(U8, m, 1) = F(U8, m, 1) | 0x80;
    m = F(GP(char), F(GP(char), s, 0x120), 0x80);
    F(U32, m, 0x104) = F(U32, m, 0x104) & ~1u;
    c = F(GP(char), s, 0x120);
    F(U32, c, 0x10c) = F(U32, c, 0x10c) | 0x10000u;
    fn_8010F194(F(GP(char), s, 0), s + 8);
    F(S32, F(GP(char), s, 0xf0), 0x27f4) = 5;
    F(S32, F(GP(char), s, 0xf0), 0x27e4) = 4;
    c = F(GP(char), s, 0x120);
    char* own = F(GP(char), s, 0);
    float dx = F(F32, c, 0x34) - F(F32, own, 0x34);
    float dz = F(F32, c, 0x3c) - F(F32, own, 0x3c);
    float yaw;
    if (dz == 0.0f) {
        if (dx == 0.0f)
            yaw = 0.0f;
        else if (OLe(dx, 0.0f))
            yaw = -lbl_80406F68 * 0.5f;
        else
            yaw = lbl_80406F68 * 0.5f;
    } else
        yaw = fn_8018C24C(dx, dz);
    F(F32, F(GP(char), s, 0), 0x36c) = yaw;
    float dy = 0.0f;
    float len = fn_8018CF54(Mulf(dx, dx) + 0.0f + Mulf(dz, dz));
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        dx = Mulf(dx, inv);
        dz = Mulf(dz, inv);
        dy = Mulf(dy, inv);
    }
    dx = Mulf(dx, 0.6f);
    dy = Mulf(dy, 0.6f);
    dz = Mulf(dz, 0.6f);
    c = F(GP(char), s, 0x120);
    float px = F(F32, c, 0x34) - dx, pz = F(F32, c, 0x3c) - dz, py = F(F32, c, 0x38) - dy;
    own = F(GP(char), s, 0);
    F(F32, own, 0x34) = px;
    F(F32, own, 0x38) = py;
    F(F32, own, 0x3c) = pz;
    own = F(GP(char), s, 0);
    F(F32, own, 0x64) = 0.0f;
    F(F32, own, 0x6c) = 0.0f;
    F(F32, own, 0x68) = 0.0f;
    own = F(GP(char), s, 0);
    F(F32, own, 0x70) = 0.0f;
    F(F32, own, 0x78) = 0.0f;
    F(F32, own, 0x74) = 0.0f;
    fn_801187FC(F(GP(char), s, 0), 0x6500, 0, 0, 0, 1);
    fn_8023B8C8(F(GP(char), s, 0x120), 0x300, 0, 0, 0);
    F(S32, s, 0x124) = fn_802ABAD4(F(GP(char), F(GP(char), s, 0x120), 0x80), 3, lbl_80364A18) != 0 ? 1 : 0;
    fn_8023B958(F(GP(char), s, 0x120), lbl_8034BA74, s + 0x12c);
    F(F32, s, 0x4cc) = 2.0f;
    F(F32, s, 0x4d0) = 1.5f;
    F(S32, s, 0x128) = fn_802ABAD4(F(GP(char), F(GP(char), s, 0x120), 0x80), 3, lbl_80364A28) != 0 ? 1 : 0;
    F(S32, s, 0x130) = 0;
    c = F(GP(char), s, 0x120);
    fn_801CA6EC(lbl_803D5340, 0x200de, 0, F(GP(char), s, 0), c ? c + 0x194 : 0);
    fn_801CA6EC(lbl_803D5340, 0x800fb, 0, 0, 0);
    char* p = F(GP(char), s, 0xf0);
    fn_80140B64(p + 0x128, p + 0x19c);
    p = F(GP(char), s, 0xf0);
    fn_80140BC0(p + 0x128, p + 0x568);
}
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0,fn_802ABAD4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0,fn_802ABAD4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000,fn_802ABAD4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000,fn_802ABAD4=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000 PPC_POKE=a1+0=0x92610000,0x92600034=0x3f800000,0x92610034=0x3f800000,0x9260003c=0x40000000,0x9261003c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000 PPC_POKE=a1+0=0x92610000,0x92600034=0x40400000,0x92610034=0x3f800000,0x9260003c=0x40000000,0x9261003c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_8015C2BC=0x92600000 PPC_POKE=a1+0=0x92610000,0x92600034=0xc0400000,0x92610034=0x3f800000,0x9260003c=0x40000000,0x9261003c=0x40000000
