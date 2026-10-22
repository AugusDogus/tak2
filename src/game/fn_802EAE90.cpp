// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_802EC368=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=4
// ppcdiff-run: PPC_CMPVALS=1 PPC_FEWVALS=3 PPC_RANDDATA=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
#include "game/nodepool.h"
extern "C" {
char* fn_802EC368(char*, int);
void fn_801BD5C4(char*, char*, char*, int);
void fn_8000FBA0(float*, const float*);   // 16-word copy
void fn_8029AEA0(char*, int, int);
extern F32 lbl_8038A1EC[], lbl_8038A1F0[], lbl_803D5280[];
}
struct V3 { F32 x, y, z; };   // stored into the object (+0x50/+0x60/+0x6c): guest cells
struct M44 { F32 m[16]; };   // R is handed to fn_8000FBA0: guest cells
// Visual data attached to a spawned object (vptr at +0): slot 3 refreshes the object's bounds.
struct Visual { virtual void s0(); virtual void s1(); virtual void s2(); virtual void Refresh(char*); };

// T := T * M for a matrix whose last column is (0, 0, 0, 1) (translation in row 3, picked up from M row 3).
template <class TT> static inline void MulScale(TT* T, const M44& M) {   // a local float[] or a guest F32 record
    PORT_TEMP0(M44, R);   // handed to fn_8000FBA0 (guest)
    for (int r = 0; r < 3; r++) {
        TT* t = T + r * 4;
        for (int c = 0; c < 3; c++)
            R.m[r * 4 + c] = t[1] * M.m[4 + c] + t[0] * M.m[c] + t[2] * M.m[8 + c];
        R.m[r * 4 + 3] = lbl_8038A1F0[0];
    }
    for (int c = 0; c < 3; c++)
        R.m[12 + c] = (T[13] * M.m[4 + c] + T[12] * M.m[c] + T[14] * M.m[8 + c]) + M.m[12 + c];
    R.m[15] = lbl_8038A1EC[0];
    fn_8000FBA0(T, R.m);
}

// Spawn one object from the pool at self+0x44 (blocks of 0x100 byte nodes): look up its resource handle, set its
// orientation rows (a3, a4, a5) and position pos, scale rows by self[0x14] / self[0x18] when they are not 1, compute the
// world bounds box from the chosen level-of-detail sphere, flag it, and append it to the list at self+0x34.
extern "C" int fn_802EAE90(char* self, F32* pos, F32* ax, F32* ay, F32* az) {
    char* h = fn_802EC368(F(char*, self, 0), F(int, self, 0x10));
    if (!h) return 0;
    char* obj = NpAlloc((NodePool*)(self + 0x44), 0x100);
    if (!obj) return 0;
    fn_801BD5C4(h, obj, obj + 0xb0, 1);
    float one = lbl_8038A1EC[0];
    float zero = lbl_8038A1F0[0];
    F32* T = (F32*)(obj + 0x10);
    T[0] = one;
    T[5] = one;
    T[1] = zero; T[2] = zero; T[4] = zero; T[6] = zero; T[8] = zero; T[3] = zero; T[7] = zero; T[9] = zero;
    T[10] = one; T[11] = zero; T[12] = zero; T[13] = zero; T[14] = zero; T[15] = one;
    T[0] = ax[0]; T[1] = ax[1]; T[2] = ax[2];
    T[4] = ay[0]; T[5] = ay[1]; T[6] = ay[2];
    T[8] = az[0]; T[9] = az[1]; T[10] = az[2];
    float sx = F(float, self, 0x14);
    if (sx != one) {
        M44 M;
        M.m[0] = sx; M.m[1] = zero; M.m[2] = zero; M.m[3] = zero;
        M.m[4] = zero; M.m[5] = one; M.m[6] = zero; M.m[7] = zero;
        M.m[8] = zero; M.m[9] = zero; M.m[10] = one; M.m[11] = zero;
        M.m[12] = zero; M.m[13] = zero; M.m[14] = zero; M.m[15] = one;
        MulScale(T, M);
    }
    float sz = F(float, self, 0x18);
    if (sz != one) {
        M44 M;
        M.m[10] = sz; M.m[0] = one; M.m[1] = zero; M.m[2] = zero; M.m[3] = zero;
        M.m[4] = zero; M.m[5] = one; M.m[6] = zero; M.m[7] = zero;
        M.m[8] = zero; M.m[9] = zero; M.m[11] = zero;
        M.m[12] = zero; M.m[13] = zero; M.m[14] = zero; M.m[15] = one;
        MulScale(T, M);
    }
    T[12] = pos[0]; T[13] = pos[1]; T[14] = pos[2];
    if (F(unsigned char, obj, 1) & 0x20) {
        ((Visual*)F(char*, obj, 0x78))->Refresh(obj);
    } else {
        char* lod;
        char* v = F(char*, obj, 0x78);
        if (!(F(unsigned short, obj, 2) & 4)) {
            lod = v;
        } else {
            if (!OGe(zero, F(float, v, 8))) lod = F(char*, v, 0);
            else if (!OGe(zero, F(float, v, 0xc))) lod = F(char*, v, 4);
            else lod = F(char*, v, 8);
        }
        if (lod) {
            float cx = F(float, lod, 4), cy = F(float, lod, 8), cz = F(float, lod, 0xc);
            V3 p;
            p.x = (cz * T[8] + (cx * T[0] + cy * T[4])) + T[12];
            p.y = (cz * T[9] + (cx * T[1] + cy * T[5])) + T[13];
            p.z = (cz * T[10] + (cx * T[2] + cy * T[6])) + T[14];
            F(V3, obj, 0x50) = p;
            float r = F(float, obj, 0x5c);
            V3 lo;
            lo.y = F(float, obj, 0x54) - r;
            lo.x = F(float, obj, 0x50) - r;
            lo.z = F(float, obj, 0x58) - r;
            F(V3, obj, 0x60) = lo;
            V3 hi;
            r = F(float, obj, 0x5c);
            hi.x = F(float, obj, 0x50) + r;
            hi.z = F(float, obj, 0x58) + r;
            hi.y = F(float, obj, 0x54) + r;
            F(V3, obj, 0x6c) = hi;
        }
    }
    F(unsigned short, obj, 2) |= 0x1480;
    F(unsigned char, obj, 1) |= 0x82;
    fn_8029AEA0(obj, 0, 0);
    F(float, obj, 0xf0) = lbl_803D5280[0];
    F(float, obj, 0x8c) = F(float, self, 0xc);
    char* head = F(char*, self, 0x34);
    if (head == 0) {
        F(char*, self, 0x38) = obj;
        F(char*, self, 0x34) = obj;
        F(char*, obj, 0xf4) = head;
        F(char*, obj, 0xf8) = head;
    } else {
        F(int, obj, 0xf8) = 0;
        F(char*, obj, 0xf4) = F(char*, self, 0x38);
        F(char*, F(char*, self, 0x38), 0xf8) = obj;
        F(char*, self, 0x38) = obj;
    }
    F(int, self, 0x40) = F(int, self, 0x40) + 1;
    F(unsigned short, self, 0x30) = F(unsigned short, self, 0x30) + 1;
    return 1;
}
