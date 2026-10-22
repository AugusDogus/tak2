#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=0,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=0,0x921000dc=1 PPC_RET=fn_8024E5AC=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=0,0x921000dc=1 PPC_RET=fn_8024E5AC=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=2,0x92100004=1,0x92100070=0,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=1,0x92100070=1,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=1,0x921000dc=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=-1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=4
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=6
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=0,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=8
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=a1+0x3c=0x92100000,0x92000008=3,0x92100004=3,0x92100070=0,0x921000dc=0 PPC_RET=fn_8024DE20=7
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_8024E238(char* t, char* ctx, char* pos, F32* g, F32* out, float f);   // in a3=3 a4=3 out a5=3
int fn_8024E5AC(char* t, F32* g, F32* v);       // in a2=3 a3=3
int fn_8024E620(char* t, F32* g, F32* v);       // in a2=3 a3=3
void fn_8024E710(char* t, int r, char* ctx, F32* g, F32* v, char* pos);   // in a4=3 a5=3 a6=3
void fn_8024E380(char* t, char* ctx, int idx, F32* a, F32* b, F32* c, F32* d);   // out a4=3 a5=3 a6=3 a7=3
int fn_8024DE20(char* t, char* ctx, F32* a, F32* b, F32* c, F32* d, F32* e);   // in a3=3 a4=3 a5=3 out a6=3 a7=3
extern unsigned lbl_80407054, lbl_80407058, lbl_80407068;
extern F32 lbl_803D575C[];
}
struct V3 { F32 x, y, z; };

static inline bool Pred(unsigned f) {
    bool r = false;
    if ((f & lbl_80407058) != 0 || (f & lbl_80407054) == 0) {
        if ((f & lbl_80407068) == 0) r = true;
    }
    return r;
}
static inline void Rot(V3& o, const V3& v, const F32* M) {
    float x = v.z * M[6] + (v.x * M[0] + v.y * M[3]);
    float y = v.z * M[7] + (v.x * M[1] + v.y * M[4]);
    float z = v.z * M[8] + (v.x * M[2] + v.y * M[5]);
    o.x = x; o.y = y; o.z = z;
}

static inline void RotT(V3& o, const V3& v, const F32* M) {   // matrix * column vector
    float x = v.z * M[2] + (v.x * M[0] + v.y * M[1]);
    float y = v.z * M[5] + (v.x * M[3] + v.y * M[4]);
    float z = v.z * M[8] + (v.x * M[6] + v.y * M[7]);
    o.x = x; o.y = y; o.z = z;
}

