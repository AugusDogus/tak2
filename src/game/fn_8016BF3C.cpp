#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F8C;           // radians to degrees
void fn_80050A04(int i);
void fn_8016F8F8(char*, Vec3f*);         // in a2=3
void fn_80173DE4(char*, Vec3f*, Vec3f*);   // in a2=3 a3=3
void fn_80177C6C(char*, int);
void fn_80177F34(char*, float, int);
float fn_8018CF54(float);                // sqrt
void fn_801B74A0(Vec3f*, Vec3f*, float, float);   // in a1=3 out a2=3   (direction of a heading in degrees)
void fn_801C0E70(char*);
void fn_802D2A60(void*);
void fn_802D3E3C(void*);
}
// Put the ride (s; *s = player) at a position and heading and reset its run state: the player is moved and turned,
// the lane tracker +0xa5c restarted with zeroed channels, the velocity zeroed, the frame built from the heading
// (direction of heading + 90 degrees, flattened and normalised, with up = +y), the HUD widget +0x370 refreshed,
// the sound +0x988 stopped and the player's HUD slot reset.
extern "C" void fn_8016BF3C(char* s, Vec3f* pos, float heading)
{
    char* pl = F(GP(char), s, 0);
    U32 w0 = F(U32, pos, 0), w2 = F(U32, pos, 8), w1 = F(U32, pos, 4);
    F(U32, pl, 0x34) = w0;
    F(U32, pl, 0x3c) = w2;
    F(U32, pl, 0x38) = w1;
    F(F32, F(GP(char), s, 0), 0x36c) = heading;
    F(S32, s, 0x954) = 0;
    F(S32, s, 0x95c) = 0;
    F(S32, s, 0x960) = 0;
    char* sub = s + 0xa5c;
    fn_80177C6C(sub, 0);
    fn_80177F34(sub, 0.0f, 0);
    fn_80177F34(sub, 0.0f, 1);
    fn_80177F34(sub, 0.0f, 2);
    PORT_TEMP(Vec3f, zero)(0.0f, 0.0f, 0.0f);
    fn_8016F8F8(s, &zero);
    F(S32, sub, 0x48) = 1;
    F(F32, s, 0xbec) = 0.0f;
    F(F32, s, 0xbf4) = 0.0f;
    F(F32, s, 0xbf0) = 0.0f;
    PORT_TEMP(Vec3f, org)(0.0f, 0.0f, 0.0f);
    PORT_TEMP0(Vec3f, dir);
    F(S32, s, 0x944) = 1;
    F(S32, s, 0x974) = 0;
    fn_801B74A0(&org, &dir, heading * lbl_80406F8C + 90.0f, 1.0f);
    dir.y = 0.0f;
    float inv = 1.0f / fn_8018CF54(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    PORT_TEMP0(Vec3f, fwd);
    fwd.x = dir.x * inv; fwd.y = dir.y * inv; fwd.z = dir.z * inv;
    PORT_TEMP(Vec3f, up)(0.0f, 1.0f, 0.0f);
    fn_80173DE4(s, &fwd, &up);
    F(F32, s, 0x9d4) = 0.0f;
    F(F32, s, 0x9d0) = 0.0f;
    F(S32, s, 0xa08) = 0;
    F(S32, s, 0xa3c) = 0;
    fn_802D3E3C(s + 0x370);
    fn_802D2A60(s + 0x370);
    F(F32, s, 0xa10) = 0.0f;
    fn_801C0E70(s + 0x988);
    fn_80050A04(F(S32, F(GP(char), s, 0), 0x60fc));
    F(S32, s, 0x93c) = 0;
    F(F32, s, 0xa00) = 0.0f;
    F(F32, s, 0x938) = 10.0f;
}
