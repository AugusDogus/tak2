// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff_c: frange=4
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
extern "C" {
extern int lbl_803D5298[];
extern const float lbl_8035B780[], lbl_8035B784[], lbl_8035B788[];
void fn_801E5BBC(char*);
void fn_800B1E70(char*, int);
void fn_800B1A1C(char*, int);
void fn_8023AF58(char*, float);
Vec3f fn_800B1768(char*, Vec3f*);   // out a1=3
int fn_8029198C(char*, char*);   // (handle, result vector): the original passes e + 0x1c in r4
void fn_802918DC(char*, char*);
float fn_8018CF54(float);
}
static inline int Wrap(int k, int n) {
    while (k < 0) k += n;
    while (k >= n) k -= n;
    return k;
}

// Update the particle cloud p (particles of 0x30 bytes at +0x5cc): spawn/refill by emission rate, drag
// the survivors along with the owner's motion and keep each within its leash.
extern "C" void fn_800B206C(char* p, float dt) {
    fn_801E5BBC(p);
    if (lbl_803D5298[0] == 0) return;
    if (F(int, p, 0x608) == 1) {
        int n = (int)((float)F(int, p, 0x5e4) * (dt * lbl_8035B780[0]));
        if (n <= 0) n = 1;
        char* arr = p + 0x5cc;
        int cnt = F(int, arr, 4);
        if (cnt < n) n = cnt;
        int idx = cnt - 1;
        while (n > 0) {
            fn_800B1E70(p, idx);
            idx--;
            n--;
        }
        if (F(int, arr, 4) == 0) {
            F(int, p, 0x604) = 1;
            fn_8023AF58(p, lbl_8035B784[0]);
        }
    } else if (F(int, p, 0x60c) == 1) {
        int m = F(int, p, 0x5e4);
        int n = (int)((float)m * (dt * lbl_8035B780[0]));
        if (n <= 0) n = 1;
        char* arr = p + 0x5cc;
        int cnt = F(int, arr, 4);
        if (cnt + n > m) n = m - cnt;
        if (n > 0) {
            int c = n;
            do { fn_800B1A1C(p, F(int, arr, 4)); } while (--c != 0);
        }
        if (F(int, arr, 4) == 0x23) F(int, p, 0x60c) = 0;
    }
    if (F(int, p, 0x604) != 0) return;
    Vec3f pos = F(Vec3f, p, 0x34);
    Vec3f d = pos - F(Vec3f, p, 0x5ec);
    F(Vec3f, p, 0x5ec) = pos;
    char* arr = p + 0x5cc;
    int count = F(int, arr, 4);
    for (int i = 0; i < count; i++) {
        int k = Wrap(i, F(int, arr, 4));
        char* e = F(char*, arr, 0) + k * 0x30;
        Vec3f* a = &F(Vec3f, e, 0x10);
        Vec3f* b = &F(Vec3f, e, 4);
        *a += d;
        Vec3f diff = *a - *b;
        float len = fn_8018CF54((diff * diff).Ref().Sum());
        if (len > F(float, e, 0x2c)) {
            Vec3f u = diff;
            u *= VEC_ONE / fn_8018CF54((u * u).Ref().Sum());
            Vec3f w = u;
            w *= F(float, e, 0x2c);
            F(Vec3f, e, 0x1c) = w;
            *b += F(Vec3f, e, 0x1c);
        } else {
            *b = *a;
            Vec3f q = F(Vec3f, p, 0x5ec);
            *a = fn_800B1768(p, &q);
        }
        fn_8029198C(F(char*, e, 0), e + 0x1c);
        fn_802918DC(F(char*, e, 0), e + 4);
    }
}
