#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_8035CF48[];              // "WoodyJointSm_Basic" (kind 0 and default)
extern char lbl_8035CF5C[];              // "woodyjoint_green" (kind 1)
extern char lbl_8035CF70[];              // "woodyjoint_blue" (kind 2)
extern char lbl_8035CF80[];              // "WoodyJoint_Shaman" (body type 2)
extern char lbl_8035C04C[], lbl_80354E40[], lbl_8035C034[], lbl_8035C040[];   // "bicepright", "bicepleft", "thighright", "thighleft"
int fn_8023B99C(char*, const char*);     // bone index
void* fn_8023B9D0(void*, int);           // bone node
void* fn_80286054(const char*, void*, void*, float, float);   // in a1=4   (attached effect)
void* memset(void*, int, unsigned);
}
static inline void* Attach(char* o, const char* name, const char* bone)
{
    return fn_80286054(name, o, fn_8023B9D0(o, fn_8023B99C(o, bone)), 0.0f, 0.5f);
}
static inline void Four(char* o, const char* name)
{
    F(GP(void), o, 0x990) = Attach(o, name, lbl_8035C04C);
    F(GP(void), o, 0x994) = Attach(o, name, lbl_80354E40);
    F(GP(void), o, 0x998) = Attach(o, name, lbl_8035C034);
    F(GP(void), o, 0x99c) = Attach(o, name, lbl_8035C040);
}
static inline void Copy(char* dst, const char* src, int n)
{
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
}
// Woody joint effects on the four limbs (handles o+0x990..+0x99c): body type 0 (o+0x824) uses the effect named by
// `kind` (-1 leaves the name empty), body type 2 always the shaman effect, other body types none.
extern "C" void fn_800D0D74(char* o, S32 kind)
{
    PORT_TEMP0(char, name[0x32]);
    memset(name, 0, 0x32);
    switch (kind) {
    case -1:
        break;
    case 1:
        Copy(name, lbl_8035CF5C, 0x11);
        break;
    case 2:
        Copy(name, lbl_8035CF70, 0x10);
        break;
    case 0:
    default:
        Copy(name, lbl_8035CF48, 0x13);
        break;
    }
    switch (F(S32, o, 0x824)) {
    case 0:
        Four(o, name);
        break;
    case 2:
        Four(o, lbl_8035CF80);
        break;
    default:
        break;
    }
}
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x0 PPC_POKE=a1+0x824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x1 PPC_POKE=a1+0x824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x2 PPC_POKE=a1+0x824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x3 PPC_POKE=a1+0x824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x0 PPC_POKE=a1+0x824=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x1 PPC_POKE=a1+0x824=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0xffffffff PPC_POKE=a1+0x824=2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0xffffffff PPC_POKE=a1+0x824=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x0 PPC_POKE=a1+0x824=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x2 PPC_POKE=a1+0x824=3
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92500000,a2=0x7 PPC_POKE=a1+0x824=0
