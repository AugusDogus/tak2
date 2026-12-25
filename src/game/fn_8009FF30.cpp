#include "port/types.h"
#include "math/vec.h"
struct Settings;
extern "C" {
extern GP(Settings) gConsole;                // settings file reader
char* strcpy(char*, const char*);   // strcpy
char* strcat(char*, const char*);   // strcat
char* strncpy(char*, const char*, unsigned);   // strncpy
int fn_801C1D78(Settings*, const char* sec);
int fn_801C211C(Settings*, const char* sec, const char* parent);
int CConsole_BindFloat(float, Settings*, const char* sec, const char* key, F32* out, int, int, int, int);   // out a4=1
int VarBool__Create(Settings*, const char* sec, const char* key, S32* out, int, int, int);               // out a4=1
int fn_801C3164(Settings*, const char* sec, const char* key, Vec3f* out, int, int, int, int);        // out a4=3
int fn_801C307C(Settings*, const char* sec, const char* key, char* out, int, int, int, int);         // out a4=4
int CConsole_ExecVarFile(Settings*, const char* sec);
}
// A value and the copy it had when it was last applied.
struct FloatParam { F32 cur, old; };
struct IntParam { S32 cur, old; };
struct VecParam { Vec3f cur, old; };
struct PlantParams {
    char p0[0xc];
    char name[16];
    FloatParam iterationRate;    // 0x1c
    FloatParam globalDamping;
    IntParam freeSwinging;       // 0x2c
    FloatParam baseMass, tipMass;
    FloatParam baseNatFreq, tipNatFreq;    // 0x44
    FloatParam baseDampFact, tipDampFact;  // 0x54
    FloatParam baseDragCoeff, tipDragCoeff; // 0x64
    IntParam boxActive, boxDisplay;        // 0x74
    VecParam boxLocation, boxRotation, boxExtent;  // 0x84, 0x9c, 0xb4
    FloatParam obbInflateTime, constraintScale;    // 0xcc
    char touchedSound[16];       // 0xdc
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Load the property set of preset `name` (optionally prefixed by `prefix`) from the settings file into p; the second
// copy of each value is the "previous" value.
extern "C" void fn_8009FF30(PlantParams* p, char* name, char* prefix)
{
    PORT_TEMP0(char, parent[128]);
    strcpy(p->name, name);
    p->iterationRate.cur = 300.0f;
    p->globalDamping.cur = 1.0f;
    p->freeSwinging.cur = 0;
    p->baseMass.cur = 1.0f;
    p->tipMass.cur = 1.0f;
    p->baseNatFreq.cur = 10.0f;
    p->tipNatFreq.cur = 10.0f;
    p->baseDampFact.cur = 1.0f;
    p->tipDampFact.cur = 1.0f;
    p->baseDragCoeff.cur = 0.1f;
    p->tipDragCoeff.cur = 0.1f;
    p->boxActive.cur = 0;
    p->boxDisplay.cur = 0;
    Zero(p->boxLocation.cur);
    Zero(p->boxRotation.cur);
    p->boxExtent.cur.Set(0.5f, 0.5f, 0.5f);
    p->obbInflateTime.cur = 0.5f;
    p->constraintScale.cur = 1.0f;
    strncpy(p->touchedSound, "plants", 15);
    if (prefix && prefix[0]) {
        strcpy(parent, prefix);
        strcat(parent, p->name);
    } else {
        strcpy(parent, p->name);
    }
    char* sec = p->name;
    fn_801C1D78(gConsole, sec);
    fn_801C211C(gConsole, sec, parent);
    CConsole_BindFloat(1.0f, gConsole, sec, "IterationRate", &p->iterationRate.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "GlobalDamping", &p->globalDamping.cur, 0, 0, -1, 0);
    VarBool__Create(gConsole, sec, "FreeSwinging", &p->freeSwinging.cur, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "BaseMass", &p->baseMass.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "TipMass", &p->tipMass.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "BaseNatFreq", &p->baseNatFreq.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "TipNatFreq", &p->tipNatFreq.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "BaseDampFact", &p->baseDampFact.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "TipDampFact", &p->tipDampFact.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "BaseDragCoeff", &p->baseDragCoeff.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "TipDragCoeff", &p->tipDragCoeff.cur, 0, 0, -1, 0);
    VarBool__Create(gConsole, sec, "BoxActive", &p->boxActive.cur, 0, -1, 0);
    VarBool__Create(gConsole, sec, "BoxDisplay", &p->boxDisplay.cur, 0, -1, 0);
    fn_801C3164(gConsole, sec, "BoxLocation", &p->boxLocation.cur, 0, 0, -1, 0);
    fn_801C3164(gConsole, sec, "BoxRotation", &p->boxRotation.cur, 0, 0, -1, 0);
    fn_801C3164(gConsole, sec, "BoxExtent", &p->boxExtent.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "OBBInflateTime", &p->obbInflateTime.cur, 0, 0, -1, 0);
    CConsole_BindFloat(1.0f, gConsole, sec, "ConstraintScale", &p->constraintScale.cur, 0, 0, -1, 0);
    fn_801C307C(gConsole, sec, "TouchedSound", p->touchedSound, 15, 0, -1, 0);
    CConsole_ExecVarFile(gConsole, sec);
    fn_801C1D78(gConsole, sec);
    p->iterationRate.old = p->iterationRate.cur;
    p->globalDamping.old = p->globalDamping.cur;
    p->freeSwinging.old = p->freeSwinging.cur;
    p->baseMass.old = p->baseMass.cur;
    p->tipMass.old = p->tipMass.cur;
    p->baseNatFreq.old = p->baseNatFreq.cur;
    p->tipNatFreq.old = p->tipNatFreq.cur;
    p->baseDampFact.old = p->baseDampFact.cur;
    p->tipDampFact.old = p->tipDampFact.cur;
    p->baseDragCoeff.old = p->baseDragCoeff.cur;
    p->tipDragCoeff.old = p->tipDragCoeff.cur;
    p->boxActive.old = p->boxActive.cur;
    p->boxDisplay.old = p->boxDisplay.cur;
    p->boxLocation.old = p->boxLocation.cur;
    p->boxRotation.old = p->boxRotation.cur;
    p->boxExtent.old = p->boxExtent.cur;
    p->obbInflateTime.old = p->obbInflateTime.cur;
    p->constraintScale.old = p->constraintScale.cur;
}
