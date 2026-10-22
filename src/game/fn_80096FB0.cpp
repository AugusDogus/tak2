#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0x40000000,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0xbf800000,0x92000008=0,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0,0x92000008=0,0x92000034=0,0x9200003c=0
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0,0x92000034=0,0x9200003c=0,0x80406F68=0x457a0000
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0x3f800000,0x92000008=0xbf800000,0x92000034=0,0x9200003c=0,0x80406F68=0x3f000000
// ppcdiff-run: --sane PPC_RET=fn_802AB650=0x92000000 PPC_POKE=0x92000000=0xbf800000,0x92000008=0xbf800000,0x92000034=0,0x9200003c=0,0x80406F68=0x3f000000
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
void fn_8010F474(char*, Vec3f*, float);  // in a2=3   move the player to a point over a time
float fn_8018C24C(float, float);         // atan2f
void* fn_802AB650(void*, void*);         // pop an object argument
float fn_802AB6B8(void*, void*);         // pop a float argument
}
// Script command "walk to": pops the player, a time and a target object; turns the player (+0x36c) to face the
// target (heading from the x / z difference, 0 when out of range, wrapped to -pi..pi) and moves it to the
// target's position over the time.
extern "C" void fn_80096FB0(void* vm, void* ctx)
{
    char* pl = (char*)fn_802AB650(vm, ctx);
    float t = fn_802AB6B8(vm, ctx);
    char* tgt = (char*)fn_802AB650(vm, ctx);
    Vec3f p = F(Vec3f, pl, 0x34);
    float dx = F(F32, tgt, 0) - p.x;
    float dz = F(F32, tgt, 8) - p.z;
    float yaw;
    if (dz == 0.0f) {
        if (dx == 0.0f) yaw = 0.0f;
        else if (!OLe(dx, 0.0f)) yaw = lbl_80406F68 * 0.5f;
        else yaw = -lbl_80406F68 * 0.5f;
    } else {
        yaw = fn_8018C24C(dx, dz);
    }
    if (OGt(yaw, 1000.0f) || !OGe(yaw, -1000.0f)) yaw = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(yaw, -pi)) {
        do yaw += lbl_80406F6C; while (OLt(yaw, -pi));
    }
    if (!OLe(yaw, pi)) {
        do yaw -= lbl_80406F6C; while (OGt(yaw, pi));
    }
    F(F32, pl, 0x36c) = yaw;
    fn_8010F474(pl, (Vec3f*)tgt, t);
}
