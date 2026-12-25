// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000900
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=6
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=9
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=10
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=20
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=13
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000,0x92400064=0,0x9240006c=0 PPC_VRET=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000,0x92400064=0x3f800000,0x9240006c=0 PPC_VRET=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000,0x92400064=0xbf800000,0x9240006c=0 PPC_VRET=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=1 PPC_RETF=fn_80119E68=1.0,fn_80119DF0=0.0,fn_8018C24C=3.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=1 PPC_RETF=fn_8018C24C=2000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=1 PPC_RETF=fn_8018C24C=10.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=1 PPC_RETF=fn_8018C24C=-10.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92100080=0x92200000,0x922000f0=0x92300000,0x92300008=0x00000901,0x92105bc4=0x92400000,0x92400080=0x92500000 PPC_VRET=1 PPC_CMPVALS=1
// ppcdiff: vfill=0 vstk=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;           // pi
extern F32 lbl_80406F6C;           // 2 pi
void fn_80119D18(void*, F32*, F32*);     // in a2=1 a3=1 out a2=1 a3=1   stick dead zone
float fn_80119DF0(float, float);         // stick angle
float fn_80119E68(float, float);         // stick magnitude
float fn_8018C24C(float, float);         // atan2
float fn_8018D25C(float);                // cos
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
struct CamMode { char pad[0xc]; VS4(a) virtual int Id(); };
struct Camera {
    char p0[0x64];
    Vec3f dir;
    char p70[0x10];
    GP(CamMode) mode;
    int Mode() { int id; if (!mode) id = 0; else id = mode->Id(); return id; }
};
struct Anim { char p0[0xa]; S16 id; };
struct Model { char p0[0xf0]; GP(Anim) anim; };
struct Player {
    char p0[0x80];
    GP(Model) model;
    char p84[0x330 - 0x84];
    GP(char) pad;
    char p334[0x36c - 0x334];
    F32 yaw;
    char p370[0x5bc4 - 0x370];
    GP(Camera) cam;
};
struct State { GP(Player) pl; };
extern "C" void fn_80128EE8(State*);
// While the player plays animation 0x901: if the stick (x, y; taken relative to the camera's heading in
// the follow modes 1, 6, 9, 0xa, 0xd, 0x14) is pushed more than half-way against the player's facing,
// fn_80128EE8 is called (let go / turn back).
extern "C" void fn_8012590C(State* s, float sx, float sy)
{
    PORT_TEMP0(F32, x);
    PORT_TEMP0(F32, y);
    x = sx;
    y = sy;
    if (s->pl->model->anim->id != 0x901) return;
    Camera* cam = s->pl->cam;
    int mode = cam->Mode();
    float yaw;
    if (mode == 1 || mode == 6 || mode == 9 || mode == 0xa || mode == 0x14 || mode == 0xd)
        yaw = WrapPi(Atan2(-cam->dir.x, -cam->dir.z));
    else
        yaw = 0.0f;
    fn_80119D18(s->pl->pad, &x, &y);
    float mag = fn_80119E68(x, y);
    float c = mag * fn_8018D25C(fn_80119DF0(x, y) + yaw - s->pl->yaw);
    if (c < -0.5f) fn_80128EE8(s);
}
