// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1 PPC_POKE=a1+0x18=0x81000000,0x8100001c=0xf,0x81000020=0x3f000000,0x81000024=0x3fc00000,a1+0x1c=0x82000000,0x82000008=0x83000000,0x83000604=2,0x8300060c=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_RANDDATA=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=4 PPC_CMPVALS=1
#include "port/types.h"
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_80231B58(char* box, char* rec, int filter);          // record overlaps the sweep box
char* fn_80232068(char* box, char* obj);                    // next object of a record inside the box
void fn_80235FE8(char* world, char* owner, char* st);       // in a3=2 (begin hit list)
int fn_80235FF8(char* world, char* obj, char* st);          // in a3=2 (report hit, 0 = stop)
void fn_80236398(char* world, char* st);                    // in a2=2 (end)
int fn_80236A28(char* obj, F32* pt);                      // in a2=3
extern unsigned lbl_80406FB4, lbl_80406FB8, lbl_80406FD0;
extern GP(char) lbl_803A81F4[];
extern F32 lbl_8037F7BC[];
}
struct V3 { F32 x, y, z; };
struct S2 { S32 x, y; };

// Is the record's type mask accepted by the cell filter (cell[0][0])?
static inline bool Accepts(char* cell, int idx) {
    char* mask = F(char*, F(char*, cell, 0), 0);
    return (F(unsigned, cell, idx * 0x30 + 4) & (unsigned)mask) != 0;
}

