#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct W8 { S32 a, b; };
struct Layer { char pad[0x81]; char kind[0xa4 - 0x81]; F32 sx; F32 sz; char rest[0xb0 - 0xac]; Layer() {} };
struct WaterDef { S32 pad0; F32 w; F32 d; char pad0c[0x60 - 0xc]; Layer layer[5]; char pad[0x410 - 0x60 - 5 * 0xb0];
    F32 x, y, z, f41c; char rest[0x860 - 0x420]; };
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
extern char lbl_803552A0[], lbl_80355298[], lbl_803552B0[], lbl_803552B8[];
extern W8 lbl_80351DD0[];
extern char lbl_80351DD8[];
extern GP(char) lbl_80404F64;
extern GP(char) lbl_804060DC;
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
char* fn_801E1E58(char*, char*, char*);
float fn_801E1E30(char*, char*, char*);
void fn_802FBA34(WaterDef*);
char* fn_80068908(void*);
char* fn_80190CB4(char*, const char*);
int fn_802FBA54(char*, char*, WaterDef*);
int fn_80190D44(const char*, const char*);
void fn_802FBA74(char*, WaterDef*, char*);
}
// Water surface: load the model, read its "varFile" (from worlds\<world>\) and texture "wrap", fit
// the surface to the model's bounds (non-"DISTORT" layers scale their texture by size/wrap) and register it (owns its literals).
extern "C" void fn_80088C0C(void)
{
    char* f = fn_801E1F28(lbl_803D55F4);
    if (!f) return;
    char* c = fn_801CBA50(lbl_803D53E4, f, 0, 0);
    if (!c) return;
    F32* bb = (F32*)(c + 0x60);
    char* name = F(GP(char), c, 0x94) + 0x20;
    char* var = fn_801E1E58(lbl_803D55F4, lbl_80355298, lbl_803552A0);
    float wrap = fn_801E1E30(lbl_803D55F4, lbl_803552B0, lbl_803552A0);
    WaterDef d;
    char path[0x100];
    fn_802FBA34(&d);
    *(W8*)path = lbl_80351DD0[0];
    fn_80190CB4(path, fn_80068908(lbl_80404F64));
    fn_80190CB4(path, lbl_80351DD8);
    if (!fn_802FBA54(path, var, &d)) return;
    d.x = bb[0];
    d.y = (bb[4] + bb[1]) * 0.5f;
    d.z = bb[2];
    d.w = bb[3] - bb[0];
    float sx = d.w / wrap;
    d.f41c = 0.0f;
    d.d = bb[5] - bb[2];
    float sz = d.d / wrap;
    for (int i = 0; i < 5; i++) {
        if (fn_80190D44(d.layer[i].kind, lbl_803552B8)) {
            d.layer[i].sx = d.layer[i].sx * sx;
            d.layer[i].sz = d.layer[i].sz * sz;
        }
    }
    fn_802FBA74(lbl_804060DC, &d, name);
}
