#include "port/types.h"
extern "C" F32 lbl_803D5278[];
extern "C" GP(char) gWorld;
extern "C" int Sfx_Play3D(const char*, char*, float, float, char*); extern "C" void SfxLoop_Stop(char*); extern "C" int Sound__Play3DWithSourceAndVolumePitch(const char*, char*, float, float, int); extern "C" int fn_8026491C(int, int, float);
struct Info { S32 pad; S32 level; };
struct Glob { char pad[0x3a0]; GP(Info) info; };
struct Cata { char pad0[0x34]; char pos[0x2ae0 - 0x34]; F32 tension; char pad1[0x2af8 - 0x2ae4]; S32 sfx; S32 padc; S32 loop; char pad2[0x2b48 - 0x2b04]; S32 latched; F32 pitch; };
extern "C" int fn_800E6F0C(Cata* p) {
    if (!p->latched) {
        float dt = lbl_803D5278[0];
        float d = p->tension - 0.2f;
        float k = dt * 2.5f;
        p->tension -= d * k;
        if (((Glob*)gWorld)->info->level != 0x25) {
            if (!p->loop) Sfx_Play3D("cata_clik_1", (char*)p, 1.0f, 0.0f, (char*)&p->loop);
            if (!(p->tension > 0.25f)) {
                p->tension = 0.25f;
                p->latched = 1;
                SfxLoop_Stop((char*)&p->loop);
                Sound__Play3DWithSourceAndVolumePitch("cata_latch2", p->pos, 0.9f, 0.0f, 0);
                p->pitch = 0.0f;
            } else {
                p->pitch = 8.0f - p->tension * 8.0f;
                fn_8026491C(p->sfx, p->loop, p->pitch);
            }
        }
    }
    return p->latched;
}
