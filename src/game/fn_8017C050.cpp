// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=0 PPC_RET=fn_80054618=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=1 PPC_RET=fn_80054618=1,fn_80214620=0
// ppcdiff-run: --sane PPC_POKE=a1+0x1bc=1 PPC_RET=fn_80054618=1,fn_80214620=1
// ppcdiff-run: PPC_ZEROSTACK=1 PPC_FEWVALS=2 PPC_POKE=a1+0x1bc=1 PPC_RET=fn_80214620=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
unsigned fn_80054618(char*, int, int);
void fn_8010F194(void*, void*);
char* fn_8010F250(char* p);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);
int fn_80214620(void*, int);             // camera mode switch
}
// One player's camera (0xe0 bytes): current view, mode switch at +0x70, blend timer, view the blend starts from.
struct Mat3 {
    F32 m[9];
    Mat3& operator=(const Mat3& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Camera {
    char pad[0x40];
    Vec3f pos;                           // +0x40
    Mat3 rot;                            // +0x4c
    char mode[0x14];                     // +0x70
    S32 blend;                           // +0x84
    F32 blendTime, time;                 // +0x88
    S32 x90;
    Vec3f fromPos;                       // +0x94
    Mat3 fromRot;                        // +0xa0
    char xc4[0x1c];
    void SetMode(int m) {
        if (fn_80214620(mode, m)) {
            time = 0.0f;
            if (blend) {
                time = blendTime;
                fromPos = pos;
                fromRot = rot;
            }
        }
    }
};
extern "C" GP(Camera) lbl_8040572C;     // camera table, one per player
static inline Camera* PlayerCamera(int player) {
    char* c = (char*)(player * sizeof(Camera));
    c += (int)lbl_8040572C;
    return (Camera*)c;
}
struct Body {                            // rider body: turn request
    char pad[0x6ac];
    S32 turn; F32 angle, time;
    void Turn(float a, float t) { turn = 1; angle = a; time = t; }
};
struct Probe { char pad[4]; virtual void Set(S32* on); };
// Start of the vehicle-ride state (o; owner at +0): links the ride data +8, starts the ride animation and sound
// 0x6700, enables the owner's probe (+0x3e0), takes the steering gain +0x144 into +0x1b8 only with the pad option
// set. With a camera rig (+0x1bc) the player's camera switches to mode 0xf (restarting its blend from the current
// view) and the body (+0xf0) turns by -90 degrees over 0.001 s; without one the owner's +0x2d4 is cleared, the
// body turn is 0 and the owner's +0x6374 flag is set.
extern "C" void fn_8017C050(char* o)
{
    fn_8010F194(F(GP(char), o, 0), o + 8);
    fn_801150F4(F(GP(char), o, 0), "underControl", 1, 0);
    fn_801187FC(F(GP(char), o, 0), 0x6700, 1, 1, 0, 1);
    {
        Probe* pr = F(GP(Probe), F(GP(char), o, 0), 0x3e0);
        S32 on = 1;
        pr->Set(&on);
    }
    F(F32, o, 0x1b8) = fn_80054618(fn_8010F250(F(GP(char), o, 0)), 0, 0) ? F(F32, o, 0x144) : 0.0f;
    if (F(S32, o, 0x1bc) != 0) {
        PlayerCamera(F(S32, F(GP(char), o, 0), 0x60fc))->SetMode(0xf);
        F(GP(Body), o, 0xf0)->Turn(lbl_80406F88 * -90.0f, 0.001f);
    } else {
        F(F32, F(GP(char), o, 0), 0x2d4) = 0.0f;
        F(GP(Body), o, 0xf0)->Turn(0.0f, 0.001f);
        F(S32, F(GP(char), o, 0), 0x6374) = 1;
    }
}
