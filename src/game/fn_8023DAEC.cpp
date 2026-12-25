// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    F32 x;
    F32 y;
    F32 z;
} Vec3;
extern char lbl_803804C8[];

int CActor_GetBoneMatrix(void *actor, const char *name, unsigned char *bone_id);
void fn_8023BAB8(Vec3 *out, void *actor, unsigned char bone);
void DebugPrintf(const char *fmt, ...);

void CActorSoundEmitter__PlayAtBone(void *self, int mode, const char *name) {
    struct {
        Vec3 pos;
        char pad[4];
        unsigned char bone;
        char pad2[7];
        Vec3 tmp;
    } L;
    Vec3 *posp;
    float fill;
    void *vt;

    fill = 0.0f;
    posp = &L.pos;
    posp->x = fill;
    posp->y = fill;
    posp->z = fill;
    if (CActor_GetBoneMatrix(*(GP(void) *)self, name, &L.bone) != 0) {
        fn_8023BAB8(&L.tmp, *(GP(void) *)self, L.bone);
        *posp = L.tmp;
    } else {
        DebugPrintf(lbl_803804C8, name);
    }
    vt = PORT_F(GP(void), self, 12);
    PORT_FNAT(void, (void *, int, Vec3 *), vt, 0x24)((char *)self + PORT_F(S16, vt, 0x20), mode, &L.pos);
}
}
