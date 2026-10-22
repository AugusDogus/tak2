// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x24c=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x58=0,a1+0x60=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x58=0x3f800000,a1+0x60=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=1 PPC_POKE=a1+0x58=0xbf800000,a1+0x60=0
// ppcdiff-run: --sane PPC_RET=fn_80092DFC=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern char* lbl_80405780;
extern char lbl_8035A428[];              // 6-character resource name
extern char lbl_803D5340[];              // message hub
S32 fn_80092DFC(char* o);                // base init
void fn_800DF054(char*);
float fn_8018C24C(float, float);         // atan2
void fn_801CA53C(char*, char*, int);     // listen for messages
void fn_8020B34C(char*);
void fn_8020B538(char*, float, float);
int fn_80257444(char*, char*, int, int);     // in a2=1
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (OLe(x, 0.0f)) return -lbl_80406F68 * 0.5f;
        return lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
// Init of a creature (s) after the base init (0 if that fails): a resource id (+0x200) is looked up by name, the
// heading (+0x858, copied to +0x8a0) taken from the forward axis (+0x58, +0x60), the brain state cleared, the
// start position remembered (+0x848), the listener +0x194 registered for class 0x20000, the body scale set to
// 0.75 and, unless +0x24c, the creature put to rest (+0x250 = 1); then fn_800DF054 and the last counters. Returns 1.
extern "C" int fn_800DDECC(char* s)
{
    if (fn_80092DFC(s) == 0) return 0;
    char name[8];
    for (int i = 0; i < 7; i++) name[i] = lbl_8035A428[i];
    F(S32, s, 0x200) = fn_80257444(lbl_80405780, name, -1, 7);
    F(F32, s, 0x85c) = 0.0f;
    F(F32, s, 0x858) = Atan2(F(F32, s, 0x58), F(F32, s, 0x60));
    F(F32, s, 0x854) = 0.0f;
    float yaw = F(F32, s, 0x858);
    F(S32, s, 0x870) = 0;
    F(S32, s, 0x88c) = 0;
    F(S32, s, 0x8ac) = 0;
    F(F32, s, 0x8a0) = yaw;
    fn_801CA53C(lbl_803D5340, s + 0x194, 0x20000);
    F(S32, s, 0x860) = 0;
    F(S32, s, 0x890) = 0;
    F(S32, s, 0x82c) = 0;
    F(F32, s, 0x880) = 0.0f;
    F(S32, s, 0x864) = 0;
    F(F32, s, 0x888) = 0.0f;
    F(F32, s, 0x830) = 0.0f;
    F(F32, s, 0x838) = 0.0f;
    F(F32, s, 0x834) = 0.0f;
    U32 x = F(U32, s, 0x34), z = F(U32, s, 0x3c), y = F(U32, s, 0x38);
    F(U32, s, 0x848) = x;
    F(U32, s, 0x850) = z;
    F(U32, s, 0x84c) = y;
    F(S32, s, 0x8b4) = -1;
    F(S32, s, 0x7c8) = 0;
    F(S32, s, 0x86c) = 0;
    for (int k = 2; k >= 0; k--) F(S32, s, 0x8c4 + k * 4) = 0;
    fn_8020B538(s, 0.75f, 0.75f);
    if (F(S32, s, 0x24c) == 0) {
        F(S32, s, 0x250) = 1;
        fn_8020B34C(s);
    }
    F(S32, s, 0x4b0) = 0;
    F(F32, s, 0x534) = 0.0f;
    fn_800DF054(s);
    F(F32, s, 0x8b8) = 0.0f;
    F(S32, s, 0x8b0) = 0;
    F(S32, s, 0x8a8) = 0;
    return 1;
}
