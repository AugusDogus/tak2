// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
// ppcdiff-plain: off random inputs alias self, the ring list and the particle objects
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/cross.h"
#include "game/vtab.h"
#include "game/ptrarr.h"
extern "C" {
extern float lbl_8038ACA4[], lbl_8038ACA8[], lbl_8038ACAC[], lbl_8038ACB0[];
extern S32 lbl_80405980;
extern char lbl_803736A8[], lbl_80344EA0[];
void fn_802FFC48(char*, Vec3f*, Vec3f*, float);   // in a2=3 a3=3
void fn_802FC504(char*, Vec3f*, float);           // in a2=3
int fn_8022961C(char*);
}
struct Body {
    char pad[0x18];
    virtual Vec3f* Pos();        // slot 0
    virtual F32* Rad();        // slot 1
    virtual Vec3f* Vel();        // slot 2? (the three entries used: delta 0x8, 0x10, 0x18)
};
struct Part {
    char pad[0x18];
    virtual Vec3f* P0();         // delta @0x8
    virtual char* P1();          // delta @0x10
    virtual Vec3f* P2();         // delta @0x18
};

// Collide the body's sphere with the soft-body particles in the ring list at +0x144: inside the box or touching the body sphere pushes the
// particle along the body's velocity, and a strong touch pushes the neighbours / the body by the contact normal x up.
extern "C" void fn_8030033C(char* self) {
    char* list = F(char*, self, 0);
    char* ring = F(char*, self, 0x144);
    int n21 = F(int, list, 4);
    int n14 = F(int, ring, 4);
    float zero = lbl_8038ACA4[0];
    if (F(float, self, 0x158) == zero) return;
    if (n21 == 0) return;
    lbl_80405980 = lbl_80405980 ^ 1;
    if (!(0 < n14)) return;
    float f28 = lbl_8038ACB0[0];
    float f30 = zero;
    float f29 = lbl_8038ACAC[0];
    char* r17 = self + 0x70;
    for (int i = 0; i < n14; i++) {
        char* ringc = F(char*, self, 0x144);
        int idx = Wrap(i, F(int, ringc, 4));
        char* p = F(char*, F(char*, ringc, 0), idx * 4);
        if (F(float, p, 0x10) == zero) continue;
        int inside = 0;
        Vec3f A = *((Part*)p)->P0();
        PORT_TEMP0(Vec3f, B);
        char* cptr = F(char*, r17, 0x24);
        B.x = A.x - F(float, cptr, 0); B.y = A.y - F(float, cptr, 4); B.z = A.z - F(float, cptr, 8);
        F32* M = F(F32*, r17, 0x20);
        float t0 = B.y * M[1];
        t0 = B.x * M[0] + t0;
        float lx = B.z * M[2] + t0;
        float t1 = B.y * M[4];
        t1 = B.x * M[3] + t1;
        float ly = B.z * M[5] + t1;
        float t2 = B.y * M[7];
        t2 = B.x * M[6] + t2;
        float lz = B.z * M[8] + t2;
        float lox = F(float, self, 0x74), loy = F(float, self, 0x78), loz = F(float, self, 0x7c);
        float hix = F(float, self, 0x80), hiy = F(float, self, 0x84), hiz = F(float, self, 0x88);
        if (!OLt(lx, lox) && !OGt(lx, hix) && !OLt(ly, loy) && !OGt(ly, hiy) && !OLt(lz, loz)) inside = OLe(lz, hiz);
        char pair[0x40];
        F(int, pair, 0) = 0;
        F(char*, pair, 0x10) = lbl_803736A8;
        F(int, pair, 0x14) = 3;
        F(char*, pair, 0x18) = r17;
        F(char*, pair, 0x1c) = ((Part*)p)->P1();
        F(int, pair, 0x20) = 0;
        int touch = fn_8022961C(pair);
        if (inside || touch) {
            Vec3f V = *((Part*)p)->P2();
            V.y = V.y * lbl_8038ACA8[0];
            PORT_TEMP0(Vec3f, sq);
            sq.x = V.x * V.x; sq.y = V.y * V.y; sq.z = V.z * V.z;
            float len = fn_8018CF54((sq.x + sq.y) + sq.z);
            float t = len / F(float, p, 0x14);
            float f12;
            if (!OGe(t, zero)) f12 = zero;
            else { f12 = t; if (!OLe(t, f29)) f12 = f29; }
            float k = F(float, self, 0x290);
            PORT_TEMP0(Vec3f, Vs);
            Vs.x = V.x * k; Vs.y = V.y * k; Vs.z = V.z * k;
            PORT_TEMP0(Vec3f, A2);
            A2.x = A.x - Vs.x; A2.y = A.y - Vs.y; A2.z = A.z - Vs.z;
            A = A2;
            float f8 = f12 * F(float, p, 0x10);
            float f31 = f8 * F(float, self, 0x28c);
            if (!OLt(__builtin_fabsf(f31), f28)) {
                for (int j = 0; j < n21; j++) {
                    char* lc = F(char*, self, 0);
                    int jj = Wrap(j, F(int, lc, 4));
                    fn_802FC504(F(char*, F(char*, lc, 0), jj * 4), &A, f31);
                }
            }
            if (F(int, self, 0x294) != 0 && touch != 0) {
                Vec3f W = *((Part*)p)->P2();
                W.y = f30;
                PORT_TEMP0(Vec3f, sq2);
                sq2.x = W.x * W.x; sq2.y = W.y * W.y; sq2.z = W.z * W.z;
                float len2 = fn_8018CF54((sq2.x + sq2.y) + sq2.z);
                float t2 = len2 / F(float, p, 0x14);
                float g = f30;
                if (!OLt(t2, f30)) { g = t2; if (!OLe(t2, f29)) g = f29; }
                f31 = g;
                if (OGt(f31, F(float, self, 0x2bc))) {
                    Vec3f A3 = *((Part*)p)->P0();
                    float k2 = F(float, self, 0x2c0);
                    PORT_TEMP0(Vec3f, Vk);
                    Vk.x = W.x * k2; Vk.y = W.y * k2; Vk.z = W.z * k2;
                    PORT_TEMP0(Vec3f, A4);
                    A4.x = A3.x - Vk.x; A4.y = A3.y - Vk.y; A4.z = A3.z - Vk.z;
                    A3 = A4;
                    Vec3f U(f30, f29, f30);
                    Vec3f C = Cross(W, U);
                    float f5 = f29 - f31;
                    float kw = F(float, self, 0x2b4), kc = F(float, self, 0x2b8);
                    Vec3f Wp(W.x * f5, W.y * f5, W.z * f5);
                    PORT_TEMP0(Vec3f, Cs);
                    Cs.x = C.x * f31 * kc; Cs.y = C.y * f31 * kc; Cs.z = C.z * f31 * kc;
                    PORT_TEMP0(Vec3f, Ws);
                    Ws.x = Wp.x * kw; Ws.y = Wp.y * kw; Ws.z = Wp.z * kw;
                    Vec3f pos = A3;
                    PORT_TEMP0(Vec3f, D);
                    D.x = Cs.x + Ws.x; D.y = Cs.y + Ws.y; D.z = Cs.z + Ws.z;
                    fn_802FFC48(self, &pos, &D, f31);
                    Vec3f pos2 = A3;
                    Vec3f nC(-Cs.x, -Cs.y, -Cs.z);
                    PORT_TEMP0(Vec3f, D2);
                    D2.x = nC.x + Ws.x; D2.y = nC.y + Ws.y; D2.z = nC.z + Ws.z;
                    fn_802FFC48(self, &pos2, &D2, f31);
                }
            }
        }
        F(char*, pair, 0x10) = lbl_80344EA0;
    }
}
