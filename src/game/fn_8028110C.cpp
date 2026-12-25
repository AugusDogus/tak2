#include "port/types.h"
#include "math/vec.h"
struct Settings;
struct SoftBodyParams {
    S32 refs; GP(SoftBodyParams) next; char pad8[4];
    char name[8]; char x14; char pad15[7];
    U8 b1c, b1d, b1e, b1f, b20, b21; char pad22[2];
    F32 f24, f28, f2c;
    Vec3f gravity;
    F32 f3c;
    Vec3f v40;
};
extern "C" {
extern GP(Settings) lbl_804056A0;
char* fn_80191044(char*, const char*, unsigned int);   // strncpy
char* fn_80190DEC(char*, const char*);                 // strcpy
char* fn_80190CB4(char*, const char*);                 // strcat
int fn_801C1D78(Settings*, const char*);
int fn_801C211C(Settings*, const char*, const char*);
int fn_801C28EC(Settings*, const char*, const char*, U8*, int, int, int, int, int);
int fn_801C2AE0(Settings*, const char*, const char*, F32*, int, int, int, int, float);
int fn_801C3164(Settings*, const char*, const char*, Vec3f*, int, int, int, int);
int fn_801C239C(Settings*, const char*);
}
// the do/while matters: without it the next assignment is scheduled before the call
#define COPY(d, s) do { fn_80190DEC(d, s); } while (0)
extern "C" void fn_8028110C(SoftBodyParams* o, const char* name, const char* prefix)
{
    char path[0x80];
    fn_80191044(o->name, name, 9);
    o->x14 = 0;
    o->b1c = 0x6f;
    o->b1d = 0x6f;
    o->b1e = 0x4f;
    o->b1f = 0x47;
    o->b20 = 7;
    o->b21 = 0;
    o->f24 = 300.0f;
    o->f28 = 1.0f;
    o->f2c = 2.0f;
    o->gravity.Set(0.0f, -9.81f, 0.0f);
    o->f3c = 0.1f;
    o->v40.Set(0.0f, -1.0f, 0.0f);
    const char* sec;
    if (prefix && *prefix) {
        fn_80190DEC(path, prefix);
        fn_80190CB4(path, o->name);
        sec = o->name;
    } else {
        prefix = o->name;
        COPY(path, prefix);
        sec = prefix;
    }
    fn_801C1D78(lbl_804056A0, sec);
    fn_801C211C(lbl_804056A0, sec, path);
    fn_801C28EC(lbl_804056A0, sec, "FocusControlFlag", &o->b1c, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, "HighControlFlag", &o->b1d, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, "MediumControlFlag", &o->b1e, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, "LowControlFlag", &o->b1f, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, "PeripheryControlFlag", &o->b20, 1, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, "AbsentControlFlag", &o->b21, 1, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, "IterationRate", &o->f24, 0, 0, -1, 0, 1.0f);
    fn_801C2AE0(lbl_804056A0, sec, "GlobalDamping", &o->f28, 0, 0, -1, 0, 1.0f);
    fn_801C2AE0(lbl_804056A0, sec, "DecayTimeConstant", &o->f2c, 0, 0, -1, 0, 1.0f);
    fn_801C3164(lbl_804056A0, sec, "Gravity", &o->gravity, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, "DragCoefficient", &o->f3c, 0, 0, -1, 0, 1.0f);
    fn_801C3164(lbl_804056A0, sec, "ConstraintDir", &o->v40, 0, 0, -1, 0);
    fn_801C239C(lbl_804056A0, sec);
    fn_801C1D78(lbl_804056A0, sec);
}
