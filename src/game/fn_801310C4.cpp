#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x9210636c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x9210636c=2 PPC_RET=fn_8013D230=0xf
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x9210636c=1 PPC_RET=fn_8013D230=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x9210636c=1 PPC_RET=fn_8013D230=3 PPC_AFTER=fn_801C09A4:a2+0=0
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8035BE70[];              // effect name
extern char lbl_80361644[], lbl_80361658[];     // sound names
void fn_8010F108(char*, int);
void fn_80115A54(char*, float);          // set the shown health
void fn_801187FC(char*, int, int, int, int, int);   // start a move
void fn_80118C20(char* p);
int fn_8013D230(void*);
void fn_801C09A4(const char*, GP(void)*, float, float);   // out a2=1   play a sound, returning its handle
void fn_801C0E08(void* h, float f1, float f2);
void fn_8026A5CC(void* p, int v);
void fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
}
struct Actor { char pad[0x30]; VS8(a) VS3(b) virtual void Show(S32 on); };
// Respawn of the player (owner of s): move 0x100 and +0x364 set; from the second time on (+0x636c counts) the
// owner is shown again with +0x6370 = 1, a puff is spawned, the respawn jingle plays (a different one in mode
// 0xf, where the shown health is also refreshed from +0x220) at full volume in channel group 3, and the owner's
// trail is restarted.
extern "C" void fn_801310C4(char* s)
{
    fn_801187FC(F(GP(char), s, 0), 0x100, 1, 1, 0, 1);
    F(S32, F(GP(char), s, 0), 0x364) = 1;
    char* own = F(GP(char), s, 0);
    if (F(S32, own, 0x636c) > 0) {
        ((Actor*)own)->Show(1);
        F(F32, F(GP(char), s, 0), 0x6370) = 1.0f;
        fn_8010F108(F(GP(char), s, 0), 0);
        fn_8028D774(lbl_8035BE70, (Vec3f*)(F(GP(char), s, 0) + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        PORT_TEMP0(GP(void), h);
        if (fn_8013D230(s) == 0xf) {
            fn_801C09A4(lbl_80361644, &h, 1.0f, 0.0f);
            fn_80115A54(F(GP(char), s, 0), F(F32, F(GP(char), s, 0), 0x220));
        } else {
            fn_801C09A4(lbl_80361658, &h, 1.0f, 0.0f);
        }
        fn_801C0E08(h, 1.0f, 1.0f);
        if (h != 0) fn_8026A5CC(h, 3);
        fn_80118C20(F(GP(char), s, 0));
    }
    own = F(GP(char), s, 0);
    F(S32, own, 0x636c) = F(S32, own, 0x636c) + 1;
}
