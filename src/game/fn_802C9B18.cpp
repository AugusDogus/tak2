// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct { S32 a; S32 b; } Pair;
typedef struct { char pad[152]; S32 a152; S32 a156; S32 a160; S32 a164; Pair pA; Pair pB; S32 a184; S32 a188; } BM;
}
extern "C" void BaseMenu__ResetState(BM *self) {
    self->a152 = 0;
    self->a156 = 0;
    self->a160 = 0;
    self->a164 = 0;
    self->pA = (Pair){0, 0};
    self->a184 = 0;
    self->a188 = 0;
    self->pB = (Pair){0, 0};
}
