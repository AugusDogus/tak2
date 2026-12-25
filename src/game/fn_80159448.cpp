// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern GP(char) lbl_80404EDC;               // HUD / game state
extern char lbl_8035F6F4[], lbl_8035F700[];     // bone names
extern char lbl_8036077C[];              // prompt name
void fn_8005559C(char*, int, int, float);
void fn_8010F194(void*, void*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
void fn_80155080(char*, const char*);
void fn_8015A844(char* p);
int fn_8023B958(void*, const char*, unsigned char*);   // out a3=1   look up a bone index into a byte
}
struct Probe { char pad[4]; virtual void Set(void* v); };
// Start of an interaction state (s; owner at +0, state block at +0xf0): loads its set (+0x110), saves the owner's
// two hand bones (+0x632f, +0x6330 -> +0x198, +0x199) and looks up the interaction bones in their place, swaps
// the block's bone pair (+0x28e0) with them (saving the old pair in +0x19a), attaches the hand anchors, links
// the state data (+8, with +0x38 -> +0x130), sets the prompt, starts move 0x100, enables the probe +0x3e0, ends
// the letterbox fade and clears +0x19c..+0x1b0 before fn_8015A844.
extern "C" void fn_80159448(char* s)
{
    fn_80155080(s + 0x110, "AnmlBoundBe");
    char* own = F(GP(char), s, 0);
    F(U8, s, 0x199) = F(U8, own, 0x6330);
    F(U8, s, 0x198) = F(U8, own, 0x632f);
    fn_8023B958(own, lbl_8035F6F4, (unsigned char*)(own + 0x632f));
    fn_8023B958(F(GP(char), s, 0), lbl_8035F700, (unsigned char*)(F(GP(char), s, 0) + 0x6330));
    char* b = F(GP(char), s, 0xf0);
    char* own2 = F(GP(char), s, 0);
    F(U8, s, 0x19a) = F(U8, b, 0x28e0);
    F(U8, s, 0x19b) = F(U8, b, 0x28e1);
    U8 left = F(U8, own2, 0x632f), right = F(U8, own2, 0x6330);
    F(U8, b, 0x28e0) = left;
    F(U8, b, 0x28e1) = right;
    fn_80140B64(F(GP(char), s, 0xf0) + 0x128, F(GP(char), s, 0xf0) + 0x34c);
    fn_80140BC0(F(GP(char), s, 0xf0) + 0x128, F(GP(char), s, 0xf0) + 0x5b8);
    char* path = s + 8;
    F(GP(char), path, 0x30) = s + 0x130;
    fn_8010F194(F(GP(char), s, 0), path);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    {
        Probe* pr = F(GP(Probe), F(GP(char), s, 0), 0x3e0);
        S32 on = 1;
        pr->Set(&on);
    }
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    F(S32, s, 0x19c) = 0;
    F(S32, s, 0x1a4) = 0;
    F(S32, s, 0x1a8) = 0;
    F(S32, s, 0x1a0) = 0;
    F(S32, s, 0x1ac) = 0;
    F(S32, s, 0x1b0) = 0;
    fn_8015A844(s);
}
