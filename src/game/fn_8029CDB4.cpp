// ppcdiff-plain: off random list counts (o+0x2d4 count, node child counts) run the loops past the step limit; steered scenes below
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00000000,0x803D6A98=0
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=0 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00010000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=1,0x803D6A94=4,a1+0x2dc=1
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=0 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=1,0x803D6A94=4,a1+0x2dc=1
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=3
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x42c80000,a1+0x2c8=0,a1+0x2cc=0,0x803D6A98=2,a1+0x2dc=0
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x42c80000,a1+0x2c8=0,a1+0x2cc=0,0x803D6A98=4,0x803D6B38=0x3f800000,0x803D6AAC=0,0x803D6AB0=0
// ppcdiff-run: PPC_RET=fn_80275B34=0x82000000 PPC_ARGS=a2=1 PPC_SEEDSTUB=1 PPC_POKE=a1+0x2d4=0x81000000,0x81000000=0x00030000,0x82000084=0,0x82000038=0x83000000,0x82000090=2,0x82000094=0x84000000,0x8200009c=0x84000100,0x83000020=0x83000100,0x83000100=0x3f800000,0x83000104=0,0x83000108=0,0x8300010c=0,0x83000110=0x3f800000,0x83000114=0,0x83000118=0,0x8300011c=0,0x83000120=0x3f800000,0x83000024=0x83000200,0x83000200=0,0x83000204=0,0x83000208=0,0x83000004=0xc1200000,0x83000008=0xc1200000,0x8300000c=0xc1200000,0x83000010=0x41200000,0x83000014=0x41200000,0x83000018=0x41200000,a1+0x2c4=0x3f800000,a1+0x2c8=0x40000000,a1+0x2cc=0xbf800000,0x803D6A98=1,0x803D6A94=0,0x82000084=1
#include "port/types.h"
#include "math/vec.h"
static inline Vec3f MulT(const Vec3f& d, const Mtx33& M)
{
    return Vec3f(d.x * M.m[0] + d.y * M.m[1] + d.z * M.m[2],
                 d.x * M.m[3] + d.y * M.m[4] + d.z * M.m[5],
                 d.x * M.m[6] + d.y * M.m[7] + d.z * M.m[8]);
}
struct Box {
    S32 x0;
    Vec3f lo, hi;
    S32 x1c;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    int Inside(const Vec3f& p) const
    {
        Vec3f l = MulT(p - *pos, *rot);
        return l.Ref().x >= lo.Ref().x && l.Ref().x <= hi.Ref().x && l.Ref().y >= lo.Ref().y && l.Ref().y <= hi.Ref().y && l.Ref().z >= lo.Ref().z && l.Ref().z <= hi.Ref().z;
    }
};
struct Child { GP(void) o; S32 x4; };
struct Room {
    char pad[0x38];
    GP(Box) box;
    char pad3c[0x84 - 0x3c];
    U32 flags;
    char pad88[8];
    U32 nchild;
    Child child[1];
};
struct Table { U16 n; };
struct View {
    char pad[0x98];
    char frustum[0x2c4 - 0x98];
    Vec3f pos;
    char pad2d0[4];
    GP(Table) rooms;
    S32 x2d8;
    S32 useFrustum;
};
struct Mgr { char pad[0x8c]; U32 flags; S32 mode; char pad94[0xa0 - 0x94]; Vec3f probe; };
extern "C" {
extern Mgr lbl_803D6A08;
Room* fn_80275B34(Table*, int);
void fn_80282FFC(void*, int);
void fn_802720AC(char*);
int fn_80271F2C(Room*, int);
void fn_8028308C(void*, int);
void fn_801BDB48(Vec3f*, int, float);
}
static inline int ShowAll()
{
    int r = 0;
    switch (lbl_803D6A08.mode) {
    case 1: r = (lbl_803D6A08.flags >> 2) & 1; break;
    case 2: r = 1; break;
    }
    return r;
}
extern "C" void fn_8029CDB4(View* o, int force)
{
    if (!o->rooms) return;
    int i;
    for (i = 0; i < o->rooms->n; i++) fn_80282FFC(fn_80275B34(o->rooms, i), 0);
    if (ShowAll()) {
        if (o->useFrustum) {
            fn_802720AC(o->frustum);
            for (i = 0; i < o->rooms->n; i++) {
                Room* r = fn_80275B34(o->rooms, i);
                if (fn_80271F2C(r, 0)) fn_80282FFC(r, 1);
            }
        } else {
            for (i = 0; i < o->rooms->n; i++) fn_80282FFC(fn_80275B34(o->rooms, i), 1);
        }
    }
    int any = 0;
    for (i = 0; i < o->rooms->n - 1; i++) {
        Room* r = fn_80275B34(o->rooms, i);
        if (r->flags & 1) continue;
        int in = r->box->Inside(o->pos);
        if (lbl_803D6A08.mode == 4) {
            in = r->box->Inside(lbl_803D6A08.probe);
            fn_801BDB48(&lbl_803D6A08.probe, 6, 0.2f);
        }
        if (in) {
            fn_80282FFC(r, 1);
            any = 1;
            if (lbl_803D6A08.mode > 2) fn_8028308C(r, 6);
            for (unsigned j = 0; j < r->nchild; j++) {
                fn_80282FFC(r->child[j].o, 1);
                if (lbl_803D6A08.mode > 2) fn_8028308C(r->child[j].o, 5);
            }
        }
    }
    if (!any && force) {
        fn_802720AC(o->frustum);
        for (i = 0; i < o->rooms->n; i++) {
            Room* r = fn_80275B34(o->rooms, i);
            if (fn_80271F2C(r, 0)) fn_80282FFC(r, 1);
        }
    }
}