// Sweeps a segment (query T+0x18: start +4, dir +0x10, t range +0x20/+0x24, mode flags +0x1c) through the cells of the world
// T+0x1c: an iterator in T (+0x4c cell, +0x50 filter, +0x54 cell copy, +0x58 record index, +0x5c/+0x68 swept box) walks cells
// (next at +0x60c, record count +0x604, 0x30-byte records) and their records' objects; every object whose plane test passes
// is reported through fn_80236A28/fn_80235FF8.
extern "C" void fn_80228C34(char* T) {
    char* Q = F(char*, T, 0x18);
    PORT_TEMP0(V3, v8);
    PORT_TEMP0(V3, tmp);
    {
        float l0 = F(float, Q, 0x20);
        PORT_TEMP0(V3, m);
        m.x = F(float, Q, 0x10) * l0; m.y = F(float, Q, 0x14) * l0; m.z = F(float, Q, 0x18) * l0;
        PORT_TEMP0(V3, p);
        p.x = F(float, Q, 4) + m.x; p.y = F(float, Q, 8) + m.y; p.z = F(float, Q, 0xc) + m.z;
        v8 = p;
        float l1 = F(float, Q, 0x24);
        PORT_TEMP0(V3, m1);
        m1.z = F(float, Q, 0x18) * l1; m1.x = F(float, Q, 0x10) * l1; m1.y = F(float, Q, 0x14) * l1;
        PORT_TEMP0(V3, p1);
        p1.x = F(float, Q, 4) + m1.x; p1.z = F(float, Q, 0xc) + m1.z; p1.y = F(float, Q, 8) + m1.y;
        tmp = p1;
        F(V3, T, 0x5c) = p;
        F(V3, T, 0x68) = tmp;
    }
    char* W = F(char*, T, 0x1c);
    F(char*, T, 0x4c) = F(char*, W, 8);
    if (F(char*, T, 0x4c)) {
        do {
            F(int, T, 0x58) = 0;
            F(char*, T, 0x54) = F(char*, T, 0x4c);
            bool found = false;
            while (F(int, T, 0x58) < F(int, F(char*, T, 0x54), 0x604)) {
                char* cell = F(char*, T, 0x54);
                int idx = F(int, T, 0x58);
                if (Accepts(cell, idx) && fn_80231B58(T + 0x5c, cell + idx * 0x30 + 4, F(int, T, 0x50))) { found = true; break; }
                F(int, T, 0x58) = idx + 1;
            }
            if (found) break;
            char* nx = F(char*, F(char*, T, 0x4c), 0x60c);
            F(char*, T, 0x4c) = nx;
        } while (F(char*, T, 0x4c));
    }
    if (F(char*, T, 0x4c) == 0) return;
    PORT_TEMP0(S2, st);
    fn_80235FE8(F(char*, T, 0x1c), F(char*, T, 0), (char*)&st);
    for (;;) {
        // next object
        char* obj = fn_80232068(T + 0x5c, F(char*, F(char*, T, 0x54) + F(int, T, 0x58) * 0x30, 0x20));
        if (!obj) {
            for (;;) {
                F(int, T, 0x58) = F(int, T, 0x58) + 1;
                if (!(F(int, T, 0x58) < F(int, F(char*, T, 0x54), 0x604))) break;
                char* cell = F(char*, T, 0x54);
                int idx = F(int, T, 0x58);
                if (Accepts(cell, idx)) {
                    char* rec = cell + idx * 0x30 + 4;
                    if (fn_80231B58(T + 0x5c, rec, F(int, T, 0x50))) {
                        obj = fn_80232068(T + 0x5c, F(char*, rec, 0x1c));
                        if (obj) break;
                    }
                }
            }
            if (!obj) {
                for (;;) {
                    char* nx = F(char*, F(char*, T, 0x4c), 0x60c);
                    F(char*, T, 0x4c) = nx;
                    if (!nx) break;
                    char* c = F(char*, T, 0x4c);
                    F(int, T, 0x58) = 0;
                    F(char*, T, 0x54) = c;
                    while (F(int, T, 0x58) < F(int, F(char*, T, 0x54), 0x604)) {
                        char* cell = F(char*, T, 0x54);
                        int idx = F(int, T, 0x58);
                        if (Accepts(cell, idx)) {
                            char* rec = cell + idx * 0x30 + 4;
                            if (fn_80231B58(T + 0x5c, rec, F(int, T, 0x50))) {
                                obj = fn_80232068(T + 0x5c, F(char*, rec, 0x1c));
                                if (obj) break;
                            }
                        }
                        F(int, T, 0x58) = idx + 1;
                    }
                    if (obj) break;
                }
            }
        }
        if (!obj) {
            fn_80236398(F(char*, T, 0x1c), (char*)&st);
            return;
        }
        // test the object's plane against the segment
        char* Qq = F(char*, T, 0x18);
        PORT_TEMP0(V3, a);
        a.x = F(float, obj, 8); a.y = F(float, obj, 0xc); a.z = F(float, obj, 0x10);
        PORT_TEMP0(V3, dd);
        dd.x = a.x * F(float, Qq, 0x10); dd.y = a.y * F(float, Qq, 0x14); dd.z = a.z * F(float, Qq, 0x18);
        char* pv = lbl_803A81F4[F(unsigned char, obj, 0x1f)] + F(int, obj, 0x14) * 0xc;
        unsigned fl = F(unsigned, Qq, 0x1c);
        float den = dd.x + dd.y + dd.z;
        bool ok = true;
        float zero = lbl_8037F7BC[0];
        if ((fl & lbl_80406FB4) == 0) {
            if (!OGt(den, zero)) ok = false;
        }
        if (ok) {
            if ((fl & lbl_80406FB8) == 0) {
                if (!OLt(den, zero)) ok = false;
            }
        }
        float t = 0;
        char flag = 0;
        if (ok) {
            PORT_TEMP0(V3, df);
            df.x = F(float, pv, 0) - F(float, Qq, 4);
            df.y = F(float, pv, 4) - F(float, Qq, 8);
            df.z = F(float, pv, 8) - F(float, Qq, 0xc);
            PORT_TEMP0(V3, pr);
            pr.x = a.x * df.x; pr.y = a.y * df.y; pr.z = a.z * df.z;
            float num = pr.x + pr.y + pr.z;
            unsigned b1 = *(unsigned*)&den;
            unsigned b2 = *(unsigned*)&num;
            unsigned e1 = (b1 >> 23) & 0xff;
            unsigned e2 = (b2 >> 23) & 0xff;
            bool bad = (e1 == 0) || (e2 >= e1 + 0x7f);
            if (!bad) {
                t = num / den;
                unsigned m = F(unsigned, Qq, 0x1c) & lbl_80406FD0;
                bool r;
                if (m == 1) r = OGe(t, F(float, Qq, 0x20));
                else if (m < 1) r = false;
                else if (m == 2) r = OLe(t, F(float, Qq, 0x24));
                else if (OLt(t, F(float, Qq, 0x20))) r = false;
                else r = OLe(t, F(float, Qq, 0x24));
                flag = r;
            }
        }
        int hit = 0;
        if (flag) {
            PORT_TEMP0(V3, h);
            h.x = F(float, Qq, 0x10) * t; h.y = F(float, Qq, 0x14) * t; h.z = F(float, Qq, 0x18) * t;
            PORT_TEMP0(V3, hp);
            hp.x = F(float, Qq, 4) + h.x; hp.y = F(float, Qq, 8) + h.y; hp.z = F(float, Qq, 0xc) + h.z;
            v8 = hp;
            if (fn_80236A28(obj, &v8.x)) hit = 1;
        }
        if (hit) {
            if (!fn_80235FF8(F(char*, T, 0x1c), obj, (char*)&st)) return;
        }
    }
}
