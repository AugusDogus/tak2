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
extern GP(Settings) gConsole;
char* strncpy(char*, const char*, unsigned int);   // strncpy
char* strcpy(char*, const char*);                 // strcpy
char* strcat(char*, const char*);                 // strcat
int fn_801C1D78(Settings*, const char*);
int fn_801C211C(Settings*, const char*, const char*);
int fn_801C28EC(Settings*, const char*, const char*, U8*, int, int, int, int, int);
int CConsole_BindFloat(float, Settings*, const char*, const char*, F32*, int, int, int, int);
int fn_801C3164(Settings*, const char*, const char*, Vec3f*, int, int, int, int);
int CConsole_ExecVarFile(Settings*, const char*);
}
// the do/while matters: without it the next assignment is scheduled before the call
#define COPY(d, s) do { strcpy(d, s); } while (0)
extern "C" void fn_8028110C(SoftBodyParams* o, const char* name, const char* prefix)
{
    char path[0x80];
    strncpy(o->name, name, 9);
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
        strcpy(path, prefix);
        strcat(path, o->name);
        sec = o->name;
    } else {
        prefix = o->name;
        COPY(path, prefix);
        sec = prefix;
    }
    fn_801C1D78(gConsole, sec);
    fn_801C211C(gConsole, sec, path);
    fn_801C28EC(gConsole, sec, "FocusControlFlag", &o->b1c, 1, 0, 0, -1, 0);
    fn_801C28EC(gConsole, sec, "HighControlFlag", &o->b1d, 1, 0, 0, -1, 0);
    fn_801C28EC(gConsole, sec, "MediumControlFlag", &o->b1e, 1, 0, 0, -1, 0);
    fn_801C28EC(gConsole, sec, "LowControlFlag", &o->b1f, 1, 0, 0, -1, 0);
    fn_801C28EC(gConsole, sec, "PeripheryControlFlag", &o->b20, 1, 0, 0, -1, 0);
    fn_801C28EC(gConsole, sec, "AbsentControlFlag", &o->b21, 1, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "IterationRate", &o->f24, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "GlobalDamping", &o->f28, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "DecayTimeConstant", &o->f2c, 0, 0, -1, 0);
    fn_801C3164(gConsole, sec, "Gravity", &o->gravity, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "DragCoefficient", &o->f3c, 0, 0, -1, 0);
    fn_801C3164(gConsole, sec, "ConstraintDir", &o->v40, 0, 0, -1, 0);
    CConsole_ExecVarFile(gConsole, sec);
    fn_801C1D78(gConsole, sec);
}
