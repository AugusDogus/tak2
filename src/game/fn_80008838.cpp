#include "port/types.h"
// ppcdiff: vfill=3
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=0.5,fn_802AB6B8=7.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=100,fn_802AB6B8=7.0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=100 PPC_FEWVALS=2
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=0.5 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=100,V@00003333=0.01
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x14 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=100
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x28 PPC_RET=fn_802AB650=0,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=100 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x29 PPC_RET=fn_802AB650=0,fn_8026BB24=1 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x3333,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=5 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=0.1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0 PPC_RET=fn_802AB650=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const float lbl_8034591C[], lbl_80345920[], lbl_80345924[], lbl_80345928[], lbl_8034592C[];
extern float lbl_80406F68, lbl_80406F6C;
char* fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
int fn_8026BB24(void*);        // path is closed
float fn_8026BB1C(void*);      // path length
float fn_8018C24C(float, float);
}
// Path object: vptr at +0x14.
struct Path {
    char pad[0x14];
    virtual void p0();
    virtual Vec3f Point(float t);        // +0x10
    virtual Vec3f Tangent(float t);      // +0x18
    virtual float Nearest(Vec3f* p);     // +0x20
};
// Path follower sub-object at actor+0x40c (vptr at +0xa0).
struct Follower {
    char pad[0xa0];
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10();
    virtual void p11();
    virtual void SetParam(float t);      // +0x68
};

static inline float Atan2(float y, float x) {
    float z = lbl_80345924[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_80345920[0];
        return -lbl_80406F68 * lbl_80345920[0];
    }
    return fn_8018C24C(y, x);
}

// Script: snap actor to its path and return the heading to travel (arg0 = object to head
// towards, or none). Sets the type's reverse flag in +0x80->+0x104 when moving backwards.
extern "C" void fn_80008838(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    char* tgt = fn_802AB650(a, b);
    Vec3f aim;
    if (tgt) {
        aim = F(Vec3f, tgt, 0x34);
    } else {
        const Mtx33& r = F(Mtx33, self, 0x40);
        Vec3f fwd(r.m[6], r.m[7], r.m[8]);
        aim = F(Vec3f, self, 0x34) - fwd;
    }
    Follower* f = &F(Follower, self, 0x40c);
    Path* path = F(Path*, f, 0x4);
    if (!path) {
        fn_802AB5A4(a, b, F(float, self, 0x2a4));
        return;
    }
    Vec3f& pos = F(Vec3f, self, 0x34);
    unsigned flag = 0;
    float t;
    {
        Vec3f q = pos;
        t = path->Nearest(&q);
    }
    f->SetParam(t);
    {
        Vec3f q = path->Point(t);
        pos = q;
    }
    Vec3f p = path->Tangent(t);
    switch (F(int, self, 0x1fc)) {
    case 0x15: flag = 8; break;
    case 0x14: case 0x29: flag = 0x20; break;
    case 0x28: flag = 0x10; break;
    }
    int has = tgt != 0;
#define FLAGS F(unsigned, F(char*, self, 0x80), 0x104)
    if (has && !fn_8026BB24(path) &&
        (t < lbl_8034591C[0] || !(t <= fn_8026BB1C(path) - lbl_8034591C[0]))) {
        // near an end of an open path: head for the farther end
        if (!(t >= fn_8026BB1C(path) - t)) FLAGS &= ~flag;
        else FLAGS |= flag;
    } else if (!fn_8026BB24(path) && !(t >= lbl_80345920[0])) {
        FLAGS &= ~flag;
    } else if (!fn_8026BB24(path) && t > fn_8026BB1C(path) - lbl_80345920[0]) {
        FLAGS |= flag;
    } else {
        Vec3f d = F(Vec3f, self, 0x34) - aim;
        if (!((p * d).Ref().Sum() < lbl_80345924[0])) FLAGS &= ~flag;
        else FLAGS |= flag;
    }
#undef FLAGS
    float h = Atan2(p.x, p.z);
    if (F(unsigned, F(char*, self, 0x80), 0x104) & flag) {
        h += lbl_80406F68;
        if (h > lbl_80345928[0] || !(h >= lbl_8034592C[0])) h = lbl_80345924[0];
        float pi = lbl_80406F68;
        while (h < -pi) h += lbl_80406F6C;
        while (h > pi) h -= lbl_80406F6C;
    }
    fn_802AB5A4(a, b, h);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=0.5,fn_802AB6B8=7.0 PPC_AFTER=V@00002222:a1+0=0;V@00002222:a1+4=0;V@00002222:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=0.5,fn_802AB6B8=7.0 PPC_AFTER=V@00002222:a1+0=0x3f800000;V@00002222:a1+4=0;V@00002222:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0 PPC_RETF=fn_8026BB1C=0.5,fn_802AB6B8=7.0 PPC_AFTER=V@00002222:a1+0=0xbf800000;V@00002222:a1+4=0;V@00002222:a1+8=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0,fn_8026BB24=0,fn_802AB650=0x92800000 PPC_RETF=fn_8026BB1C=0.5,fn_802AB6B8=7.0 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500410=0x92600000,0x92600014=0x92700000,0x92700010=0,0x92700014=0x1111,0x92700018=0,0x9270001c=0x2222,0x92700020=0,0x92700024=0x802AB6B8,0x92500080=0x92510000,0x92510104=0xff,0x925001fc=0x15 PPC_RET=fn_802AB650=0x92800000,fn_8026BB24=0,fn_8026BB24=0,fn_802AB650=0x92800000 PPC_RETF=fn_8026BB1C=0.5,fn_802AB6B8=7.0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
