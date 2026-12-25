#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char gAttrReader[];
extern char gDataPath[];
extern char lbl_803552A0[], lbl_803552C8[], lbl_803552D4[], lbl_803552E8[], lbl_803552F4[];
char* fn_801E1F28(char*);
char* fn_801CBA50(char*, char*, int, int);
char* Attr_ReadString(char*, char*, char*);
void Attr_ReadFloat(char*, char*, char*);
int fn_801C0F1C(void);
void DebugPrintf(char*, ...);
}
struct Xform { Mtx33 m; F32 pad[3]; Vec3f t; };
static inline Vec3f Apply(const Xform& x, const Vec3f& v)
{
    return Vec3f(v.x * x.m.m[0] + x.t.x, v.x * x.m.m[1] + x.t.y, v.x * x.m.m[2] + x.t.z);
}
// Obsolete sound emitter: load its model, read "soundName"/"distanceNoVolume"/"soundVolume",
// compute its position (unused) and warn that it is obsolete (owns its literal).
extern "C" void SoundEmitter__InitializeFromProperties(void)
{
    char* f = fn_801E1F28(gAttrReader);
    if (!f) return;
    char* c = fn_801CBA50(gDataPath, f, 0, 0);
    if (!c) return;
    char* s = Attr_ReadString(gAttrReader, lbl_803552C8, lbl_803552A0);
    Attr_ReadFloat(gAttrReader, lbl_803552D4, lbl_803552A0);
    Attr_ReadFloat(gAttrReader, lbl_803552E8, lbl_803552A0);
    fn_801C0F1C();
    volatile Vec3f v(0.0f, 0.0f, 0.0f);
    volatile Vec3f p = Apply(*(Xform*)(c + 0x10), (Vec3f&)v);
    if (s && *s) DebugPrintf(lbl_803552F4, s);
}
