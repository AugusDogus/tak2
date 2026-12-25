#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Box { Vec3f min, max; const Vec3f& Min() const { return min; } const Vec3f& Max() const { return max; } };
struct Layer { char pad[0x81]; char kind[0xa4 - 0x81]; F32 sx; F32 sz; char rest[0xb0 - 0xac]; Layer() {} };
struct WaterDef { S32 pad0; F32 w; F32 d; char pad0c[0x60 - 0xc]; Layer layer[5]; char pad[0x410 - 0x60 - 5 * 0xb0];
    F32 x, y, z, f41c; char rest[0x860 - 0x420]; };
extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
extern char lbl_803552A0[], lbl_80355298[], lbl_803552B0[];
extern GP(char) lbl_80404F64;
extern GP(char) lbl_804060DC;
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
char* fn_801E1E58(char*, char*, char*);
float fn_801E1E30(char*, char*, char*);
void fn_802FBA34(WaterDef*);
char* fn_80068908(void*);
char* fn_80190CB4(char*, const char*);
char* strcpy(char*, const char*);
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
    char* name = F(GP(char), c, 0x94) + 0x20;
    Box* bb = (Box*)(c + 0x60);
    char* var = fn_801E1E58(lbl_803D55F4, lbl_80355298, lbl_803552A0);
    float wrap = fn_801E1E30(lbl_803D55F4, lbl_803552B0, lbl_803552A0);
    WaterDef d;
    char path[0x100];
    fn_802FBA34(&d);
    strcpy(path, "worlds\\");
    fn_80190CB4(path, fn_80068908(lbl_80404F64));
    fn_80190CB4(path, "\\");
    if (!fn_802FBA54(path, var, &d)) return;
    d.x = bb->Min().x; d.y = (bb->Max().y + bb->Min().y) * 0.5f; d.z = bb->Min().z; d.w = bb->Max().x - bb->Min().x; d.d = bb->Max().z - bb->Min().z; d.f41c = 0.0f; float sx = d.w / wrap; float sz = d.d / wrap;
    for (int i = 0; i < 5; i++) {
        if (fn_80190D44(d.layer[i].kind, "DISTORT")) {
            d.layer[i].sx = d.layer[i].sx * sx;
            d.layer[i].sz = d.layer[i].sz * sz;
        }
    }
    fn_802FBA74(lbl_804060DC, &d, name);
}
