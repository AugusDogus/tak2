// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=9 PPC_POKE=a1+0x64b4=1,a1+0x64b0=0,a1+0x5bcc=0xa,a1+0x5bc8=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=9 PPC_POKE=a1+0x64b4=1,a1+0x64b0=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=10 PPC_POKE=a1+0x64b4=1,a1+0x64b0=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=10 PPC_POKE=a1+0x64b4=1,a1+0x64b0=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x64b4=1,a1+0x5bcc=3,a1+0x5bc8=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0x3f800000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0xbf800000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0x3b000000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x224=0xbb000000
// ppcdiff-run: PPC_RET=fn_8029B7F4=1,fn_8013D230=15 PPC_POKE=a1+0x32c=0xb
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=a1+0x32c=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=32,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=32,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=31,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=31,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=40,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=40,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=28,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=28,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=5,a1+0x6540=1065353216
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92001000,0x92001004=5,a1+0x6540=3212836864
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=0
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=1
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=5
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=5
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=1 PPC_POKE=a1+0x32c=12
// ppcdiff-run: PPC_RET=fn_8029B7F4=1 PPC_VRET=0 PPC_POKE=a1+0x32c=12
#include "port/types.h"
#include "game/vtab.h"
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
int fn_8029B7F4(float*);
int fn_802ABEEC(char*, int);
void fn_801110C8(char*);
void fn_80116428(char*);
void fn_8011B3E8(char*);
int fn_8011A730(char*);
float fn_80182684(char*, int);
void fn_8028741C(char*, int);
unsigned fn_80287730(char*);   // handle -> object (T+0x6104 holds a handle)
int fn_802935D0(unsigned);
int fn_80293654(unsigned);
void fn_80111B88(char*, int);
void fn_8011B154(char*, int, float);
void fn_80052178(char*, int, float);
void fn_80052884(float);
int fn_8013D230(char*);
void fn_8005241C(char*, int);
void fn_80052A6C(int);
void fn_80119978(char*);
void fn_80215158(char*, float);
char* fn_8021467C(char*, int);
void fn_800FC350(char*);
int fn_80214620(char*, int);
void fn_801CA6EC(char*, int, int*, char*, int);   // in a3=3
void fn_8021764C(char*, char*, int, int);
void fn_801188B0(char*, float);
void fn_80111B44(char*);
void fn_8011DA3C(char*);
void fn_8011D460(char*);
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
extern char* lbl_8040572C;
extern char lbl_803D5340[];
extern char lbl_80399440[];
extern F32 lbl_803D525C[], lbl_803D5278[];
extern F32 lbl_8035FA0C[], lbl_8035FA10[], lbl_8035FA14[], lbl_8035FA18[];
}
// Player state object (vptr at +4), slot n at vtable offset 8 + 8 * n.
struct St {
    S32 pad;
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual int Check();                 // slot 6
    virtual char* Enter();               // slot 7
    virtual void Leave();                // slot 8
    virtual char* Stay();                // slot 9
    virtual void Update(float);          // slot 10
};
// Entity with a state table object whose vptr(+0) slot 4 returns the mode.
struct Ent2 { char pad[0xc]; virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3(); virtual int Mode(); };
struct Ent1 { char pad[0xc]; };
struct S4 { S32 w[4]; };
struct V3 { F32 x, y, z; };

static inline void CopyCam(char* o) {
    F(float, o, 0x8c) = F(float, o, 0x88);
    F(int, o, 0x94) = F(int, o, 0x40);
    F(int, o, 0x98) = F(int, o, 0x44);
    F(int, o, 0x9c) = F(int, o, 0x48);
    F(float, o, 0xa0) = F(float, o, 0x4c);
    F(float, o, 0xa4) = F(float, o, 0x50);
    F(float, o, 0xa8) = F(float, o, 0x54);
    F(float, o, 0xac) = F(float, o, 0x58);
    F(float, o, 0xb0) = F(float, o, 0x5c);
    F(float, o, 0xb4) = F(float, o, 0x60);
    F(float, o, 0xb8) = F(float, o, 0x64);
    F(float, o, 0xbc) = F(float, o, 0x68);
    F(float, o, 0xc0) = F(float, o, 0x6c);
}

