// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char* lbl_80404EDC;               // HUD / game state
extern char lbl_80364C20[];              // effect / sound set name
extern char lbl_8035F6F4[], lbl_8035F700[];     // bone names
extern char lbl_8036077C[];              // prompt name
extern char lbl_80354E14[];              // bone name
void fn_8005559C(char*, int, int, float);
void fn_8010F194(void*, void*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);
void fn_80140B64(char* t, char* p);
void fn_80140BC0(char* t, char* p);
void fn_80155080(char*, const char*);
int fn_8023B99C(char*, const char*);     // bone index
void fn_8023B958(void*, const char*, unsigned char*);   // out a3=1   look up a bone index into a byte
}
struct Probe { char pad[4]; virtual void Set(void* v); };
// Start of another interaction state (s; owner at +0, state block at +0xf0), sibling of fn_80159448: hand bones
// saved (+0x168) and replaced, the block's bone pair swapped (+0x16a), anchors +0x424 / +0x568 attached, state data
// linked, prompt set, move 0x100 started, probe +0x3e0 enabled, letterbox fade ended; +0x16c, +0x18c, +0x1f8 and
// +0x1fc are cleared and the bone lbl_80354E14 looked up into +0x1bc.
extern "C" void fn_8015F0F0(char* s)
{
    fn_80155080(s + 0x110, lbl_80364C20);
    char* own = F(GP(char), s, 0);
    F(U8, s, 0x169) = F(U8, own, 0x6330);
    F(U8, s, 0x168) = F(U8, own, 0x632f);
    fn_8023B958(own, lbl_8035F6F4, (unsigned char*)(own + 0x632f));
    own = F(GP(char), s, 0);
    fn_8023B958(own, lbl_8035F700, (unsigned char*)(own + 0x6330));
    char* b = F(GP(char), s, 0xf0);
    own = F(GP(char), s, 0);
    F(U8, s, 0x16a) = F(U8, b, 0x28e0);
    F(U8, s, 0x16b) = F(U8, b, 0x28e1);
    F(U8, b, 0x28e1) = F(U8, own, 0x6330);
    F(U8, b, 0x28e0) = F(U8, own, 0x632f);
    b = F(GP(char), s, 0xf0);
    fn_80140B64(b + 0x128, b + 0x424);
    b = F(GP(char), s, 0xf0);
    fn_80140BC0(b + 0x128, b + 0x568);
    fn_8010F194(F(GP(char), s, 0), s + 8);
    fn_801150F4(F(GP(char), s, 0), lbl_8036077C, 1, 0);
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    {
        Probe* pr = F(GP(Probe), F(GP(char), s, 0), 0x3e0);
        S32 on = 1;
        pr->Set(&on);
    }
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, 0.0f);
    F(S32, s, 0x16c) = 0;
    F(S32, s, 0x18c) = 0;
    F(U8, s, 0x1bc) = (U8)fn_8023B99C(F(GP(char), s, 0), lbl_80354E14);
    F(S32, s, 0x1f8) = 0;
    F(S32, s, 0x1fc) = 0;
}
