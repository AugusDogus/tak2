// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92006370=0x3f800000,a1+0x638=0x92100000,0x920003e0=0x92200000 PPC_RET=fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92006370=0xbf800000,a1+0x638=0x92100000,0x920003e0=0x92200000 PPC_RET=fn_8011515C=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,a1+0x638=0x92100000,0x920003e0=0x92200000 PPC_RET=fn_8011515C=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0=0x92000000,a1+0x638=0x92100000,0x920003e0=0x92200000 PPC_RET=fn_8011515C=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_8013C2A4(char*, int);                      // select the charge level
void fn_8010F520(char*, int);                      // player ability flag
void fn_80115318(void*, int);                      // set stance
void fn_80115440(char*, int, int);                 // set the held item
int fn_8011515C(char*, const char*, int);          // prompt / handle lookup
void fn_80287308(void* p);                         // release an emitter handle
void fn_801150F4(char*, const char*, int, int);    // show / hide a prompt
void fn_8011539C(char* p);                         // refresh the bola prompts
extern float lbl_803D5278[];                       // frame time
extern const char lbl_80360E80[];                  // "thwarkChargeEmitterHandle"
}
struct Comp { char pad[4]; VS5(a) virtual void Fire(); };                 // this component (vptr +4)
struct Spin { char pad[4]; VS6(a) virtual void Stop(); };                 // +0x638
struct Aim { char pad[4]; virtual void Set(int* on); };                   // +0x3e0 of the player
// Owns .rodata 0x80361684-0x80361688 (0): the literal is used only here.
// End of the thwark charge: a pending charge (+0x6370 of the player > 0) is fired now (time set to one frame), the
// charge meter (+0x28d8) cleared, bit 2 of the player's +0x1dc cleared, the spin component stopped, charge level 0,
// the aim set on, ability 0 cleared, stance and item reset, the charge emitter handle released and its prompt hidden,
// and the bola prompts refreshed.
extern "C" void fn_8013182C(char* c)
{
    char* pl = F(GP(char), c, 0);
    if (!(F(F32, pl, 0x6370) <= 0.0f)) {
        F(F32, pl, 0x6370) = lbl_803D5278[0];
        ((Comp*)c)->Fire();
    }
    F(F32, c, 0x28d8) = 0.0f;
    F(U32, F(GP(char), c, 0), 0x1dc) &= ~4u;
    F(GP(Spin), c, 0x638)->Stop();
    fn_8013C2A4(c, 0);
    Aim* aim = F(GP(Aim), F(GP(char), c, 0), 0x3e0);
    int on = 1;
    aim->Set(&on);
    fn_8010F520(F(GP(char), c, 0), 0);
    F(S32, F(GP(char), c, 0), 0x28) = 0;
    fn_80115318(F(GP(char), c, 0), 0);
    fn_80115440(F(GP(char), c, 0), 3, 0);
    int h = fn_8011515C(F(GP(char), c, 0), lbl_80360E80, 0);
    if (h != 0) {
        fn_80287308((void*)h);
        fn_801150F4(F(GP(char), c, 0), lbl_80360E80, 0, 0);
    }
    fn_8011539C(F(GP(char), c, 0));
}
