#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=4,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0x804,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern char lbl_803D5340[];             // message dispatcher
extern GP(char) lbl_80404EDC;              // globals 2 (+0x54a0 music manager, +0xf0 flag)
extern F32 lbl_803468A0[], lbl_803468A4[], lbl_803468A8[], lbl_803468AC[];
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5D5C[];
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo lbl_80399440[];
void fn_801CA81C(void*, int, void*, void*, void*);
int fn_80214620(void*, int);            // switch camera mode
void fn_80102178(void*, void*);
void fn_80102158(void*, void*);
}

struct V3 { F32 x, y, z; };
static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}
// Switch camera mode; on success reset the blend, and snap to the stored pose if requested.
static inline void CamSwitch(char* cam, int mode, const F32* blend) {
    if (fn_80214620(cam + 0x70, mode)) {
        F(F32, cam, 0x8c) = *blend;
        if (F(S32, cam, 0x84)) {
            F(F32, cam, 0x8c) = F(F32, cam, 0x88);
            F(V3, cam, 0x94) = F(V3, cam, 0x40);
            Copy9(&F(F32, cam, 0xa0), &F(F32, cam, 0x4c));
        }
    }
}

static inline int LevelA(char* g, char* g2) {
    int ok = 0;
    unsigned fl = lbl_80399440[F(S32, F(GP(char), g, 0x3a0), 0x4)].flags;
    if ((fl & 0x10) || (F(S32, g2, 0xf0) && (fl & 0x40))) ok = 1;
    return ok;
}
static inline int LevelB(char* g) {
    int ok = 0;
    unsigned fl = lbl_80399440[F(S32, F(GP(char), g, 0x3a0), 0x4)].flags;
    if (fl & 0x20) ok = 1;
    else if (fl & 0x2000) ok = 1;
    return ok;
}

// Script (object, time, target): send message 0x30021 (time, at least 0.1) to the object; for a
// player (type lbl_803C5D5C) without music flag 0x800, and when the level allows it, switch its
// camera to mode 6 looking at the target (or the camera's own point).
extern "C" void fn_8001B5D4(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float t = fn_802AB6B8(a, b);
    if (!(fabsf(t) >= lbl_803468A0[0])) t = lbl_803468A4[0];
    void* target = (void*)fn_802AB650(a, b);
    fn_801CA81C(lbl_803D5340, 0x30021, &t, F(GP(void), a, 0xc8), o);
    if ((F(U32, o, 0) & lbl_803C5D5C[0].mask) != lbl_803C5D5C[0].value) return;
    char* g2 = lbl_80404EDC;
    if (F(U32, F(GP(char), g2, 0x54a0), 0x4c) & 0x800) return;
    if (!(t >= lbl_803468A8[0])) t = lbl_803468A8[0];
    char* g = lbl_80404F64;
    if (LevelA(g, g2)) {
        if (!LevelB(g)) return;
    }
    char* cam = F(GP(char), o, 0x5bc4);
    CamSwitch(cam, 6, lbl_803468AC);
    char* m = F(GP(char), cam, 0x80);
    fn_80102178(m, o);
    if (target) fn_80102158(m, target);
    else fn_80102158(m, cam + 0x40);
}
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x2055 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055,0x9231004c=0x800 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055,0x80399460=0x10 PPC_RETF=fn_802AB6B8=0.01
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AB650=0,fn_80214620=1 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055,0x80399460=0x30,0x92700084=1 PPC_RETF=fn_802AB6B8=-5.0
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AB650=0x92800000,fn_80214620=1 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055,0x80399460=0x2010,0x92700084=0 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AB650=0x92800000,fn_80214620=0 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055,0x80399460=0x40,0x923000f0=1 PPC_RETF=fn_802AB6B8=0.5
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92600000,fn_802AB650=0,fn_80214620=1 PPC_POKE=0x803C5D5C=0x1000,0x803C5D60=0xff00,0x80404EDC=0x92300000,0x923054a0=0x92310000,0x9231004c=0,0x923000f0=0,0x80404F64=0x92400000,0x924003a0=0x92410000,0x92410004=0,0x92605bc4=0x92700000,0x92700080=0x92710000,0x92600000=0x1055,0x80399460=0x40,0x923000f0=0 PPC_RETF=fn_802AB6B8=0.5