// Main per-frame update of the player object T: picks and runs the player state (T+0x40c state table, current T+0x32c, object
// T+0x408), animates the pad/camera helpers, applies the pending camera change (+0x5bcc / +0x64b4), the damping of T[0x224] and
// the speed decay at +0x6540, then lets the state's Update/Enter finish the frame.
extern "C" void fn_80111C84(char* T) {
    int ok = fn_8029B7F4((float*)(T + 0x34));
    F(int, T, 0x368) = ok;
    if (ok == 0) return;
    if ((short)fn_802ABEEC(F(char*, T, 0x80), 0) == 1) fn_801110C8(T);
    fn_80116428(T);
    fn_8011B3E8(F(char*, T, 0x5bf8));
    char* pad = F(char*, T, 0x5bf8);
    char* r25;
    if ((unsigned)(F(int, pad, 0x1b8) - 9) > 3 && fn_8011A730(pad) != 0) {
        char* a = T + 0x22c;
        float lim = F(float, a, 0xc0);
        float v = fn_80182684(F(char*, T, 0x5bf8), 0x14);
        r25 = a;
        if (OLt(v, lim)) {
            char* o = F(char*, T, 0x6104);
            if (o) { fn_80293654(fn_80287730(o)); }
            fn_80111B88(T, 0);
        } else {
            char* o = F(char*, T, 0x6104);
            if (o) {
                fn_8028741C(o, 1);
                fn_802935D0(fn_80287730(F(char*, T, 0x6104)));
            }
            fn_80111B88(T, 1);
        }
    } else {
        int v = F(int, F(char*, T, 0x5bf8), 0x1b8);
        r25 = T + 0x22c;
        if (v == 0 || v == 0x18 || v == 0x19 || v == 0x1a) {
            char* a = T + 0x22c;
            r25 = a;
            fn_8011B154(F(char*, T, 0x5bf8), 0, F(float, a, 0xc4) * lbl_803D5278[0]);
        }
        char* o = F(char*, T, 0x6104);
        if (o) { fn_80293654(fn_80287730(o)); }
        fn_80111B88(T, 0);
    }
    char* pad2 = F(char*, T, 0x5bf8);
    float f31 = F(float, pad2, 0x108) / lbl_8035FA0C[0];
    char* obj60fc = F(char*, T, 0x60fc);
    int mode = fn_8011A730(pad2);
    fn_80052178(obj60fc, mode, f31);
    if (F(int, lbl_80404EDC, 0x54b8) != 0) fn_80052884(F(float, F(char*, T, 0x5bf8), 0x108));
    char* st = T + 0x40c;
    bool skip = false;
    if (F(int, T, 0x32c) == 0xb && fn_8013D230(F(char*, st, 0x2c)) == 0xf) {
        skip = true;
    } else if (F(int, T, 0x32c) == 0) {
        skip = true;
    } else {
        if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 0) skip = true;
    }
    if (skip) {
        fn_8005241C(F(char*, T, 0x60fc), 1);
        if (F(int, lbl_80404EDC, 0x54b8) != 0) fn_80052A6C(1);
    }
    if (F(char*, T, 0x330)) fn_80119978(F(char*, T, 0x330));
    char* flags = T + 0x3bc;
    char* p5 = T + 0x5bfc;
    for (char* p = st; p <= st + 0x2c; p += 4) {
        St* s = PORT_F(GP(St), p, 0);
        s->Update(lbl_803D525C[7]);
    }
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 0x1c) F(float, T, 0x3c) = lbl_8035FA10[0];
    int k = 0;
    for (;;) {
        St* s = F(St*, st, k * 4);
        if (s->Check() != 0) {
            int cur = F(int, T, 0x32c);
            if (k == cur) {
                char* r = F(St*, st, k * 4)->Stay();
                F(char*, T, 0x408) = r;
            } else {
                if (cur <= 0xb) F(St*, st, cur * 4)->Leave();
                char* r = F(St*, st, k * 4)->Enter();
                char* old = F(char*, T, 0x330);
                F(char*, T, 0x408) = r;
                F(int, T, 0x32c) = k;
                if (old) fn_80119978(old);
            }
            break;
        }
        k++;
        if (k > 0xb) break;
    }
    for (int i = 0; i < 19; i++) {
        int* q = F(int*, flags, i * 4);
        if (q) *q = 0;
    }
    if (F(int, T, 0x5bcc) != 0 && F(int, T, 0x5bc8) != F(int, T, 0x408)) {
        fn_80215158(F(char*, T, 0x5bc4), lbl_8035FA14[0]);
        if (F(int, T, 0x5bcc) == 0xa) {
            char* r = fn_8021467C(F(char*, T, 0x5bc4) + 0x70, 0xa);
            fn_800FC350(r);
        }
        char* o = F(char*, T, 0x5bc4);
        if (fn_80214620(o + 0x70, F(int, T, 0x5bcc)) != 0) CopyCam(o);
        F(int, T, 0x5bcc) = 0;
    }
    char* e0 = F(char*, lbl_8040572C, 0x80);
    int md = ((Ent2*)e0)->Mode();
    if (F(int, T, 0x64b4) != 0) {
        int n = -1;
        int r0 = 0;
        if (md == 9) {
            if (F(int, T, 0x64b0) == 0) {
                n = 10;
                goto n_done;
            } else {
                char* x = fn_8021467C(lbl_8040572C + 0x70, 9);
                PORT_TEMP0(S4, tmp);
                tmp.w[0] = F(int, x, 0x14);
                fn_801CA6EC(lbl_803D5340, 0x20003, tmp.w, T, 0);
                r0 = tmp.w[0];
            }
        } else if (md == 0xa) {
            r0 = F(int, T, 0x64b0);
        } else {
            goto n_done;
        }
        if (r0 != 0) n = 9;
    n_done:
        if (n == 9) {
            PORT_TEMP0(V3, v8);
            v8.x = F(float, T, 0x34); v8.y = F(float, T, 0x38); v8.z = F(float, T, 0x3c);
            PORT_TEMP0(S4, tmp2);
            tmp2.w[0] = 0;
            fn_801CA6EC(lbl_803D5340, 0x20004, (int*)&v8, T, 0);
            char* x = fn_8021467C(lbl_8040572C + 0x70, 9);
            fn_8021764C(x, T, tmp2.w[0], 0);
        }
        if (n != -1) {
            char* q = lbl_8040572C;
            if (fn_80214620(q + 0x70, n) != 0) CopyCam(q);
        }
        F(int, T, 0x64b4) = 0;
    }
    int idx = F(int, F(char*, lbl_80404F64, 0x3a0), 4);
    unsigned fl = F(unsigned, lbl_80399440 + 0x20, idx * 0x34);
    if ((fl & 0x80) == 0 || idx == 0x1f || idx == 0x28 || (idx == 0x20 && !OLe(F(float, T, 0x6540), lbl_8035FA10[0])))
        fn_801188B0(T, lbl_8035FA18[0]);
    if (F(int, F(char*, lbl_80404F64, 0x3a0), 4) == 0x20) {
        float x = F(float, T, 0x6540);
        if (!OLe(x, lbl_8035FA10[0])) F(float, T, 0x6540) = x - lbl_803D5278[0];
    }
    fn_80111B44(T);
    float x = F(float, T, 0x224);
    float z = lbl_8035FA10[0];
    if (x != z) {
        float dt = lbl_803D5278[0];
        if (OLe(x, z)) {
            if (!OGe(x, z)) {
                float y = x + dt;
                F(float, T, 0x224) = y;
                if (!OLe(y, z)) F(float, T, 0x224) = z;
            }
        } else {
            float y = x - dt;
            F(float, T, 0x224) = y;
            if (!OGe(y, z)) F(float, T, 0x224) = z;
        }
    }
    fn_8011DA3C(p5);
    F(St*, T, 0x408)->Enter();
    fn_8011D460(r25);
}
