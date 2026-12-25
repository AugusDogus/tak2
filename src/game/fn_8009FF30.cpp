#include "port/types.h"
// ppcdiff_c: frange=2
#include "math/vec.h"
struct Settings;
extern "C" {
extern GP(Settings) lbl_804056A0;                // settings file reader
char* fn_80190DEC(char*, const char*);   // strcpy
char* fn_80190CB4(char*, const char*);   // strcat
char* fn_80191044(char*, const char*, unsigned);   // strncpy
int fn_801C1D78(Settings*, const char* sec);
int fn_801C211C(Settings*, const char* sec, const char* parent);
int fn_801C2AE0(float, Settings*, const char* sec, const char* key, F32* out, int, int, int, int);   // out a4=1
int fn_801C2EC4(Settings*, const char* sec, const char* key, S32* out, int, int, int);               // out a4=1
int fn_801C3164(Settings*, const char* sec, const char* key, Vec3f* out, int, int, int, int);        // out a4=3
int fn_801C307C(Settings*, const char* sec, const char* key, char* out, int, int, int, int);         // out a4=4
int fn_801C239C(Settings*, const char* sec);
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
    fn_80190DEC(p->name, name);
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
    fn_80191044(p->touchedSound, "plants", 15);
    if (prefix && prefix[0]) {
        fn_80190DEC(parent, prefix);
        fn_80190CB4(parent, p->name);
    } else {
        fn_80190DEC(parent, p->name);
    }
    char* sec = p->name;
    fn_801C1D78(lbl_804056A0, sec);
    fn_801C211C(lbl_804056A0, sec, parent);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "IterationRate", &p->iterationRate.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "GlobalDamping", &p->globalDamping.cur, 0, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, sec, "FreeSwinging", &p->freeSwinging.cur, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "BaseMass", &p->baseMass.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "TipMass", &p->tipMass.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "BaseNatFreq", &p->baseNatFreq.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "TipNatFreq", &p->tipNatFreq.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "BaseDampFact", &p->baseDampFact.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "TipDampFact", &p->tipDampFact.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "BaseDragCoeff", &p->baseDragCoeff.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "TipDragCoeff", &p->tipDragCoeff.cur, 0, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, sec, "BoxActive", &p->boxActive.cur, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, sec, "BoxDisplay", &p->boxDisplay.cur, 0, -1, 0);
    fn_801C3164(lbl_804056A0, sec, "BoxLocation", &p->boxLocation.cur, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, sec, "BoxRotation", &p->boxRotation.cur, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, sec, "BoxExtent", &p->boxExtent.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "OBBInflateTime", &p->obbInflateTime.cur, 0, 0, -1, 0);
    fn_801C2AE0(1.0f, lbl_804056A0, sec, "ConstraintScale", &p->constraintScale.cur, 0, 0, -1, 0);
    fn_801C307C(lbl_804056A0, sec, "TouchedSound", p->touchedSound, 15, 0, -1, 0);
    fn_801C239C(lbl_804056A0, sec);
    fn_801C1D78(lbl_804056A0, sec);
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
