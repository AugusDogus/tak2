// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=7 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=1 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=2 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=8 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=3 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=7 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=3 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=3 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=2 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=8 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=6 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=8 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.001,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=1.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=4 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=0 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=-1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=2 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.001,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=1 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0,f1=0.0,a4=0xffffffff PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=1 PPC_RET=fn_801C9E8C=0 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=1.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=9 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
// ppcdiff-run: PPC_ARGS=a2=0x92200000,f1=0.0,a4=0x12345 PPC_POKE=a1+0=0x92100000,0x80404EDC=0x92000000,0x921060fc=1,0x920000f8=5 PPC_RET=fn_801C9E8C=1 PPC_ZEROSTACK=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_803D5340[];              // message hub
extern GP(char) lbl_80404EDC;               // HUD / session (+0xf4 character of each player slot)
extern char lbl_8035D724[];              // animation name suffix
extern char lbl_8035FAF8[], lbl_8035FB00[], lbl_8035FB08[], lbl_8035FB10[], lbl_8035FB18[], lbl_8035FB20[], lbl_8035FB28[];   // per-character name formats
void fn_80115880(void*, float);          // change the player's health
void fn_801187FC(char*, int, int, int, int, int);   // start a move
int fn_8018E650(char*, const char*, ...);       // out a1=4   (sprintf)
void fn_80190CB4(char*, const char*);    // in a1=4 out a1=4   (strcat)
void fn_80190DEC(char*, const char*);    // out a1=4   (strcpy)
void fn_801C0C2C(char*, Vec3f*, int, float, float);    // sound at a position
int fn_801C9E8C(char*, char*, int, float);      // play a named animation on the rider
void fn_801CA8D4(void*, int, int, void*);       // post a message
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
}
// fctiwz: truncation that saturates; NaN gives 0x80000000.
static inline S32 Trunc(float f)
{
    if (FcNan(f))
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
// Event on the float (raft; fl -> player at +0): optional damage (health change and message 0x200db with the amount
// in hundredths), an optional named event (sound at the player, the rider animation "<name><suffix>" in its
// per-character form when the character has one, falling back to the plain one, and the effect of the same name),
// and an optional move for the player.
extern "C" void fn_80167D8C(char* fl, char* name, float damage, int move)
{
    if (Trunc(damage * 100.0f) > 0) {
        float nd = -damage;
        fn_80115880(F(GP(void), fl, 0), nd);
        fn_801CA8D4(lbl_803D5340, 0x200db, Trunc(nd * 100.0f), F(GP(void), fl, 0));
    }
    if (name != 0) {
        fn_801C0C2C(name, (Vec3f*)(F(GP(char), fl, 0) + 0x34), 0, 1.0f, 0.0f);
        int played = 0;
        PORT_TEMP0(char, plain[0x40]);
        PORT_TEMP0(char, own[0x40]);
        fn_80190DEC(plain, name);
        fn_80190CB4(plain, lbl_8035D724);
        switch (F(S32, lbl_80404EDC + 0xf4, F(S32, F(GP(char), fl, 0), 0x60fc) * 4)) {
        case 4:
            fn_8018E650(own, lbl_8035FAF8, plain);
            break;
        case 2:
            fn_8018E650(own, lbl_8035FB00, plain);
            break;
        case 8:
            fn_8018E650(own, lbl_8035FB08, plain);
            break;
        case 5:
            fn_8018E650(own, lbl_8035FB10, plain);
            break;
        case 6:
            fn_8018E650(own, lbl_8035FB18, plain);
            break;
        case 7:
            fn_8018E650(own, lbl_8035FB20, plain);
            break;
        case 3:
            fn_8018E650(own, lbl_8035FB28, plain);
            break;
        default:
            played = fn_801C9E8C(F(GP(char), fl, 0) + 0x6394, plain, 0, 1.0f);
            break;
        }
        if (played == 0) {
            if (fn_801C9E8C(F(GP(char), fl, 0) + 0x6394, own, 0, 1.0f) == 0)
                fn_801C9E8C(F(GP(char), fl, 0) + 0x6394, plain, 0, 1.0f);
        }
        fn_8028D774(name, (Vec3f*)(F(GP(char), fl, 0) + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    if (move != -1)
        fn_801187FC(F(GP(char), fl, 0), move & 0xffff, 1, 0, 0, 1);
}
