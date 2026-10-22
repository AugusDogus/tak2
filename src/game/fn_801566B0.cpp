// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_POKE=0x80406F70=0xbf800000
// ppcdiff-run: --sane PPC_POKE=0x80406F70=0x3f800000
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F70;                 // pi / 2
extern char lbl_8036443C[];              // effect name
extern char lbl_80364428[], lbl_8036077C[], lbl_8035BB80[];   // prompt / animation names
unsigned fn_80054618(char*, int, int);
void fn_8010F194(void*, void*);
char* fn_8010F250(char* p);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
}
struct Probe { char pad[4]; virtual void Set(void* v); virtual void Get(void* out); };
// Start of a glide-like player state (s; owner at +0, state block at +0xf0): attaches the effect lbl_8036443C to
// the owner (+0x134), clears prompt lbl_80364428, zeroes +0x128, samples the pad option (+0x12c), derives the
// starting rate +0x124 from the owner's probe +0x3fc (interpolating +0x14c .. +0x144), links the state data,
// sets the two prompts, starts move 0x100, enables the owner's probe +0x3e0 and resets the block's turn
// (+0x6b8 = 1, +0x6bc = 0 clamped to +-lbl_80406F70, +0x6c0 = 0) and +0x130.
extern "C" void fn_801566B0(char* s)
{
    char* own = F(GP(char), s, 0);
    F(GP(void), s, 0x134) = fn_80293088(lbl_8036443C, (Vec3f*)(own + 0x34), own + 0x64, 0, 0, 0, 0, 0, -1);
    fn_801150F4(F(GP(char), s, 0), lbl_80364428, 0, 0);
    F(F32, s, 0x128) = 0.0f;
    F(U32, s, 0x12c) = fn_80054618(fn_8010F250(F(GP(char), s, 0)), 0, 0);
    PORT_TEMP0(F32, v);
    F(GP(Probe), F(GP(char), s, 0), 0x3fc)->Get(&v);
    F(F32, s, 0x124) = v * (F(F32, s, 0x144) - F(F32, s, 0x14c)) + F(F32, s, 0x14c);
    fn_8010F194(F(GP(char), s, 0), s + 8);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801150F4(F(GP(char), s, 0), lbl_8035BB80, 0, 0);
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    {
        Probe* pr = F(GP(Probe), F(GP(char), s, 0), 0x3e0);
        S32 on = 1;
        pr->Set(&on);
    }
    float lim = lbl_80406F70;
    char* b = F(GP(char), s, 0xf0);
    F(S32, b, 0x6b8) = 1;
    float x = 0.0f;
    if (!OGe(x, -lim)) F(F32, b, 0x6bc) = -lim;
    else if (!OLe(x, lim)) F(F32, b, 0x6bc) = lim;
    else F(F32, b, 0x6bc) = x;
    F(F32, b, 0x6c0) = 0.0f;
    F(S32, s, 0x130) = 0;
}
