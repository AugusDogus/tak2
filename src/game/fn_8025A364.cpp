#include "port/types.h"
#include "math/vec.h"
struct Props;
extern "C" {
int sprintf(char*, const char*, ...);
void DataVarInt(Props*, S32*, const char*, int, int, int, int);
void DynamicBoneChainParams__RegisterRealVariable(Props*, void*, const char*, float, float, float, int);
void CTuningSet_BindFloat(Props*, F32*, const char*, float, float, float, int);
void TuningTable__AddVector(Props*, Vec3f*, const char*, float, float, float, float, float, float, float, float, float, int);
void DataVarBool(Props*, S32*, const char*, int, int);
void TuningTable__AddString(Props*, char*, const char*, const char*, int, int);
}
struct Point {
    S32 id;
    S32 mask;
    char pad8[0x54 - 8];
    F32 mass, invMass;
    F32 frequency, damping, drag;
    S32 f68;
};
struct Cloth {
    char pad0[8];
    S32 count;
    char padc[0x3c - 0xc];
    GP(Point) points;
    F32 rate, damping;
    Vec3f gravity;
    char pad54[0x78 - 0x54];
    S32 interactive;
    char boxParent[0x10];
    Vec3f boxPos, boxRot;
    char pada4[0xe8 - 0xa4];
    Vec3f boxSize;
    char padf4[0x178 - 0xf4];
    F32 scale;
};
// Property sheet of a cloth; without one it edits its own copies.
struct Props {
    char pad0[0x24];
    GP(Cloth) cloth;
    GP(char) names;
    F32 rate, damping;
    Vec3f gravity;
    S32 interactive;
    char boxParent[0x10];
    Vec3f boxPos, boxRot, boxSize;
    F32 scale;
};
// The entries both kinds of sheet share.
#define SHARED(rate, damping, gravity, interactive, boxParent, boxPos, boxRot, boxSize, scale) \
CTuningSet_BindFloat(o, rate, "IterationRate", 300.0f, 0.0f, 3000.0f, -1); \
CTuningSet_BindFloat(o, damping, "GlobalDamping", 0.97f, 0.0f, 1.0f, -1); \
TuningTable__AddVector(o, gravity, "Gravity", 0.0f, -9.81f, 0.0f, -50.0f, -50.0f, -50.0f, 50.0f, 50.0f, 50.0f, -1); \
DataVarBool(o, interactive, "InteractiveBox", 0, -1); \
TuningTable__AddString(o, boxParent, "BoxParent", "", 16, -1); \
TuningTable__AddVector(o, boxPos, "BoxLocation", 0.0f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -1); \
TuningTable__AddVector(o, boxRot, "BoxOrientation", 0.0f, 0.0f, 0.0f, -1.58f, -1.58f, -1.58f, 1.58f, 1.58f, 1.58f, -1); \
TuningTable__AddVector(o, boxSize, "BoxSize", 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, -1); \
CTuningSet_BindFloat(o, scale, "ConstraintScale", 1.0f, 0.0f, 2.0f, -1);
extern "C" void fn_8025A364(Props* o)
{
    if (o->names) delete[] o->names;
    Cloth* c = o->cloth;
    if (c) {
        char name[100];
        for (int i = 0; i < c->count; i++) {
            sprintf(name, "ControlMask%d", i);
            if (c->points[i].mask == 0) DataVarInt(o, &c->points[i].mask, name, 4, 0, 31, -1);
            else DataVarInt(o, &c->points[i].mask, name, c->points[i].mask, 0, 31, -1);
            sprintf(name, "Mass%d", i);
            DynamicBoneChainParams__RegisterRealVariable(o, &c->points[i].mass, name, 1.0f, 0.0f, 100.0f, -1);
            sprintf(name, "NaturalFrequency%d", i);
            CTuningSet_BindFloat(o, &c->points[i].frequency, name, 6.0f, 0.0f, 50.0f, -1);
            sprintf(name, "DampingFactor%d", i);
            CTuningSet_BindFloat(o, &c->points[i].damping, name, 1.0f, 0.0f, 3.0f, -1);
            sprintf(name, "DragCoefficient%d", i);
            CTuningSet_BindFloat(o, &c->points[i].drag, name, 0.0f, 0.0f, 5.0f, -1);
        }
        SHARED(&c->rate, &c->damping, &c->gravity, &c->interactive, c->boxParent, &c->boxPos, &c->boxRot, &c->boxSize, &c->scale);
    } else {
        o->cloth = 0;
        o->names = 0;
        SHARED(&o->rate, &o->damping, &o->gravity, &o->interactive, o->boxParent, &o->boxPos, &o->boxRot, &o->boxSize, &o->scale);
    }
}
