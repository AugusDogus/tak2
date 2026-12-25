// ppcdiff-run: PPC_POKE=a1+0x758=0x66 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=3
// ppcdiff-run: PPC_POKE=a1+0x758=0x5f
// ppcdiff-run: PPC_POKE=a1+0x758=0x57 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=3 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x55 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x758=0x56
// ppcdiff-run: PPC_POKE=a1+0x758=0x67 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x67 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=4 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x5f PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=4 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x758=2 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x5e PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=1 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=4
// ppcdiff-run: PPC_POKE=a1+0x758=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=1 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x57
// ppcdiff-run: PPC_POKE=a1+0x758=0x56 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x56 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x5f PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x56 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x758=0x65 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x758=3 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Obj {
    char pad0[0x34]; Vec3f pos; char pad40[0x24]; Vec3f vel; char pad70[0x398]; S32 id; char pad40c[0x34c]; S32 fx;
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
Obj* fn_80099AD4(void*, int, Vec3f, int);
Obj* fn_80099780(const char*, const char*, const char*, const char*, const Vec3f&, int, float);
void fn_8009BF00(Vec3f*, const Vec3f&, int, int, float);
float fn_8020CB98(float, float);      // random in [a, b]
int fn_80206B40(Obj*, const Vec3f&, float, float, int);
void fn_8020B5C8(Obj*, int);
void fn_802052A4(Obj*, float);
int fn_80205190(Obj*, float);
int fn_802053BC(Obj*, float);
int fn_801E4CF0(Obj*, float);
void fn_8009A874(Obj*, int);
}

static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
#define JITTER(d, c, lo, hi) { float t = c; t += fn_8020CB98(lo, hi); d = t; }   // d = c + random
static inline Vec3f& Self(Vec3f& v) { return v; }
// Death/impact effects of an object, chosen by its kind (+0x758): single burst (0x55), spawned
// effect objects at the object (0x57, 0x67, 0x65), and the random scatter loops (0x5e, 0x5f).
extern "C" void fn_8008F3E8(Obj* p)
{
    Obj* o;
    switch (p->fx) {
    case 0x55: {
        Vec3f v; Zero(v); SetY(v, 4.0f);
        fn_8009BF00(&p->pos, v, p->id, -1, 10.0f);
        break;
    }
    case 0x57: {
        Vec3f v; Zero(v); SetY(v, 8.0f);
        o = fn_80099AD4(::operator new(0x648), 5, p->pos, p->id);
        o->vel = v;
        break;
    }
    case 0x67: {
        Vec3f v; Zero(v); SetY(v, 8.0f);
        o = fn_80099AD4(::operator new(0x648), 0xd, p->pos, p->id);
        o->vel = v;
        break;
    }
    case 0x5e: {
        Vec3f v;
        const Vec3f& pos = p->pos;
        Vec3f q = pos;
        Zero(v); SetY(v, 3.0f);
        q.y = pos.y + 0.1f;
        for (int i = 0; i < 4; i++) {
            JITTER(q.x, q.x, -0.5f, 0.5f);
            JITTER(q.z, q.z, -0.5f, 0.5f);
            float yaw = fn_8020CB98(-3.0f, 3.0f);
            Obj* n = fn_80099780("ALCMY_Animal", "ALCMY_Animal", "", "", q, p->id, yaw);
            if (!n) return;
            Vec3f w;
            w.x = fn_8020CB98(0.75f, 1.25f);
            w.y = fn_8020CB98(0.75f, 1.25f);
            w.z = fn_8020CB98(0.75f, 1.25f);
            fn_80206B40(n, w, 0.01f, 0.0f, 0);
            fn_8020B5C8(n, 1);
            fn_802052A4(n, 0.5f);
        }
        break;
    }
    case 0x5f: {
        Vec3f v;
        Vec3f q = p->pos;
        Zero(v); SetY(v, 3.0f);
        for (int i = 0; i < 5; i++) {
            o = fn_80099AD4(::operator new(0x648), 0xa, q, p->id);
            if (!o) return;
            o->vel = v;
            fn_8020B5C8(o, 1);
            fn_80205190(o, 0.5f);
            fn_802052A4(o, 0.5f);
            fn_802053BC(o, 0.5f);
            fn_801E4CF0(o, 0.1f);
            switch (i) {
            case 0:
                JITTER(q.x, p->Pos().x, 0.1f, 0.75f);
                JITTER(Self(v).y, Self(v).y, 0.0f, 1.5f);
                break;
            case 1:
                JITTER(q.x, p->Pos().x, -0.75f, 0.1f);
                JITTER(Self(v).y, Self(v).y, 0.0f, 1.5f);
                break;
            case 2:
                q.x = p->Pos().x;
                JITTER(q.z, p->Pos().z, -0.75f, 0.1f);
                JITTER(Self(v).y, Self(v).y, 0.0f, 1.5f);
                break;
            case 3:
                JITTER(q.z, p->Pos().z, 0.1f, 0.75f);
                JITTER(Self(v).y, Self(v).y, 0.0f, 1.5f);
                break;
            }
        }
        break;
    }
    case 0x65: {
        Vec3f v; Zero(v); SetY(v, 3.0f);
        v.x = fn_8020CB98(-3.0f, 3.0f);
        Self(v).z = fn_8020CB98(-3.0f, 3.0f);
        Vec3f q = p->pos;
        q.y += 1.0f;
        o = fn_80099AD4(::operator new(0x648), 0xb, q, p->id);
        if (!o) return;
        o->vel = v;
        fn_8009A874(o, 0);
        fn_802052A4(o, 0.5f);
        fn_801E4CF0(o, 0.1f);
        break;
    }
    }
}
