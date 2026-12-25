#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Color {
    U8 r, g, b, a;
};
struct FlareDef {
    S32 tex;
    F32 f4, size;
    Color col;
    S32 i10, bright;
    F32 f18, f1c, f20, f24, f28;
};
struct Flare {
    S32 w[0x98 / 4];
    Flare() asm("fn_802F1B10");
    ~Flare() {}
};
struct FlareSet {
    char pad[0xc];
    S32 tex;
    char pad2[0x18];
    GP(Flare) flares;
    U32 n;
};
extern "C" {
extern F32 lbl_80406404;
void fn_8029F1D4(int);
void fn_802F1B8C(Flare*, FlareDef*, float);
void fn_802F372C(FlareSet*, int);
}
inline int Max(int a, int b) {
    if (a < b) a = b;
    return a;
}
extern "C" int fn_802F34BC(FlareSet* o, FlareDef* defs, unsigned n) {
    if (n == 0 || defs == 0 || o->tex == 0) return 0;
    o->n = n;
    o->flares = new Flare[n];
    fn_8029F1D4(o->tex);
    for (unsigned i = 0; i < o->n; i++) {
        FlareDef d = defs[i];
        if (d.bright) {
            d.col.r = Max(d.col.r * 2, 0xff);
            d.col.g = Max(d.col.g * 2, 0xff);
            d.col.b = Max(d.col.b * 2, 0xff);
            d.col.a = Max(d.col.a * 2, 0xff);
        }
        fn_802F1B8C(&o->flares[i], &d, lbl_80406404);
    }
    fn_802F372C(o, 0);
    return 1;
}
