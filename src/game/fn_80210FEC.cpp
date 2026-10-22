#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-sweep: prange=0x9200005c:0:5 PPC_ARGS=a1=0x92000000,a2=0 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=a1+0x10=0x92100000,0x80405750=0x92200000,0x92200034=0x92200100,0x9220010c=0,0x92200110=0xffffffff,0x9220000c=0x100000,0x92200004=0x92300000
// ppcdiff-sweep: prange=0x9200005c:0:5 PPC_ARGS=a1=0x92000000,a2=0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a1+0x10=0x92100000,0x80405750=0x92200000,0x92200034=0x92200100,0x9220010c=0,0x92200110=0xffffffff,0x9220000c=0x100000,0x92200004=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=a1+0x10=0x92100000
#include "game/vtab.h"
#include "math/vec.h"
#include "game/segquery.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_8002E9AC(void*, int);      // query dtor
extern F32 lbl_80405710, lbl_80405714, lbl_80405720, lbl_80405724;
extern F32 lbl_8037EF34[], lbl_8037EF38[];
}
struct V3 { F32 x, y, z; };
// Tracked target (vptr at +0x30): slot 10 returns its focus point.
struct Tgt {
    char pad[0x30];
    virtual void t0(); VS8(a) VS1(b)
    virtual V3* Focus();                 // slot 10
};
// Camera (vptr at +0xc): slot 5 = Reset(int).
struct CamV { char pad[0xc]; virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void Reset(int); };

// Third-person camera placement: follows the target T[0x10] (focus point + offset along one axis of its frame chosen by mode
// T[0x5c], scaled and lifted), then checks the line target->camera for obstructions and cycles the mode on a hit. A given position
// (flag != 0) is just copied to T+0x2c.
extern "C" void fn_80210FEC(char* T, V3* given) {
    Tgt* tgt = F(Tgt*, T, 0x10);
    V3* f = tgt->Focus();
    F(V3, T, 0x44) = *f;
    F(float, T, 0x14) = lbl_80405714;
    F(float, T, 0x18) = lbl_80405710;
    F(float, T, 0x1c) = lbl_8037EF34[0];
    F(int, T, 0x78) = 0;
    char* mat = (char*)F(Tgt*, T, 0x10) + 0x40;
    float k = lbl_80405720;
    PORT_TEMP0(V3, v8);
    v8.x = F(float, mat, 0x18); v8.z = F(float, mat, 0x20); v8.y = F(float, mat, 0x1c);
    F(V3, T, 0x50) = v8;
    PORT_TEMP0(V3, v18);
    v18.x = F(float, T, 0x50) * k; v18.y = F(float, T, 0x54) * k; v18.z = F(float, T, 0x58) * k;
    F(V3, T, 0x50) = v18;
    v8 = v18;
    V3* f2 = F(Tgt*, T, 0x10)->Focus();
    PORT_TEMP0(V3, q);
    q.x = F(float, T, 0x50) + f2->x; q.y = F(float, T, 0x54) + f2->y; q.z = F(float, T, 0x58) + f2->z;
    F(V3, T, 0x50) = q;
    v8 = q;
    F(float, T, 0x54) = F(float, T, 0x54) + lbl_80405724;
    F(float, T, 0x58) = q.z;
    if (given) {
        F(V3, T, 0x2c) = *given;
        return;
    }
    char* t = F(char*, T, 0x10);
    char* m = t + 0x40;
    int mode = F(int, T, 0x5c);
    PORT_TEMP0(V3, w);
    if (mode == 2) {
        w.x = F(float, m, 0x18); w.y = F(float, m, 0x1c); w.z = F(float, m, 0x20);
    } else if (mode == 3) {
        w.x = -F(float, t, 0x40); w.y = -F(float, m, 4); w.z = -F(float, m, 8);
    } else if (mode == 4) {
        w.x = F(float, t, 0x40); w.y = F(float, m, 4); w.z = F(float, m, 8);
    } else {
        w.x = -F(float, m, 0x18); w.y = -F(float, m, 0x1c); w.z = -F(float, m, 0x20);
    }
    v8 = w;
    float s = lbl_80405710;
    PORT_TEMP0(V3, d);
    d.y = v8.y * s; d.x = v8.x * s; d.z = v8.z * s;
    v8.y = d.y;
    v8.x = d.x;
    d.y = d.y + lbl_80405714;
    v8.y = d.y;
    v8.z = d.z;
    V3* f3 = F(Tgt*, T, 0x10)->Focus();
    PORT_TEMP0(V3, c);
    c.x = f3->x + v8.x; c.y = f3->y + v8.y; c.z = f3->z + v8.z;
    char* cam = T + 0x2c;
    F(float, cam, 0) = c.x;
    F(float, cam, 8) = c.z;
    F(float, cam, 4) = c.y;
    SegPoolReset();
    PORT_TEMP0(RayQuery, rq);
    char* R = (char*)&rq + 0x5c;
    SegQueryInitBase(&rq, lbl_8037EF34[0], lbl_8037EF38[0]);
    F(unsigned, R, 0x1c) = RqIns(F(unsigned, R, 0x1c), lbl_80406FCC, lbl_80406FD8);
    F(int, &rq, 0x14) = lbl_80405BF4;
    char* tt = F(char*, T, 0x10);
    F(V3, R, 4) = F(V3, tt, 0x34);
    PORT_TEMP0(V3, dd);
    dd.x = F(float, cam, 0) - F(float, tt, 0x34);
    dd.y = F(float, cam, 4) - F(float, tt, 0x38);
    dd.z = F(float, cam, 8) - F(float, tt, 0x3c);
    F(V3, R, 0x10) = dd;
    char* hit = SegQueryCast(&rq);
    if (hit) {
        int md = F(int, T, 0x5c);
        if (md != 3) {
            int nm;
            if (md == 2) nm = 4;
            else if (md == 4) nm = 3;
            else nm = 2;
            F(int, T, 0x5c) = nm;
            ((CamV*)T)->Reset(0);
        }
    }
    fn_8002E9AC(&rq, 2);
}
