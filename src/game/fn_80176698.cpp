#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_RET=fn_802AF10C=1,fn_801C0D14=0
// ppcdiff-run: PPC_RET=fn_802AF10C=0,fn_801C0D14=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106340=0
// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80406F88;           // degrees to radians
extern GP(char) lbl_80405120;
extern char lbl_803E0370[];
extern char lbl_803A367C[];              // lane table
extern char lbl_80365A8C[];              // node name
extern char lbl_80365CC4[];              // resource name
extern char lbl_80365CD0[], lbl_80365CDC[];     // sound names
extern char lbl_8035BB80[];              // input name
void fn_8010F194(void*, void*);
void fn_801150F4(char*, const char*, int, int);
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80177BD4(void*);
void fn_80177C6C(char*, int);
void fn_801782D8(char*, char*);
void fn_801C0974(const char*, char*);    // start a looping sound into a handle
int fn_801C0D14(S32);                    // sound handle is playing
void fn_801C0E70(char*);
S32 fn_801CE3A8(void*, const char*, int);
void fn_8023BD50(char*, int, int);
void fn_80293654(char*);
int fn_802AF10C(void* tbl, GP(char)* out, char* name);   // out a2=1
void fn_802F3C6C(char*);
}
struct Ride { char pad[4]; VS8(a) VS8(b) VS8(c) VS7(d) virtual void Setup(); };
// Enter the ride state (s; *s = player): counters and blend values cleared, the engine sound stopped, +0x970 set
// when the model has the named node, lean limit 60 degrees, the lane tracker +0xa5c restarted (with the start
// values +0xa40..+0xa48), the player's effect +0x6340 stopped, a resource looked up (+0x958), the two loop sounds
// started if silent, the input consumed, the component hooked up, the setup virtual run, move 0x101 started, the
// tracker given the lane table lbl_803A367C (speed 1) and the player's node +0x6324 hidden.
extern "C" void fn_80176698(char* s)
{
    PORT_TEMP0(GP(char), node);
    F(S32, s, 0x944) = 0;
    F(S32, s, 0x95c) = 0;
    F(S32, s, 0x954) = 0;
    fn_802F3C6C(lbl_803E0370);
    F(S32, s, 0xa14) = 0;
    for (int i = 0; i < 5; i++) F(F32, s, 0xa18 + i * 4) = 0.0f;
    fn_801C0E70(s + 0x994);
    F(S32, s, 0x970) = 0;
    if (fn_802AF10C(F(GP(void), F(GP(char), F(GP(char), s, 0), 0x80), 0xc), &node, lbl_80365A8C) != 0)
        F(S32, s, 0x970) = 1;
    F(F32, s, 0xa58) = 0.0f;
    F(F32, s, 0xa54) = lbl_80406F88 * 60.0f;
    F(F32, s, 0x9e4) = 0.25f;
    F(F32, s, 0x9e8) = 20.0f;
    char* sub = s + 0xa5c;
    fn_80177C6C(sub, 0);
    F(S32, sub, 0x48) = 1;
    U32 w0 = F(U32, s, 0xa40), w1 = F(U32, s, 0xa44), w2 = F(U32, s, 0xa48);
    F(U32, sub, 0x50) = w0;
    F(U32, sub, 0x54) = w1;
    F(U32, sub, 0x58) = w2;
    F(F32, s, 0xa0c) = 0.0f;
    if (F(GP(char), F(GP(char), s, 0), 0x6340) != 0) fn_80293654(F(GP(char), F(GP(char), s, 0), 0x6340));
    F(S32, s, 0x958) = fn_801CE3A8(lbl_80405120, lbl_80365CC4, -1);
    if (fn_801C0D14(F(S32, s, 0x98c)) == 0) fn_801C0974(lbl_80365CD0, s + 0x98c);
    if (fn_801C0D14(F(S32, s, 0x990)) == 0) fn_801C0974(lbl_80365CDC, s + 0x990);
    fn_801150F4(F(GP(char), s, 0), lbl_8035BB80, 0, 0);
    fn_8010F194(F(GP(void), s, 0), s + 8);
    ((Ride*)s)->Setup();
    fn_801187FC(F(GP(char), s, 0), 0x101, 1, 1, 0, 1);
    F(S32, s, 0x96c) = 1;
    F(S32, F(GP(char), s, 0), 0x364) = 1;
    fn_80177BD4(sub);
    F(F32, sub, 0x28) = 1.0f;
    fn_801782D8(sub, lbl_803A367C);
    F(GP(char), s, 0xbdc) = lbl_803A367C;
    fn_8023BD50(F(GP(char), s, 0), F(U8, F(GP(char), s, 0), 0x6324), 0);
}
