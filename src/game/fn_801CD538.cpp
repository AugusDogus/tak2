// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801C211C(void*, char*, char*);
int CConsole_BindFloat(float, void*, char*, const char*, void*, int, int, int, int);
int CConsole_ExecVarFile(void*, char*);
extern GP(void) gConsole;
typedef struct { char pad[8]; F32 f8; F32 f12; F32 f16; F32 f20; F32 f24; F32 f28; F32 f_32; } Self;
}
// Load the six channel values (names lbl_8037B1DC..) of id into +8..+0x1c, then scale them by the master value and square them into +0x24...
extern "C" void CameraLOD__LoadSettings(Self *self, char *file) {
    F32 *d;
    float v;
    float w;
    int i;
    self->f_32 = -0.1f;
    fn_801C211C(gConsole, file, file);
    CConsole_BindFloat(1.0f, gConsole, file, "LODScale", &self->f8, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, file, "ONCAMERA", &self->f12, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, file, "NEARCAMERA", &self->f16, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, file, "MEDIUMCAMERA", &self->f20, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, file, "FARCAMERA", &self->f24, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, file, "OFFCAMERA", &self->f28, 0, 0, -1, 0);
    CConsole_ExecVarFile(gConsole, file);
    d = (F32*)((char*)self + 36);
    for (i = 0; i < 6; i++) {
        v = d[-6] * self->f8;
        w = v * v;
        d[-6] = v;
        d[0] = w;
        d++;
    }
}
