#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[16];

    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Shadow {
    U8 b0, b1; U16 h2;
    char pad4[0xc];
    M4 m;
    char pad50[0x60];
    char mat[0x40];          // 0xb0
    GP(Shadow) model;        // 0xf0
    S32 f4; F32 f8; S32 fc, f100, f104;
    GP(Vec3f) pos; GP(void) rot;   // 0x108
    S32 f110; char pad114[0xc];
    F32 f120, f124;
    S32 tex;                 // 0x128
    F32 f12c, f130, f134;
    S32 f138;
    Vec3f up;                // 0x13c
    S32 f148;
    F32 r2, lo, inv;         // 0x14c
    F32 f158, f15c, f160;
    S32 f164, f168, f16c;
    GP(Shadow) prev; GP(Shadow) next;
};
struct List {
    GP(Shadow) head; GP(Shadow) tail; S32 owns; S32 count;
    void AddTail(Shadow* n) {
        if (!head) { tail = n; head = n; n->next = 0; n->prev = 0; }
        else { n->next = 0; n->prev = tail; tail->next = n; tail = n; }
        count++;
    }
};
struct Mgr { S32 f0; GP(Shadow) def; char pad8[8]; List list; Shadow* Pick(Shadow* s) { if (s) return s; return def; } };
extern "C" {
extern const F32 lbl_80405FAC;
void* fn_801BA0CC(int, int);
void fn_801BD5C4(Shadow*, Shadow*, void*, int);
int fn_8029AEA0(Shadow*, int, int);
}
extern "C" Shadow* fn_802E84CC(Mgr* o, Shadow* src, Vec3f* pos, void* rot, float a, int tex, float b, int r8, float c, int r9, float d, float e)
{
    Shadow* s;
    if (src) s = src; else s = o->def;
    if (!s) return 0;
    Shadow* n = (Shadow*)fn_801BA0CC(0x178, 8);
    if (!n) return 0;
    fn_801BD5C4(s, n, n->mat, 1);
    n->model = s;
    n->f4 = 0;
    n->f8 = e;
    n->pos = pos;
    n->rot = rot;
    n->f138 = 0;
    n->f148 = 0;
    n->up.Set(0.0f, 1.0f, 0.0f);
    n->tex = tex;
    n->f110 = 0;
    n->r2 = c * c;
    n->f120 = 1.0f;
    n->f12c = 1.0f;
    n->f130 = 0.0f;
    n->f134 = 1.0f;
    n->f124 = 1.0f;
    if (b > a) {
        n->lo = a;
        n->inv = 1.0f / (b - a);
    } else {
        n->lo = 0.0f;
        n->inv = 0.0f;
    }
    n->f160 = d;
    n->f164 = r8;
    n->f168 = r9;
    n->h2 |= 0x1480;
    n->b1 |= 0x82;
    n->f158 = 0.0f;
    n->f15c = 0.0f;

    n->m.SetIdentity();
    n->m.m[13] = lbl_80405FAC;
    o->list.AddTail(n);
    fn_8029AEA0(n, 0, 0);
    return n;
}
