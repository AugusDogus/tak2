#include "port/types.h"
#include "math/vec.h"
struct Script { char pad[0xfc]; S32 loaded; };
struct O { char pad[0x80]; GP(Script) script; char pad84[0x1b0 - 0x84]; S32 f1b0, f1b4; };
extern "C" {
// zeroish=strcasecmp,strcmp
extern char gAttrReader[], gDataPath[];
extern Vec3f lbl_803D5568, lbl_803D5578, lbl_803D5588, lbl_803D5598;   // function-level statics of the four fallback points
extern S32 lbl_80405F94, lbl_80405F98, lbl_80405F9C, lbl_80405FA0;     // and their guards
void fn_801E1DF8(char*, int, int);
void fn_801E1DFC(char*);
void AttribReader_BeginSection(char*, const char*);
char* Attr_ReadString(char*, const char*, const char*);   // config lookup (primary key, fallback key)
int sprintf(char*, const char*, ...);             // sprintf
int strcasecmp(const char*, const char*);            // strcmp (0 = equal)
int strcmp(const char*, const char*);            // strcmp
int fn_801D5A28(char*);
int fn_801CBA50(char*, char*, int, int);
int NamedPoint__FindByName(char*, char*, int);
double atof(char*);                            // atof
int atoi(char*);                               // atoi
void ts_SetVarInt(Script*, int, char*, int);            // set int parameter
void ts_SetVarFloat(Script*, int, char*, float);          // set float parameter
void Script__SetStringVariable(Script*, int, char*, const char*);    // set string parameter
}

// Load an AI object's script parameters from its config: for each of up to 8 parameters read
// type / name / value (ai_parameterN_* with parameterN_* as fallback) and hand the converted value
// to the script object (+0x80). "point" values fall back to fixed positions for "dummy".."dummy3".
extern "C" void fn_80204A28(O* o)
{
    if (o->script->loaded == 0) return;
    fn_801E1DF8(gAttrReader, o->f1b4, o->f1b0);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, "ai_script");
    for (int i = 1; i <= 8; i++) {
        char a[0x38];
        char b[0x38];
        sprintf(a, "ai_parameter%d_type", i);
        sprintf(b, "parameter%d_type", i);
        char* type = Attr_ReadString(gAttrReader, a, b);
        if (!type || !*type || strcmp(type, "None") == 0) continue;
        sprintf(a, "ai_parameter%d_name", i);
        sprintf(b, "parameter%d_name", i);
        char* name = Attr_ReadString(gAttrReader, a, b);
        if (!name || !*name) continue;
        sprintf(a, "ai_parameter%d_value", i);
        sprintf(b, "parameter%d_value", i);
        char* value = Attr_ReadString(gAttrReader, a, b);
        if (!value || !*value) {
            if (strcasecmp(type, "string") == 0) Script__SetStringVariable(o->script, 3, name, "");
            else ts_SetVarInt(o->script, 3, name, 0);
            continue;
        }
        if (strcasecmp(type, "env") == 0) {
            int v = fn_801D5A28(value);
            ts_SetVarInt(o->script, 3, name, v);
        } else if (strcasecmp(type, "instance") == 0) {
            int v = fn_801CBA50(gDataPath, value, 0, 0);
            ts_SetVarInt(o->script, 3, name, v);
        } else if (strcasecmp(type, "point") == 0) {
            Vec3f* p = PORT_PTR(Vec3f, NamedPoint__FindByName(gDataPath, value, 0));
            if (strcmp(value, "dummy") == 0 && !p) {
                if (!lbl_80405F94) lbl_80405F94 = 1;
                lbl_803D5568.Set(10.0f, 10.0f, 0.0f);
                p = &lbl_803D5568;
            }
            if (strcmp(value, "dummy1") == 0 && !p) {
                if (!lbl_80405F98) lbl_80405F98 = 1;
                lbl_803D5578.Set(14.83f, -2.34f, -98.0f);
                p = &lbl_803D5578;
            }
            if (strcmp(value, "dummy2") == 0 && !p) {
                if (!lbl_80405F9C) lbl_80405F9C = 1;
                lbl_803D5588.Set(19.4f, -2.36f, -87.0f);
                p = &lbl_803D5588;
            }
            if (strcmp(value, "dummy3") == 0 && !p) {
                if (!lbl_80405FA0) lbl_80405FA0 = 1;
                lbl_803D5598.Set(34.4f, 7.0f, -85.4f);
                p = &lbl_803D5598;
            }
            ts_SetVarInt(o->script, 3, name, (int)PORT_ADDR(p));
        } else if (strcasecmp(type, "float") == 0) {
            ts_SetVarFloat(o->script, 3, name, (float)atof(value));
        } else if (strcasecmp(type, "int") == 0) {
            ts_SetVarInt(o->script, 3, name, atoi(value));
        } else if (strcasecmp(type, "string") == 0) {
            Script__SetStringVariable(o->script, 3, name, value);
        }
    }
}
