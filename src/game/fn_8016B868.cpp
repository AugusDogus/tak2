// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_804056A0;               // tunables
extern char lbl_8034EB7C[];              // "snow"
extern char lbl_803657C0[], lbl_803657D8[], lbl_803657EC[], lbl_80365808[], lbl_80365814[], lbl_80365828[], lbl_8036583C[];   // tunable names
void fn_80068070(void*, char*, char*);   // out a2=4   tunables file path of a section
void fn_8016BA98(void*);
void fn_801C1D78(void*, char*);
void fn_801C211C(void*, char*, char*);
void fn_801C239C(void*, char*);
void fn_801C26E8(void*, char*, char*, void*, int, int, int, int);            // int tunable
void fn_801C2AE0(void*, char*, char*, F32*, int, int, int, int, float);      // float tunable
}
struct Ride { char pad[4]; VS8(a) VS8(b) VS8(c) VS5(d) virtual void Setup(); };
// Initialise the snowboard ride state (s): the "snow" tunables are loaded from their file and seven values
// registered with their defaults (turbo speed multiplier 0.2, adrenaline maximum 20000 and drain 0.2, drift speed
// 2.5, feather multipliers 8000 / 16000 / 32000); then the state's setup virtual and reset run and the state-machine
// slots at s+8 are pointed at the state objects.
extern "C" void fn_8016B868(char* s)
{
    char path[0x80];
    fn_80068070(lbl_80404F64, path, lbl_8034EB7C);
    fn_801C1D78(lbl_804056A0, lbl_8034EB7C);
    fn_801C211C(lbl_804056A0, lbl_8034EB7C, path);
    F(F32, s, 0xa50) = 0.2f;
    fn_801C2AE0(lbl_804056A0, lbl_8034EB7C, lbl_803657C0, (F32*)(s + 0xa50), 0, 0, -1, 0, 1.0f);
    F(S32, s, 0xa30) = 20000;
    fn_801C26E8(lbl_804056A0, lbl_8034EB7C, lbl_803657D8, s + 0xa30, 0, 0, -1, 0);
    F(F32, s, 0xa34) = 0.2f;
    fn_801C2AE0(lbl_804056A0, lbl_8034EB7C, lbl_803657EC, (F32*)(s + 0xa34), 0, 0, -1, 0, 1.0f);
    F(F32, s, 0xa38) = 2.5f;
    fn_801C2AE0(lbl_804056A0, lbl_8034EB7C, lbl_80365808, (F32*)(s + 0xa38), 0, 0, -1, 0, 1.0f);
    F(S32, s, 0xa40) = 8000;
    fn_801C26E8(lbl_804056A0, lbl_8034EB7C, lbl_80365814, s + 0xa40, 0, 0, -1, 0);
    F(S32, s, 0xa44) = 16000;
    fn_801C26E8(lbl_804056A0, lbl_8034EB7C, lbl_80365828, s + 0xa44, 0, 0, -1, 0);
    F(S32, s, 0xa48) = 32000;
    fn_801C26E8(lbl_804056A0, lbl_8034EB7C, lbl_8036583C, s + 0xa48, 0, 0, -1, 0);
    fn_801C239C(lbl_804056A0, lbl_8034EB7C);
    fn_801C1D78(lbl_804056A0, lbl_8034EB7C);
    ((Ride*)s)->Setup();
    fn_8016BA98(s);
    char* c = s + 8;
    F(GP(char), c, 0xe4) = s + 0xf0;
    F(GP(char), c, 0x34) = s + 0x100;
    F(GP(char), c, 0x30) = s + 0x100;
    F(GP(char), s, 8) = s + 0x110;
    F(GP(char), c, 0x7c) = s + 0x130;
    F(GP(char), c, 4) = s + 0x110;
    F(GP(char), c, 0x78) = s + 0x120;
}
