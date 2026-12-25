#include "port/types.h"
struct E { S32 id; F32 t; };
extern "C" E lbl_803A2BC4[];
extern "C" F32 lbl_803D527C[];
static inline void Push(int id, float d)
{
    float t = lbl_803D527C[0] + d;
    lbl_803A2BC4[4] = lbl_803A2BC4[3];
    lbl_803A2BC4[3] = lbl_803A2BC4[2];
    lbl_803A2BC4[2] = lbl_803A2BC4[1];
    lbl_803A2BC4[1] = lbl_803A2BC4[0];
    lbl_803A2BC4[0].id = id;
    lbl_803A2BC4[0].t = t;
}
extern "C" void fn_8012EC78(char* p, int id)
{
    if (!id) {
        for (int i = 0; i < 5; i++) {
            lbl_803A2BC4[i].id = 0;
            lbl_803A2BC4[i].t = 0.0f;
        }
        return;
    }
    Push(id, 0.75f);
}
