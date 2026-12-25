#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8018E650=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct Props;
extern "C" {
int fn_8018E650(char*, const char*, ...);
void fn_801CDC88(Props*, S32*, const char*, int, int, int, int);
void fn_801CDDE0(Props*, void*, const char*, float, float, float, int);
void fn_801CDC3C(Props*, F32*, const char*, float, float, float, int);
void fn_801CDD8C(Props*, Vec3f*, const char*, float, float, float, float, float, float, float, float, float, int);
void fn_801CDCD0(Props*, S32*, const char*, int, int);
void fn_801CDD18(Props*, char*, const char*, const char*, int, int);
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
fn_801CDC3C(o, rate, "IterationRate", 300.0f, 0.0f, 3000.0f, -1); \
fn_801CDC3C(o, damping, "GlobalDamping", 0.97f, 0.0f, 1.0f, -1); \
fn_801CDD8C(o, gravity, "Gravity", 0.0f, -9.81f, 0.0f, -50.0f, -50.0f, -50.0f, 50.0f, 50.0f, 50.0f, -1); \
fn_801CDCD0(o, interactive, "InteractiveBox", 0, -1); \
fn_801CDD18(o, boxParent, "BoxParent", "", 16, -1); \
fn_801CDD8C(o, boxPos, "BoxLocation", 0.0f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -1); \
fn_801CDD8C(o, boxRot, "BoxOrientation", 0.0f, 0.0f, 0.0f, -1.58f, -1.58f, -1.58f, 1.58f, 1.58f, 1.58f, -1); \
fn_801CDD8C(o, boxSize, "BoxSize", 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, -1); \
fn_801CDC3C(o, scale, "ConstraintScale", 1.0f, 0.0f, 2.0f, -1);
extern "C" void fn_8025A364(Props* o)
{
    if (o->names) delete[] o->names;
    Cloth* c = o->cloth;
    if (c) {
        char name[100];
        for (int i = 0; i < c->count; i++) {
            fn_8018E650(name, "ControlMask%d", i);
            if (c->points[i].mask == 0) fn_801CDC88(o, &c->points[i].mask, name, 4, 0, 31, -1);
            else fn_801CDC88(o, &c->points[i].mask, name, c->points[i].mask, 0, 31, -1);
            fn_8018E650(name, "Mass%d", i);
            fn_801CDDE0(o, &c->points[i].mass, name, 1.0f, 0.0f, 100.0f, -1);
            fn_8018E650(name, "NaturalFrequency%d", i);
            fn_801CDC3C(o, &c->points[i].frequency, name, 6.0f, 0.0f, 50.0f, -1);
            fn_8018E650(name, "DampingFactor%d", i);
            fn_801CDC3C(o, &c->points[i].damping, name, 1.0f, 0.0f, 3.0f, -1);
            fn_8018E650(name, "DragCoefficient%d", i);
            fn_801CDC3C(o, &c->points[i].drag, name, 0.0f, 0.0f, 5.0f, -1);
        }
        SHARED(&c->rate, &c->damping, &c->gravity, &c->interactive, c->boxParent, &c->boxPos, &c->boxRot, &c->boxSize, &c->scale);
    } else {
        o->cloth = 0;
        o->names = 0;
        SHARED(&o->rate, &o->damping, &o->gravity, &o->interactive, o->boxParent, &o->boxPos, &o->boxRot, &o->boxSize, &o->scale);
    }
}
