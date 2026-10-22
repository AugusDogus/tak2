#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802829CC(char* base, char* n, char* parent, int arg, U32* mask);

static inline float Swap(float f) {
    unsigned u = *(U32*)&f;
    u = (u >> 24) | ((u >> 8) & 0xff00) | ((u << 8) & 0xff0000) | (u << 24);
    return *(F32*)&u;
}

// Ordered >= (false for NaN): the original tests `cror un,eq,gt` so NaN passes.
static inline float Abs(float a) { return a < 0 ? -a : a; }
static inline int Ge(float a, float b) { return a > b || a == b; }

// Fix up a node of a loaded model hierarchy (0xf0-byte nodes; child index at +0x80, sibling index at
// +0x84 become pointers into `base`). The bounding box (two vectors at +0xd0/+0xdc) is sanity checked
// and byte-swapped when it looks wrong (|v| > 10000, or all components tiny), unless it is the
// "unset" sentinel +-3.39e38.
extern "C" void fn_802829CC(char* base, char* n, char* parent, int arg, U32* mask) {
    unsigned kind = F(unsigned char, n, 0xc8);
    if (kind <= 0x1f) *mask |= 1u << kind;
    F(int, n, 0xc0) = 0;
    F(char*, n, 0xc4) = parent;
    F32* v = (F32*)(n + 0xd0);   // v[0..2] = +0xd0.., v[3..5] = +0xdc..
    int suspicious = 0;
    float big = 10000.0f;
    if (v[3] < 0 ? -v[3] > big : v[3] > big) suspicious = 1;
    else if ((v[4] < 0 ? -v[4] : v[4]) > big) suspicious = 1;
    else if ((v[5] < 0 ? -v[5] : v[5]) > big) suspicious = 1;
    else if ((v[0] < 0 ? -v[0] : v[0]) > big) suspicious = 1;
    else if ((v[1] < 0 ? -v[1] : v[1]) > big) suspicious = 1;
    else if ((v[2] < 0 ? -v[2] : v[2]) > big) suspicious = 1;
    {
        float eps = 0.01f;
        int tiny = 1;
        if (Ge(Abs(v[3]), eps)) tiny = 0;
        else if (Ge(Abs(v[4]), eps)) tiny = 0;
        else if (Ge(Abs(v[5]), eps)) tiny = 0;
        else if (Ge(Abs(v[0]), eps)) tiny = 0;
        else if (Ge(Abs(v[1]), eps)) tiny = 0;
        else if (Ge(Abs(v[2]), eps)) tiny = 0;
        if (tiny) suspicious = 1;
    }
    {
        float lo = -3.39e38f, hi = 3.39e38f;
        if (v[3] == lo && v[4] == lo && v[5] == lo && v[0] == hi && v[1] == hi && v[2] == hi) suspicious = 0;
    }
    if (suspicious) {
        float s[6];
        s[0] = Swap(v[0]); s[1] = Swap(v[1]); s[2] = Swap(v[2]);
        s[3] = Swap(v[3]); s[4] = Swap(v[4]); s[5] = Swap(v[5]);
        float lim = 10000.0f;
        int ok = 1;
        if (Ge(Abs(s[3]), lim)) ok = 0;
        else if (Ge(Abs(s[4]), lim)) ok = 0;
        else if (Ge(Abs(s[5]), lim)) ok = 0;
        else if (Ge(Abs(s[0]), lim)) ok = 0;
        else if (Ge(Abs(s[1]), lim)) ok = 0;
        else if (Ge(Abs(s[2]), lim)) ok = 0;
        if (!ok) {
            float lo = -3.39e38f, hi = 3.39e38f;
            if (s[3] == lo && s[4] == lo && s[5] == lo && s[0] == hi && s[1] == hi && s[2] == hi) ok = 1;
        }
        if (ok) { v[0] = s[0]; v[1] = s[1]; v[2] = s[2]; v[3] = s[3]; v[4] = s[4]; v[5] = s[5]; }
    }
    if (F(int, n, 0x80)) {
        char* c = base + F(int, n, 0x80) * 0xf0;
        F(char*, n, 0x80) = c;
        fn_802829CC(base, c, n, arg, mask);
    }
    if (F(int, n, 0x84)) {
        char* c = base + F(int, n, 0x84) * 0xf0;
        F(char*, n, 0x84) = c;
        fn_802829CC(base, c, parent, arg, mask);
    }
}
