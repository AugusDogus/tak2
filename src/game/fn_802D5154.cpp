#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
struct Vec3f { F32 x, y, z; };
struct UV { F32 u, v; };
struct Mtx44 { F32 m[4][4]; };
struct Corner { F32 r, g, b, a, u, v; };   // corners are 0x20 apart, the last one ends at +0xf0
// Widget (vptr +0x198).
struct Widget {
    GP(Widget) parent;                      // +0x00
    GP(Widget) children;                    // +0x04
    char pad08[0x48];
    F32 col[4];                        // +0x50 a, r, g, b
    F32 mul[4];                        // +0x60 multiplier for the subtree
    char pad70[8];
    char cornerData[0x78];               // +0x78 four Corners, 0x20 apart
    F32 shape[4][2];                   // +0xf0 corner positions in the unit square
    char pad110[4];
    S32 visible;                         // +0x114
    char pad118[8];
    Mtx44 m;                             // +0x120
    char pad160[8];
    GP(GP(char)) sprites;                      // +0x168
    S32 nSprites;                        // +0x16c
    char pad170[8];
    GP(struct TexSet) cacheTex;             // +0x178
    S32 pad17c;
    S32 cacheIdx;                        // +0x180
    char pad184[0x14];
    Corner* C(int k) { return (Corner*)(cornerData + k * 0x20); }
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void Hidden();   // +0x50
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void GetCorners(Mtx44*, Vec3f*);   // +0x220
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual int Frame();   // +0x248
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void BeginUpdate();   // +0x2c0
    virtual void s88();
    virtual void EndUpdate();   // +0x2d0
};
extern "C" {
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_8029F828(char*, unsigned short); // set sprite frame
unsigned short fn_802B7F44(struct TexSet*, int);   // texture id of entry
int fn_802BF53C(unsigned short, int);    // texture flag set
void fn_8029F578(char*, int, unsigned short, int, Vec3f*, UV*, void*);   // set sprite quad (last: 4 RGBA corners)  // in a5=12 a6=8 a7=4
void fn_8029F8F0(char*);
}
static inline int Bits(float f) { return *(S32*)&f; }
// 0..1 times 255/2^23 plus 1.0: the low byte of the result's bits is the 0..255 value.
static inline unsigned char Byte(float scaled, float c) { float f = scaled * c + 1.0f; return (unsigned char)Bits(f); }
// Widget::UpdateSprites: inherited colour, corner colours/uvs (bilinear over the deformed
// unit square when the shape is not the default one), screen positions.
extern "C" void fn_802D5154(Widget* w)
{
    if ((!w->children && (!w->visible || !Bits(w->col[0]))) || !w->visible) {
        w->Hidden();
        return;
    }
    float col[4];
    col[0] = w->col[0];
    col[1] = w->col[1];
    col[2] = w->col[2];
    col[3] = w->col[3];
    for (Widget* p = w; p; p = p->parent) {
        col[0] *= p->mul[0];
        col[1] *= p->mul[1];
        col[2] *= p->mul[2];
        col[3] *= p->mul[3];
    }
    if (!w->visible || !Bits(col[0])) {
        w->Hidden();
        return;
    }
    float sx = 1.0f / fn_802D2388();
    float sy = 1.0f / fn_802D23D4();
    w->BeginUpdate();
    if (!w->sprites || !w->sprites[0]) return;
    unsigned short frame = w->Frame();   // truncated by the caller
    for (int i = 0; i < w->nSprites; i++) fn_8029F828(w->sprites[i], frame);
    Vec3f c[4];
    w->GetCorners(&w->m, c);
    Vec3f pos[4];
    UV uv[4];
    unsigned char rgba[4][4];   // passed bare (not rgba[0]) so the host build keeps it in guest memory
    int deformed = 0;
    if (w->shape[0][0] > 0.0f || w->shape[3][0] > 0.0f || w->shape[0][1] > 0.0f || w->shape[1][1] > 0.0f
        || w->shape[1][0] < 1.0f || w->shape[2][0] < 1.0f || w->shape[2][1] < 1.0f || !(w->shape[3][1] >= 1.0f))
        deformed = 1;
    const float k = 3.039836883544922e-05f;  // 255 / 2^23 (0x37ff0000)
    col[1] *= k;
    col[2] *= k;
    col[0] *= k;
    col[3] *= k;
    for (int i = 0; i < 4; i++) {
        pos[i].x = c[i].x * sx;
        pos[i].y = c[i].y * sy;
        pos[i].z = c[i].z;
        if (!deformed) {
            Corner& q = *w->C(i);
            uv[i].u = q.u;
            uv[i].v = q.v;
            rgba[i][0] = Byte(col[1], q.r);
            rgba[i][1] = Byte(col[2], q.g);
            rgba[i][2] = Byte(col[3], q.b);
            rgba[i][3] = Byte(col[0], q.a);
        } else {
            float fx = w->shape[i][0];
            float fy = w->shape[i][1];
            float w10 = fx * (1.0f - fy);
            float w00 = (1.0f - fx) * (1.0f - fy);
            float w11 = fx * fy;
            float w01 = (1.0f - fx) * fy;
            Corner* q0 = w->C(0);
            Corner* q1 = w->C(1);
            Corner* q2 = w->C(2);
            Corner* q3 = w->C(3);
            uv[i].u = q0->u * w00 + q1->u * w10 + q2->u * w11 + q3->u * w01;
            uv[i].v = q0->v * w00 + q1->v * w10 + q2->v * w11 + q3->v * w01;
            rgba[i][0] = Byte(col[1], q0->r * w00 + q1->r * w10 + q2->r * w11 + q3->r * w01);
            rgba[i][1] = Byte(col[2], q0->g * w00 + q1->g * w10 + q2->g * w11 + q3->g * w01);
            rgba[i][2] = Byte(col[3], q0->b * w00 + q1->b * w10 + q2->b * w11 + q3->b * w01);
            rgba[i][3] = Byte(col[0], q0->a * w00 + q1->a * w10 + q2->a * w11 + q3->a * w01);
        }
    }
    for (int i = 0; i < w->nSprites; i++) {
        char* s = w->sprites[i];
        if (!s) continue;
        if (w->cacheIdx == 0x12345678) {
            fn_8029F578(s, 0, frame, 0, pos, 0, rgba);
        } else if (!fn_802BF53C(fn_802B7F44(w->cacheTex, w->cacheIdx), 8)) {
            fn_8029F578(w->sprites[i], 0, frame, 0, pos, uv, rgba);
        } else {
            UV r[4];                             // rotated image: u and v swapped
            for (int j = 0; j < 4; j++) {
                r[j].u = uv[j].v;
                r[j].v = uv[j].u;
            }
            fn_8029F578(w->sprites[i], 0, frame, 0, pos, r, rgba);
        }
        fn_8029F8F0(w->sprites[i]);
    }
    w->EndUpdate();
}
