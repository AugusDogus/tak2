#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "game/fcmp.h"
struct Entry { S32 w0; S32 frame; F32 count; };
extern "C" {
extern Entry lbl_80377EAC[], lbl_80377EB8[];    // item table, and the same table from its second entry
extern S32 lbl_80376758[];
extern GP(char) lbl_80405110[1];         // item messages (small data)
extern GP(char) lbl_80405114[2];         // the same from the second one
extern char lbl_8034CCE0[], lbl_8034CCC0[];     // sound names (previous / next)
void fn_8004FADC(char*, int slot, int item, int count, int show);
void fn_8004FD88(char*, int slot, int frame, int count, const char* msg, int rotate);
int fn_8011ABCC(char*, int, S32*);       // in a3=1 out a3=1
int fn_8011ABD4(char*, int, S32*);       // in a3=1 out a3=1
void fn_801C09A4(char*, int, float, float);     // play a sound
}
// fctiwz: truncation that saturates, NaN gives 0x80000000.
static inline S32 TruncD(double d, bool nan)
{
    if (nan)
        return (S32)0x80000000;
    if (d >= 2147483648.0)
        return 0x7fffffff;
    if (d <= -2147483648.0)
        return (S32)0x80000000;
    return (S32)d;
}
static inline U32 Direct(float f) { return (U32)TruncD(f, FcNan(f)); }
static inline U32 Shifted(float f) { return (U32)TruncD((double)f - 2147483648.0, FcNan(f)) ^ 0x80000000u; }
// The compiler's float -> unsigned conversion; the two forms differ only in where a NaN goes.
static inline U32 ToUGe(float f) { return OGe(f, 2147483648.0f) ? Shifted(f) : Direct(f); }
static inline U32 ToULt(float f) { return OLt(f, 2147483648.0f) ? Direct(f) : Shifted(f); }
// Item selection step of the player's inventory wheel (s; dir < 0 = previous). Two item rows are tried, the row in
// use first (s+0x1e0), falling over to the other when the first has nothing or reports "wrapped"; a change of the
// selection (s+0x1c8 / s+0x1cc) plays the step sound, and a selection shows its icon, message and count on the
// player's HUD slot (s+0x21c -> +0x60fc) for 5 seconds (s+0x10). Returns whether anything is selected.
extern "C" int fn_8011A8E0(char* s, int dir)
{
    PORT_TEMP0(S32, wrapped);
    wrapped = 0;
    int a, b;
    if (F(S32, s, 0x1e0) != 0) {
        a = fn_8011ABCC(s, dir, &wrapped);
        if (a != 0 && wrapped == 0) {
            b = 0;
        } else {
            F(S32, s, 0x1e0) = 0;
            b = fn_8011ABD4(s, dir, &wrapped);
            if (b != 0)
                a = 0;
        }
    } else {
        b = fn_8011ABD4(s, dir, &wrapped);
        if (b != 0 && wrapped == 0) {
            a = 0;
        } else {
            F(S32, s, 0x1e0) = 1;
            a = fn_8011ABCC(s, dir, &wrapped);
            if (a != 0)
                b = 0;
        }
    }
    if (a != F(S32, s, 0x1c8) || b != F(S32, s, 0x1cc)) {
        if (dir < 0)
            fn_801C09A4(lbl_8034CCE0, 0, 0.800000011920929f, 0.0f);
        else
            fn_801C09A4(lbl_8034CCC0, 0, 0.800000011920929f, 0.0f);
    }
    F(S32, s, 0x1cc) = b;
    F(S32, s, 0x1c8) = a;
    if (b != 0) {
        char* hud = F(GP(char), s, 0x21c);
        fn_8004FD88(hud, F(S32, hud, 0x60fc), lbl_80377EB8[b].frame, ToUGe(lbl_80377EB8[b].count), (char*)lbl_80405114[F(S32, s, 0x1cc)], 0);
        float n = F(F32, s, 0x3c);
        hud = F(GP(char), s, 0x21c);
        fn_8004FADC(hud, F(S32, hud, 0x60fc), lbl_80376758[0], ToULt(n), 1);
        F(F32, s, 0x10) = 5.0f;
    } else if (a != 0) {
        char* hud = F(GP(char), s, 0x21c);
        fn_8004FD88(hud, F(S32, hud, 0x60fc), lbl_80377EAC[a].frame, ToUGe(lbl_80377EAC[a].count), (char*)lbl_80405110[F(S32, s, 0x1c8)], 0);
        float n = F(F32, s, 0x3c);
        hud = F(GP(char), s, 0x21c);
        fn_8004FADC(hud, F(S32, hud, 0x60fc), lbl_80376758[0], ToUGe(n), 1);
        F(F32, s, 0x10) = 5.0f;
    }
    return (b != 0 || a != 0) ? 1 : 0;
}
