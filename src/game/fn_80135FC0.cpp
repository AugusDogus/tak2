#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId2 { S32 val; S32 mask; };
extern "C" {
extern TypeId2 lbl_803C5DCC[];
extern char lbl_803617FC[], lbl_80361840[], lbl_8035BB80[], lbl_8036077C[], lbl_80361614[], lbl_80360DEC[];
extern char lbl_80361620[], lbl_80361818[], lbl_80361674[], lbl_80361830[];
void fn_8011512C(char*, const char*, float, int);
void fn_801150F4(char*, const char*, int, int);
int fn_8011A730(char*);
float fn_80182684(char*, int);
char* fn_8021467C(void*, int);
void fn_8000FC28(void*, void*);
void fn_800FE834(char*, int, float);
void fn_80138770(char*);
float fn_80140E24(char*, int, int);
void fn_8011B0F8(char*, float, int);
}
struct Vt { S32 pad[2]; };
// Slot 0 / 1 of the sub-objects (vptr at +4, entry n at 8+8n).
struct SlotObj {
    char pad[4];
    virtual void s0(char*);
    virtual void s1(char*);
};
static inline Vec3f MulCol(const F32* m, const Vec3f& v) {
    return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2], v.x * m[3] + v.y * m[4] + v.z * m[5], v.x * m[6] + v.y * m[7] + v.z * m[8]);
}
static inline int Nz(int x) { int r = 0; if (x) r = 1; return r; }
static inline bool IsS(int id, TypeId2* t) { return (id & t->mask) == t->val; }

// Per-frame debug HUD update of the camera/controller object p (*p = the game object).
extern "C" void fn_80135FC0(char* p) {
    float t;
    int flag;
    fn_8011512C(F(char*, p, 0), lbl_803617FC, F(float, p, 0x2854), 0);
    {
        char* o = F(char*, p, 0);
        Vec3f r = MulCol((F32*)(o + 0x40), F(Vec3f, p, 0x28b0));
        F(float, p, 0x2854) = r.z;
        float lim = *(F32*)lbl_80361840;
        if (r.z < lim) F(float, p, 0x2854) = lim;
    }
    F(SlotObj*, F(char*, p, 0), 0x3bc)->s0(p + 0x2824);
    if (F(int, p, 0x2824) != 0) {
        float v = F(float, p, 0x2848);
        t = v;
        F(SlotObj*, F(char*, p, 0), 0x3c4)->s0((char*)&t);
    }
    F(SlotObj*, F(char*, p, 0), 0x3e0)->s1((char*)&flag);
    fn_801150F4(F(char*, p, 0), lbl_8035BB80, Nz(F(int, p, 0x2824)), 0);
    fn_801150F4(F(char*, p, 0), lbl_8036077C, Nz(flag), 0);
    fn_8011512C(F(char*, p, 0), lbl_80361614, F(float, F(char*, p, 0), 0x74), 0);
    fn_8011512C(F(char*, p, 0), lbl_80360DEC, F(float, p, 0x2854), 0);
    fn_8011512C(F(char*, p, 0), lbl_80361620, F(float, F(char*, p, 0), 0x68), 0);
    fn_8011512C(F(char*, p, 0), lbl_80361818, F(float, F(char*, p, 0), 0x3a8), 0);
    char* g = F(char*, p, 0);
    int hit = fn_8011A730(F(char*, g, 0x5bf8));
    float lv = F(float, F(char*, p, 0), 0x2ec);
    float fl = fn_80182684(F(char*, F(char*, p, 0), 0x5bf8), 0x14);
    int c1 = Nz(hit);
    int c2 = Nz(fl >= lv);
    fn_801150F4(g, lbl_80361674, c1 & c2, 0);
    if (F(int, p, 0x2824) != 0) {
        if (F(int, p, 0x2858) == 0 && F(float, F(char*, p, 0), 0x3a8) < F(float, F(char*, p, 0x128), 0x60)) {
            S32* a = F(S32*, p, 0x2828);
            if (a == 0 || !IsS(*a, lbl_803C5DCC)) fn_801150F4(F(char*, p, 0), lbl_80361830, 0, 0);
            else fn_801150F4(F(char*, p, 0), lbl_80361830, 1, 0);
        }
    }
    if (F(int, p, 0x2824) != 0 && F(int, p, 0x2858) == 0) {
        S32* a = F(S32*, p, 0x2828);
        if (a != 0 && IsS(*a, lbl_803C5DCC)) {
            F(unsigned, F(char*, p, 0), 0x1dc) |= 2;
        } else {
            if (F(unsigned, F(char*, p, 0), 0x1dc) & 2) {
                char tmp[0x130];
                char* c = fn_8021467C(F(char*, F(char*, p, 0), 0x5bc4) + 0x70, 10);
                fn_8000FC28(tmp + 0x18 - 0x18, F(char*, F(char*, p, 0), 0x438) + 0x10d4);
                fn_800FE834(c, 0, F(float, tmp, 0x110));
            }
            F(unsigned, F(char*, p, 0), 0x1dc) &= ~2;
        }
    }
    fn_80138770(p);
    if (F(int, p, 0x2858) == 0 || F(int, p, 0x2824) == 0) {
        F(float, p, 0x28e8) = F(float, F(char*, p, 0), 0x68);
    } else {
        float a = F(float, p, 0x5d4);
        float b = F(float, p, 0x28e4);
        float c = F(float, p, 0x28e8);
        float den = b + a;
        float num = b * F(float, F(char*, p, 0), 0x68) + a * c;
        if (!IsZero(den, num)) F(float, p, 0x28e8) = num / den;
    }
    if (F(int, F(char*, p, 0), 0x6524) > 0 && F(int, p, 0x2824) != 0 && fn_8011A730(F(char*, F(char*, p, 0), 0x5bf8)) != 0
        && (unsigned)(F(int, F(char*, F(char*, p, 0), 0x5bf8), 0x1b8) - 9) > 3) {
        float r = fn_80140E24(p + 0x128, F(int, p, 0x282c), F(int, p, 0x2824));
        float k = F(float, p, 0x27f8) / r;
        fn_8011B0F8(F(char*, F(char*, p, 0), 0x5bf8), F(float, F(char*, p, 0), 0x2ec) * F(float, p, 0x28e4) * k, 0);
    }
}
