// ppcdiff-run: --sane PPC_POKE=a1+0x18=7,a1+0x1c=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_POKE=a1+0x18=2,a1+0x1c=3 PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_POKE=a1+0x18=2,a1+0x1c=3 PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x18=2,a1+0x1c=0xa PPC_RET=fn_80214620=1
// ppcdiff-run: --sane PPC_POKE=a1+0x18=4,a1+0x1c=0xa PPC_RET=fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x18=7,a1+0x1c=0xa PPC_RET=fn_80214620=0
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_POKE=a1+0x18=2,a1+0x1c=0xa PPC_RET=fn_80214620=1
#include "port/types.h"
#include "math/vec.h"
struct Rot {
    F32 m[9];
    Rot& operator=(const Rot& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Mode { char pad[0x30]; Vec3f ofs, look; char p48[0x28]; Vec3f v70, v7c; };
struct Modes { char pad[0x14]; };
extern "C" {
int fn_80214620(Modes*, int);      // camera mode switch
Mode* fn_8021467C(Modes*, int);    // camera mode object by id
void fn_80215158(void*, float);    // set blend time
}
struct Cam {
    char pad[0x40];
    Vec3f pos; Rot rot;            // 0x40, 0x4c
    Modes modes;                   // 0x70
    S32 blend; F32 time, left;     // 0x84
    char p90[4];
    Vec3f fromPos; Rot fromRot;    // 0x94, 0xa0
    void SetMode(int id) {
        if (fn_80214620(&modes, id)) {
            left = 0.0f;
            if (blend) {
                left = time;
                fromPos = pos;
                fromRot = rot;
            }
        }
    }
};
struct Player { char pad[0x5bc4]; GP(Cam) cam; };
struct Ovr { char pad[0x10]; GP(Player) player; char p14[4]; S32 mode, back; Vec3f look, ofs; };
// Leaves a camera override: blend time 1 s, blending unless the override was mode 7, switch back.
// Returning to mode 0xa from anything but modes 4 / 7 also restores that mode's offset and look-at point.
extern "C" void fn_8010329C(Ovr* o)
{
    Cam* cam = o->player->cam;
    fn_80215158(cam, 1.0f);
    if (o->mode != 7) cam->blend = 1;
    else cam->blend = 0;
    cam->SetMode(o->back);
    if (o->back == 0xa && o->mode != 4 && o->mode != 7) {
        Mode* m = fn_8021467C(&cam->modes, 0xa);
        m->ofs = o->ofs;
        m->look = o->look;
        m->v7c = o->look;
        m->v70 = o->look;
    }
}
