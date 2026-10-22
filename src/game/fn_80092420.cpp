// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_POKE=a1+0x798=1
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x3f800000,a1+0x79c=1,a1+0x7a8=0 PPC_RET=fn_80092678=0
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x3f800000,a1+0x79c=1,a1+0x7a8=0 PPC_RET=fn_80092678=1
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x3f800000,a1+0x79c=1,a1+0x7a8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0x358637bd,a1+0x79c=0,a1+0x7a8=0,0x803D5278=0x3c888889 PPC_RET=fn_80092678=0
// ppcdiff-run: --sane PPC_POKE=a1+0x798=1,a1+0x7a4=0xbf800000,a1+0x79c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x798=0
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5278;                 // frame time
extern S32 lbl_8040594C;
S32 fn_80092678(char* p);
int fn_801C0A78(const char*, Vec3f*, char*, int);   // play a sound at a position
void fn_8020679C(char*, Vec3f*);         // in a2=3   set scale
void fn_80206B40(char*, Vec3f*, int, float, float);   // in a2=3   scale to, over time
void fn_8020B34C(char*);
void fn_802523D0(void*);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
int fn_802E8418(int, void*, float, float);
}
struct Actor { char pad[0x30]; VS8(a) VS3(b) virtual void Show(S32 on); };
// Respawn timer of a collectible actor (s), only while armed (+0x798): the delay +0x7a4 counts down to 0 and then
// sets the pending flag +0x79c. A pending respawn waits while blocked (+0x7a8 or fn_80092678), then: flags
// (+0x79c = 0, +0x7b0 = 1, +0x75c = 0), virtual 11 with 0, two resets, a pop-in from scale 0.001 to 1 over 1.5 s,
// fn_802E8418 on +0x3f4, the effect named at +0x6c6 and the sound named at +0x694 at the actor's position.
extern "C" void fn_80092420(char* s)
{
    if (F(S32, s, 0x798) == 0) return;
    float t = F(F32, s, 0x7a4);
    if (!OLe(t, 0.0f)) {
        t -= lbl_803D5278;
        F(F32, s, 0x7a4) = t;
        if (!OGe(t, 0.0f)) F(F32, s, 0x7a4) = 0.0f;
        if (F(F32, s, 0x7a4) == 0.0f) F(S32, s, 0x79c) = 1;
    }
    if (F(S32, s, 0x79c) == 0) return;
    if (F(S32, s, 0x7a8) != 0) return;
    if (fn_80092678(s) != 0) return;
    F(S32, s, 0x79c) = 0;
    F(S32, s, 0x7b0) = 1;
    F(S32, s, 0x75c) = 0;
    ((Actor*)s)->Show(0);
    fn_802523D0(s);
    fn_8020B34C(s);
    Vec3f v;
    v.x = 0.001f; v.z = 0.001f; v.y = 0.001f;
    fn_8020679C(s, &v);
    v.x = 1.0f; v.y = 1.0f; v.z = 1.0f;
    fn_80206B40(s, &v, 0, 1.5f, 0.0f);
    fn_802E8418(lbl_8040594C, F(GP(void), s, 0x3f4), 1.0f, 2.5f);
    fn_8028D774(s + 0x6c6, (Vec3f*)(s + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
    fn_801C0A78(s + 0x694, (Vec3f*)(s + 0x34), 0, 0);
}