// Path editing: when record idx (0x6c bytes at t+0x3c, flags at +4) is selectable, moves the end point of its segment (0x34-byte
// records at t+0xc, point at +0x28) by the gizmo target G (lbl_803D575C) computed by the sub-steps; the previous record's
// selection decides between placing it relative to the context frame (ctx+0x20 matrix, ctx+0x24 origin) and the constrained
// move by axis case k from fn_8024DE20.
extern "C" void fn_8024D6EC(char* t, int idx, char* ctx) {
    F32* G = lbl_803D575C;
    unsigned pf = F(unsigned, F(char*, t, 0x3c), (idx - 1) * 0x6c + 4);
    if (!Pred(pf)) {
        unsigned cf = F(unsigned, F(char*, t, 0x3c), idx * 0x6c + 4);
        if (!Pred(cf)) return;
        bool nextSel = false;
        if (idx != F(int, t, 8) - 1) {
            nextSel = Pred(F(unsigned, F(char*, t, 0x3c), (idx + 1) * 0x6c + 4));
        }
        if (!nextSel) {
            char* base = F(char*, t, 0xc) + idx * 0x34;
            PORT_TEMP0(V3, v8);
            float f1 = F(float, t, 0x18) * F(float, F(char*, t, 0x3c) + idx * 0x6c, 0x68);
            fn_8024E238(t, ctx, base + 0x28, G, &v8.x, f1);
            if (fn_8024E5AC(t, G, &v8.x) != 0) {
                int r = fn_8024E620(t, G, &v8.x);
                fn_8024E710(t, r, ctx, G, &v8.x, F(char*, t, 0xc) + idx * 0x34 + 0x28);
                F(int, t, 0x70) = 1;
            }
        } else {
            char* c = F(char*, ctx, 0x24);
            char* Mp = F(char*, ctx, 0x20);
            char* pos = F(char*, t, 0xc) + idx * 0x34 + 0x28;
            PORT_TEMP0(V3, d);
            d.x = F(float, pos, 0) - F(float, c, 0);
            d.z = F(float, pos, 8) - F(float, c, 8);
            d.y = F(float, pos, 4) - F(float, c, 4);
            PORT_TEMP0(V3, v8);
            RotT(v8, d, (F32*)Mp);
            G[0] = v8.x; G[1] = v8.y; G[2] = v8.z;
        }
        return;
    }
    unsigned cf = F(unsigned, F(char*, t, 0x3c), idx * 0x6c + 4);
    if (!Pred(cf)) return;
    PORT_TEMP0(V3, v8); PORT_TEMP0(V3, v28); PORT_TEMP0(V3, v38); PORT_TEMP0(V3, v48); PORT_TEMP0(V3, v58); PORT_TEMP0(V3, v98);
    fn_8024E380(t, ctx, idx, &v8.x, &v28.x, &v38.x, &v48.x);
    int k = fn_8024DE20(t, ctx, &v28.x, &v38.x, &v48.x, &v98.x, &v58.x);
    if (k == 0) {
        G[0] = v8.x; G[1] = v8.y; G[2] = v8.z;
        return;
    }
    if (k == 1) {
        if (!OGe(G[0], v48.x)) G[0] = v48.x;
        if (!OGe(v8.x, v48.x)) v8.x = v48.x;
    } else if (k == 2) {
        float n = -v48.x;
        if (!OLe(G[0], n)) G[0] = n;
        float n2 = -v48.x;
        if (!OLe(v8.x, n2)) v8.x = n2;
    } else if (k == 3) {
        if (!OGe(G[1], v48.y)) G[1] = v48.y;
        if (!OGe(v8.y, v48.y)) v8.y = v48.y;
    } else if (k == 4) {
        float n = -v48.y;
        if (!OLe(G[1], n)) G[1] = n;
        float n2 = -v48.y;
        if (!OLe(v8.y, n2)) v8.y = n2;
    } else if (k == 5) {
        if (!OGe(G[2], v48.z)) G[2] = v48.z;
        if (!OGe(v8.z, v48.z)) v8.z = v48.z;
    } else if (k == 6) {
        float n = -v48.z;
        if (!OLe(G[2], n)) G[2] = n;
        float n2 = -v48.z;
        if (!OLe(v8.z, n2)) v8.z = n2;
    } else if (k == 7) {
        PORT_TEMP0(V3, a); PORT_TEMP0(V3, b);
        a.x = G[0] + v58.x; a.y = G[1] + v58.y; a.z = G[2] + v58.z;
        b.x = v8.x + v58.x; b.y = v8.y + v58.y; b.z = v8.z + v58.z;
        G[0] = a.x; G[2] = a.z; G[1] = a.y;
        v8 = b;
    }
    char* Mp = F(char*, ctx, 0x20);
    char* c = F(char*, ctx, 0x24);
    V3 g = *(V3*)G;
    PORT_TEMP0(V3, r);
    Rot(r, g, (F32*)Mp);
    char* rec = F(char*, t, 0xc) + idx * 0x34;
    PORT_TEMP0(V3, o);
    o.x = r.x + F(float, c, 0); o.z = r.z + F(float, c, 8); o.y = r.y + F(float, c, 4);
    F(V3, rec, -0xc) = o;
    PORT_TEMP0(V3, r2);
    Rot(r2, v8, (F32*)F(char*, ctx, 0x20));
    char* rec2 = F(char*, t, 0xc) + idx * 0x34;
    PORT_TEMP0(V3, o2);
    o2.x = r2.x + F(float, F(char*, ctx, 0x24), 0);
    o2.z = r2.z + F(float, F(char*, ctx, 0x24), 8);
    o2.y = r2.y + F(float, F(char*, ctx, 0x24), 4);
    F(V3, rec2, 0x28) = o2;
    G[2] = v8.z; G[0] = v8.x; G[1] = v8.y;
    F(int, t, 0x70) = 1;
}
