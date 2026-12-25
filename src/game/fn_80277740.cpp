// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
struct Light { Vec3f color; F32 a; Vec3f pos; char pad1c[0x30]; S32 type; char pad50[0x20]; U32 flags; };
struct LightRef {
    GP(Light) light;
    F32 dist;
};
// Entries are {light, squared distance}, 8 bytes; the arrays are reached by byte offset.
struct LightSet {
    S32 f0;
    U32 nAmbient;
    LightRef ambient[2];
    U32 count;
    LightRef refs[3];
    U32 count2;
    LightRef refs2[3];
    U32 flags;
};
struct LightMgr {
    U32 count, count2, nAmbient, nDir, nPoint;
    GP(GP(Light)) lights;
    GP(GP(Light)) lights2;
    char pad1c[0x14];
    S32 f30, f34, f38;
    int Ready() const { int r = 0; if (f30 && f38) r = 1; return r; }
};
extern "C" LightMgr lbl_803D617C;
// Collects the active lights of each kind when there are few enough of them.
extern "C" void fn_80277740(LightSet* o, U32 mask)
{
    o->flags = 0;
    o->nAmbient = 0;
    o->count = 0;
    o->count2 = 0;
    if (!lbl_803D617C.Ready())
        return;
    unsigned i;
    o->flags |= 8;
    if (mask & 2) {
        if (lbl_803D617C.nAmbient <= 2) {
            for (i = 0; i < lbl_803D617C.count; i++) {
                Light* l = lbl_803D617C.lights[i];
                if (l->type == 5 && (l->flags & 1)) {
                    int ofs = o->nAmbient * 8;
                    PORT_F(Light*, (char*)o + ofs, 0x8) = l;
                    U32 n = o->nAmbient;
                    ofs = n * 8;
                    PORT_F(F32, (char*)o + ofs, 0xc) = 0.0f;
                    o->nAmbient = n + 1;
                }
            }
            o->flags |= 1;
        }
    } else
        o->flags |= 1;
    if (mask & 8) {
        if (lbl_803D617C.nPoint <= 3) {
            for (i = 0; i < lbl_803D617C.count; i++) {
                Light* l = lbl_803D617C.lights[i];
                if (l->type == 0 && (l->flags & 1)) {
                    int ofs = o->count * 8;
                    PORT_F(Light*, (char*)o + ofs, 0x1c) = l;
                    U32 n = o->count;
                    ofs = n * 8;
                    PORT_F(F32, (char*)o + ofs, 0x20) = 0.0f;
                    o->count = n + 1;
                }
            }
            o->flags |= 2;
        }
    } else
        o->flags |= 2;
    if (mask & 4) {
        if (lbl_803D617C.nDir <= 3) {
            for (i = 0; i < lbl_803D617C.count; i++) {
                Light* l = lbl_803D617C.lights[i];
                if (l->type == 4 && (l->flags & 1)) {
                    int ofs = o->count2 * 8;
                    PORT_F(Light*, (char*)o + ofs, 0x38) = l;
                    U32 n = o->count2;
                    ofs = n * 8;
                    PORT_F(F32, (char*)o + ofs, 0x3c) = 0.0f;
                    o->count2 = n + 1;
                }
            }
            o->flags |= 4;
        }
    } else
        o->flags |= 4;
}
