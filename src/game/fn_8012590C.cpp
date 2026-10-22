#include "port/types.h"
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
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
void fn_80119D18(char*, F32*, F32*);     // in a2=1 a3=1 out a2=1 a3=1   stick dead zone
float fn_80119DF0(float, float);         // stick angle
float fn_80119E68(float, float);         // stick magnitude
void fn_80128EE8(char*);
float fn_8018C24C(float, float);         // atan2
float fn_8018D25C(float);                // cos
}
struct CamMode { char pad[0xc]; VS4(a) virtual int Mode(); };
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (OLe(x, 0.0f)) return -lbl_80406F68 * 0.5f;
        return lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// An angle outside +-1000 (or NaN) counts as 0; the rest is wrapped into [-pi, pi].
static inline float Wrap(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    if (!OGe(a, -lbl_80406F68)) {
        do a += lbl_80406F6C; while (OLt(a, -lbl_80406F68));
    }
    if (!OLe(a, lbl_80406F68)) {
        do a -= lbl_80406F6C; while (OGt(a, lbl_80406F68));
    }
    return a;
}
// While the player (*s) plays animation 0x901: if the stick (x, y; taken relative to the camera's heading in
// the follow modes 1, 6, 9, 0xa, 0xd, 0x14) is pushed more than half-way against the player's facing (+0x36c),
// fn_80128EE8 is called (let go / turn back).
extern "C" void fn_8012590C(char* s, float sx, float sy)
{
    PORT_TEMP0(F32, x);
    PORT_TEMP0(F32, y);
    x = sx;
    y = sy;
    char* pl = F(GP(char), s, 0);
    if (F(S16, F(GP(char), F(GP(char), pl, 0x80), 0xf0), 0xa) != 0x901) return;
    char* cm = F(GP(char), pl, 0x5bc4);
    CamMode* cur = F(GP(CamMode), cm, 0x80);
    int mode = 0;
    if (cur != 0) mode = cur->Mode();
    float yaw = 0.0f;
    if (mode == 1 || mode == 6 || mode == 9 || mode == 0xa || mode == 0x14 || mode == 0xd)
        yaw = Wrap(Atan2(-F(F32, cm, 0x64), -F(F32, cm, 0x6c)));
    fn_80119D18(F(GP(char), F(GP(char), s, 0), 0x330), &x, &y);
    float mag = fn_80119E68(x, y);
    float ang = fn_80119DF0(x, y);
    float c = fn_8018D25C((ang + yaw) - F(F32, F(GP(char), s, 0), 0x36c));
    if (!OGe(mag * c, -0.5f)) fn_80128EE8(s);
}
