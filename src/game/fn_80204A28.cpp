// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Script { char pad[0xfc]; S32 loaded; };
struct O { char pad[0x80]; GP(Script) script; char pad84[0x1b0 - 0x84]; S32 f1b0, f1b4; };
extern "C" {
// zeroish=fn_80190C20,fn_80190D44
extern char lbl_803D55F4[], lbl_803D53E4[];
extern Vec3f lbl_803D5568, lbl_803D5578, lbl_803D5588, lbl_803D5598;   // function-level statics of the four fallback points
extern S32 lbl_80405F94, lbl_80405F98, lbl_80405F9C, lbl_80405FA0;     // and their guards
void fn_801E1DF8(char*, int, int);
void fn_801E1DFC(char*);
void fn_801E1E00(char*, const char*);
char* fn_801E1E58(char*, const char*, const char*);   // config lookup (primary key, fallback key)
int fn_8018E650(char*, const char*, ...);             // sprintf
int fn_80190C20(const char*, const char*);            // strcmp (0 = equal)
int fn_80190D44(const char*, const char*);            // strcmp
int fn_801D5A28(char*);
int fn_801CBA50(char*, char*, int, int);
int fn_801CC020(char*, char*, int);
double fn_8018F6F8(char*);                            // atof
int fn_8018F71C(char*);                               // atoi
void fn_802AB940(Script*, int, char*, int);            // set int parameter
void fn_802AB988(Script*, int, char*, float);          // set float parameter
void fn_802AB9CC(Script*, int, char*, const char*);    // set string parameter
}

// Load an AI object's script parameters from its config: for each of up to 8 parameters read
// type / name / value (ai_parameterN_* with parameterN_* as fallback) and hand the converted value
// to the script object (+0x80). "point" values fall back to fixed positions for "dummy".."dummy3".
extern "C" void fn_80204A28(O* o)
{
    if (o->script->loaded == 0) return;
    fn_801E1DF8(lbl_803D55F4, o->f1b4, o->f1b0);
    fn_801E1DFC(lbl_803D55F4);
    fn_801E1E00(lbl_803D55F4, "ai_script");
    for (int i = 1; i <= 8; i++) {
        char a[0x38];
        char b[0x38];
        fn_8018E650(a, "ai_parameter%d_type", i);
        fn_8018E650(b, "parameter%d_type", i);
        char* type = fn_801E1E58(lbl_803D55F4, a, b);
        if (!type || !*type || fn_80190D44(type, "None") == 0) continue;
        fn_8018E650(a, "ai_parameter%d_name", i);
        fn_8018E650(b, "parameter%d_name", i);
        char* name = fn_801E1E58(lbl_803D55F4, a, b);
        if (!name || !*name) continue;
        fn_8018E650(a, "ai_parameter%d_value", i);
        fn_8018E650(b, "parameter%d_value", i);
        char* value = fn_801E1E58(lbl_803D55F4, a, b);
        if (!value || !*value) {
            if (fn_80190C20(type, "string") == 0) fn_802AB9CC(o->script, 3, name, "");
            else fn_802AB940(o->script, 3, name, 0);
            continue;
        }
        if (fn_80190C20(type, "env") == 0) {
            int v = fn_801D5A28(value);
            fn_802AB940(o->script, 3, name, v);
        } else if (fn_80190C20(type, "instance") == 0) {
            int v = fn_801CBA50(lbl_803D53E4, value, 0, 0);
            fn_802AB940(o->script, 3, name, v);
        } else if (fn_80190C20(type, "point") == 0) {
            Vec3f* p = PORT_PTR(Vec3f, fn_801CC020(lbl_803D53E4, value, 0));
            if (fn_80190D44(value, "dummy") == 0 && !p) {
                if (!lbl_80405F94) lbl_80405F94 = 1;
                lbl_803D5568.Set(10.0f, 10.0f, 0.0f);
                p = &lbl_803D5568;
            }
            if (fn_80190D44(value, "dummy1") == 0 && !p) {
                if (!lbl_80405F98) lbl_80405F98 = 1;
                lbl_803D5578.Set(14.83f, -2.34f, -98.0f);
                p = &lbl_803D5578;
            }
            if (fn_80190D44(value, "dummy2") == 0 && !p) {
                if (!lbl_80405F9C) lbl_80405F9C = 1;
                lbl_803D5588.Set(19.4f, -2.36f, -87.0f);
                p = &lbl_803D5588;
            }
            if (fn_80190D44(value, "dummy3") == 0 && !p) {
                if (!lbl_80405FA0) lbl_80405FA0 = 1;
                lbl_803D5598.Set(34.4f, 7.0f, -85.4f);
                p = &lbl_803D5598;
            }
            fn_802AB940(o->script, 3, name, (int)PORT_ADDR(p));
        } else if (fn_80190C20(type, "float") == 0) {
            fn_802AB988(o->script, 3, name, (float)fn_8018F6F8(value));
        } else if (fn_80190C20(type, "int") == 0) {
            fn_802AB940(o->script, 3, name, fn_8018F71C(value));
        } else if (fn_80190C20(type, "string") == 0) {
            fn_802AB9CC(o->script, 3, name, value);
        }
    }
}
