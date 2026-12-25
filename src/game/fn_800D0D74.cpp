#include "port/types.h"
extern "C" {
int CActor_GetBoneMatrixAlt(char*, const char*);     // bone index
void* fn_8023B9D0(char*, int);           // bone node
void* fn_80286054(const char*, char*, void*, float, float);   // attached effect
}
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
extern "C" char* strcpy(char*, const char*);
#endif
struct Woody { char p0[0x824]; S32 body; char p828[0x990 - 0x828]; GP(void) joint[4]; };
// Woody joint effects on the four limbs (handles o+0x990..+0x99c): body type 0 (o+0x824) uses the effect named by
// `kind` (-1 leaves the name empty), body type 2 always the shaman effect, other body types none.
extern "C" int fn_800D0D74(Woody* o, S32 kind)
{
    char name[50];
    memset(name, 0, 50);
    if (kind != -1) switch (kind) {
    case 0: strcpy(name, "WoodyJointSm_Basic"); break;
    case 1: strcpy(name, "woodyjoint_green"); break;
    case 2: strcpy(name, "woodyjoint_blue"); break;
    default: strcpy(name, "WoodyJointSm_Basic"); break;
    }
    char* c = (char*)o;
    switch (o->body) {
    case 0:
        o->joint[0] = fn_80286054(name, c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "bicepright")), 0.0f, 0.5f);
        o->joint[1] = fn_80286054(name, c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "bicepleft")), 0.0f, 0.5f);
        o->joint[2] = fn_80286054(name, c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "thighright")), 0.0f, 0.5f);
        o->joint[3] = fn_80286054(name, c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "thighleft")), 0.0f, 0.5f);
        break;
    case 1:
        break;
    case 2:
        o->joint[0] = fn_80286054("WoodyJoint_Shaman", c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "bicepright")), 0.0f, 0.5f);
        o->joint[1] = fn_80286054("WoodyJoint_Shaman", c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "bicepleft")), 0.0f, 0.5f);
        o->joint[2] = fn_80286054("WoodyJoint_Shaman", c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "thighright")), 0.0f, 0.5f);
        o->joint[3] = fn_80286054("WoodyJoint_Shaman", c, fn_8023B9D0(c, CActor_GetBoneMatrixAlt(c, "thighleft")), 0.0f, 0.5f);
        break;
    }
}
