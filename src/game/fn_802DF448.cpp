#include "port/types.h"
struct Wave { F32 f0, f4; char name[0x20]; };
struct Stage {
    char pad[0x90];
    Wave w90, wb8;
    F32 fe0, fe4;
};
struct Config { char pad[0x1d8]; Stage stages[6]; };
struct Layer { S32 v[13]; };
extern "C" {
int fn_802DF580(void* a, Stage* p, Layer* out);
int fn_802DEF9C(void* a, Wave* w);
void fn_802E1F10(void* b, int i, int x, int y, float f1, float f2, float f3, float f4);
void fn_802E1FF8(void* b, int i, float f1, float f2);
}
extern "C" int fn_802DF448(void* a, void* b, Config* o) {
    int n = 0;
    for (int i = 0; i < 6; i++) {
        Layer buf;
        if (fn_802DF580(a, &o->stages[i], &buf)) {
            int x = fn_802DEF9C(a, &o->stages[i].w90);
            int y = fn_802DEF9C(a, &o->stages[i].wb8);
            fn_802E1F10(b, n, x, y, o->stages[i].w90.f0, o->stages[i].w90.f4, o->stages[i].wb8.f0, o->stages[i].wb8.f4);
            fn_802E1FF8(b, n, o->stages[i].fe0, o->stages[i].fe4);
            n++;
        }
    }
    return 1;
}
