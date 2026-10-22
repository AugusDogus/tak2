// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0 PPC_RET=fn_80054618=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=1 PPC_RET=fn_80054618=1,fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=1 PPC_RET=fn_80054618=1,fn_80214620=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_POKE=a1+0x1bc=1 PPC_RET=fn_80214620=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8036077C[];              // animation name
extern F32 lbl_80406F88;                 // degrees -> radians
extern char* lbl_8040572C;               // camera table (0xe0 bytes per player)
unsigned fn_80054618(char*, int, int);
void fn_8010F194(void*, void*);
char* fn_8010F250(char* p);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);
int fn_80214620(void*, int);             // camera mode switch
}
struct Probe { char pad[4]; virtual void Set(S32* on); };
// Start of the vehicle-ride state (o; owner at +0): links the ride data +8, starts the ride animation and sound
// 0x6700, enables the owner's probe (+0x3e0), takes the steering gain +0x144 into +0x1b8 only with the pad option
// set. With a camera rig (+0x1bc) the player's camera switches to mode 0xf (restarting its blend from the current
// view) and the body (+0xf0) turns by -90 degrees over 0.001 s; without one the owner's +0x2d4 is cleared, the
// body turn is 0 and the owner's +0x6374 flag is set.
extern "C" void fn_8017C050(char* o)
{
    fn_8010F194(F(GP(char), o, 0), o + 8);
    fn_801150F4(F(GP(char), o, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), o, 0), 0x6700, 1, 1, 0, 1);
    {
        Probe* pr = F(GP(Probe), F(GP(char), o, 0), 0x3e0);
        S32 on = 1;
        pr->Set(&on);
    }
    float gain;
    if (fn_80054618(fn_8010F250(F(GP(char), o, 0)), 0, 0) != 0) gain = F(F32, o, 0x144);
    else gain = 0.0f;
    F(F32, o, 0x1b8) = gain;
    if (F(S32, o, 0x1bc) != 0) {
        char* cam = lbl_8040572C + F(S32, F(GP(char), o, 0), 0x60fc) * 0xe0;
        if (fn_80214620(cam + 0x70, 0xf) != 0) {
            F(F32, cam, 0x8c) = 0.0f;
            if (F(S32, cam, 0x84) != 0) {
                F(F32, cam, 0x8c) = F(F32, cam, 0x88);
                F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
                for (int i = 0; i < 9; i++) F(F32, cam, 0xa0 + i * 4) = F(F32, cam, 0x4c + i * 4);
            }
        }
        char* body = F(GP(char), o, 0xf0);
        F(S32, body, 0x6ac) = 1;
        F(F32, body, 0x6b4) = 0.001f;
        F(F32, body, 0x6b0) = lbl_80406F88 * -90.0f;
    } else {
        F(F32, F(GP(char), o, 0), 0x2d4) = 0.0f;
        char* body = F(GP(char), o, 0xf0);
        F(F32, body, 0x6b4) = 0.001f;
        F(F32, body, 0x6b0) = 0.0f;
        F(S32, body, 0x6ac) = 1;
        F(S32, F(GP(char), o, 0), 0x6374) = 1;
    }
}
