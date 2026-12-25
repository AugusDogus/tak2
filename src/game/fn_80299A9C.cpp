#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
struct Col { U32 v; };
struct Fade {
    S32 id;
    U32 flags;
    F32 speed;
    F32 t;
    Col from;
    Col to;
    S32 sprite;
    GP(Col) colors;
    S32 start;
    S32 f24;
};
struct Fades { char pad[0x70]; S32 n; Fade e[5]; };
struct Ctl {
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    S32 f0, f4, f8, fc, f10;
    Ctl(int kind, float a, float b);
};
struct Rect { F32 x, y, w, h; };
struct View { char pad[0x78]; Rect rect; };
extern "C" {
extern Fades lbl_803D6BE0;
extern Fade lbl_803D6C54[];
extern U32 lbl_803A8EE4[];
int fn_8020CB54(int, int);
View* fn_8029ABE0(int);
int fn_8029F2E4(int, int, int, int, Vec3f*, void*, U32*, int);
int fn_8029F760(int, S32*, S32*, S32*, GP(Col)*);
void fn_802F8128(int, int, int, float);
void fn_8002E950(Ctl*, int, float, float);
int fn_802F8F3C(int, float, float, float, float, float, int, float, float, int, int, Ctl*);
int fn_801BC6C4(void);
}
inline Ctl::Ctl(int kind, float a, float b) { fc = 0; fn_8002E950(this, kind, a, b); }
extern "C" void fn_80299A9C(unsigned flags, float speed, Col from, Col to, int additive, float f31, float f27, int a7, int id)
{
    int i = 0;
    if (id) {
        for (i = 1; i < lbl_803D6BE0.n; i++)
            if (id == lbl_803D6BE0.e[i].id) break;
        if (i == lbl_803D6BE0.n) {
            if (i == 5) return;
            lbl_803D6BE0.e[i].id = id;
            lbl_803D6BE0.n++;
        }
    }
    Fade* f = &lbl_803D6C54[i];
    f->flags = flags;
    if ((flags & 7) == 5) {
        f->flags = flags & ~7;
        f->flags |= fn_8020CB54(0, 4);
    }
    if (!f->sprite) {
        static Vec3f full[4] = { Vec3f(0.0f, 0.0f, 0.0f), Vec3f(1.0f, 0.0f, 0.0f), Vec3f(1.0f, 1.0f, 0.0f), Vec3f(0.0f, 1.0f, 0.0f) };
        Vec3f* v;
        if (!id) {
            v = full;
        } else {
            static Vec3f part[4];
            Rect& r = fn_8029ABE0(id)->rect;
            part[0].Set(r.x, r.y, 0.0f);
            part[1].Set(r.x + r.w, r.y, 0.0f);
            part[2].Set(r.x + r.w, r.y + r.h, 0.0f);
            part[3].Set(r.x, r.y + r.h, 0.0f);
            v = part;
        }
        int layer = 0xfdff - i;
        f->sprite = fn_8029F2E4(0x12345678, 0, (U16)layer, additive ? 0x800 : 0, v, 0, lbl_803A8EE4, -1);
        fn_8029F760(f->sprite, 0, 0, 0, &f->colors);
        if (!f->sprite) return;
    }
    if (flags & 0x10) {
        float a = 0.0f, b = 0.0f;
        if (flags & 0x40) b = speed;
        else a = speed;
        fn_802F8128(0x14, 0xf, 0, f31);
        fn_802F8F3C(0, 0.5f, 0.5f, 0.0f, 0.5f, a, 0, 0.0f, b, 1, 0, new Ctl(1, 0.8f, f27));
        fn_802F8F3C(1, 0.5f, 0.5f, 0.0f, 0.5f, a, 0, 0.0f, b, 1, 0, new Ctl(1, 0.8f, f27));
    }
    if (speed == 0.0f) speed = 0.001f;
    f->speed = speed;
    f->t = 0.0f;
    if (f->flags & 0x40) f->t = -0.1f;
    f->from = from;
    f->to = to;
    f->start = fn_801BC6C4();
    f->f24 = a7;
    f->flags |= 0x100;
}
