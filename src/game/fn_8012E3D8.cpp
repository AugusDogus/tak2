// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=0,0x92105bf8=0x92200000,0x92200060=0x3f800000 PPC_RET=fn_801152A8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=0,0x92105bf8=0x92200000,0x92200060=0 PPC_RET=fn_801152A8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=0,0x92105bf8=0x92200000 PPC_RET=fn_801152A8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=0 PPC_RET=fn_801152A8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x92106324=0xff000000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=0x30
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x92106324=0x05000000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=0x17,0x80404E08=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x92106324=0x05000000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=0x17,0x80404E08=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x92106324=0x05000000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=0x16
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106374=1,0x92106324=0x05000000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char* lbl_80404F64;
extern S32 lbl_80404E08;
extern char lbl_8035FAA4[], lbl_8035FAB0[];     // prompt names
extern const float lbl_80360EF0[], lbl_80360EF4[];   // 0, 1
void fn_8004FD88(char*, int, int, int, int, int);   // HUD mode of a player view
void fn_801150F4(char*, const char*, int, int);
int fn_801152A8(char*);
void fn_80119448(char*);
void fn_8011B814(void*, int, int);
void fn_8011B9B8(void*, int, int, float);
void fn_8023BD50(char*, int, int);
}
static inline S32 Level() { return F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4); }
// Toggle of the player's (owner of s) special view (+0x6374). Off -> on needs stance 0 and meter energy
// (+0x5bf8 -> +0x60 above 0): HUD mode 3. On -> off removes both prompts, restores the controls, resets meter
// channel 5, hides the attached model part (+0x6324, unless 0xff) and returns the HUD to mode 1 in the listed
// levels (0x30, 0xd..0x16, and 0x17 while lbl_80404E08 is clear) or mode 2 elsewhere.
extern "C" void fn_8012E3D8(char* s)
{
    char* pl = F(GP(char), s, 0);
    S32 on = F(S32, pl, 0x6374);
    if (on == 0) {
        if (fn_801152A8(pl) != 0) return;
        if (F(F32, F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x60) <= lbl_80360EF0[0]) return;
        F(S32, F(GP(char), s, 0), 0x6374) = 1;
        fn_8004FD88(F(GP(char), s, 0), F(S32, F(GP(char), s, 0), 0x60fc), 3, 0, 0, 0);
    } else if (on == 1) {
        fn_801150F4(pl, lbl_8035FAA4, 0, 1);
        fn_801150F4(F(GP(char), s, 0), lbl_8035FAB0, 0, 1);
        fn_80119448(F(GP(char), s, 0));
        F(S32, F(GP(char), s, 0), 0x6374) = 0;
        fn_8011B9B8(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0, lbl_80360EF4[0]);
        fn_8011B814(F(GP(void), F(GP(char), s, 0), 0x5bf8), 5, 0);
        pl = F(GP(char), s, 0);
        if (F(U8, pl, 0x6324) != 0xff) fn_8023BD50(pl, F(U8, pl, 0x6324), 0);
        S32 lv = Level();
        if (lv == 0x30 || lv == 0xd || lv == 0xe || lv == 0x10 || lv == 0xf || lv == 0x12 ||
            lv == 0x11 || lv == 0x13 || lv == 0x14 || lv == 0x15 || lv == 0x16 ||
            (lv == 0x17 && !lbl_80404E08))
            fn_8004FD88(F(GP(char), s, 0), F(S32, F(GP(char), s, 0), 0x60fc), 1, 0, 0, 1);
        else
            fn_8004FD88(F(GP(char), s, 0), F(S32, F(GP(char), s, 0), 0x60fc), 2, 0, 0, 1);
    }
}
