// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct {
    char pad[0xE0];
} Bone;

typedef struct {
    U16 count;
    char pad02[0x0E];
    GP(Bone) bones;
} Skeleton;

Bone *Skeleton__GetBoneById(Skeleton *skeleton, int id) {
    if (skeleton == 0)
        return 0;
    if ((unsigned int)id < skeleton->count)
        return skeleton->bones + id;
    return 0;
}
}
