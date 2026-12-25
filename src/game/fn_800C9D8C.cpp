#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void CEnemy_SetState(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void CMover_MoveForward(char*, float);           // set speed
int CActor_StartAnimation(char*, int, int, int, int);   // play animation
int CActor_GetBoneMatrixAlt(char*, const char*);     // bone index
Vec3f CActor_GetBonePos(char*, int);           // node position
void* ParticleEmitter_Create(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
int ParticleEmitter_Kill(void*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Variant of fn_800C9B68 (stunned state of another creature kind): animations 0x1100 (cause 0x24) / 0x1300 with the
// dizzy effect; when the time is up the effect is freed and action 5 follows directly (no recovery animation).
extern "C" void fn_800C9D8C(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    CMover_MoveForward(s, 0.0f);
    F(S32, s, 0xa20) = 0;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x944) = F(S32, s, 0xa50);
        if (F(S32, s, 0x944) == 0x24) {
            CActor_StartAnimation(s, 0x1100, 0, 0, 0);
            F(F32, s, 0x968) = lbl_803D527C[0] + 4.0f;
            fn_800B6808(s, 1);
        } else {
            F(F32, s, 0x968) = lbl_803D527C[0] + 4.0f;
            Vec3f up;
            Zero(up);
            SetY(up, 1.0f);
            if (F(GP(void), s, 0x8e0) != 0) ParticleEmitter_Kill(F(GP(void), s, 0x8e0));
            PORT_TEMP0(Vec3f, pos);
            pos = CActor_GetBonePos(s, CActor_GetBoneMatrixAlt(s, "head"));
            F(GP(void), s, 0x8e0) = ParticleEmitter_Create("WoodyStunned", &pos, 0, 0, 0, 0, 1, 0, -1);
            CActor_StartAnimation(s, 0x1300, 0, 0, 0);
            fn_800B6808(s, 1);
        }
        break;
    case 1:
        if (!(lbl_803D527C[0] <= F(F32, s, 0x968))) {
            if (F(S32, s, 0x944) != 0x24 && F(GP(void), s, 0x8e0) != 0) ParticleEmitter_Kill(F(GP(void), s, 0x8e0));
            fn_800B6808(s, 5);
        }
        break;
    case 5:
        CEnemy_SetState(s, 1);
        break;
    }
}
