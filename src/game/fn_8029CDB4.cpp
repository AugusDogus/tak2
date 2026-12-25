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
Room* dblGetItem(Table*, int);
void PartitionVolume__SetActive(void*, int);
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
    for (i = 0; i < o->rooms->n; i++) PartitionVolume__SetActive(dblGetItem(o->rooms, i), 0);
    if (ShowAll()) {
        if (o->useFrustum) {
            fn_802720AC(o->frustum);
            for (i = 0; i < o->rooms->n; i++) {
                Room* r = dblGetItem(o->rooms, i);
                if (fn_80271F2C(r, 0)) PartitionVolume__SetActive(r, 1);
            }
        } else {
            for (i = 0; i < o->rooms->n; i++) PartitionVolume__SetActive(dblGetItem(o->rooms, i), 1);
        }
    }
    int any = 0;
    for (i = 0; i < o->rooms->n - 1; i++) {
        Room* r = dblGetItem(o->rooms, i);
        if (r->flags & 1) continue;
        int in = r->box->Inside(o->pos);
        if (lbl_803D6A08.mode == 4) {
            in = r->box->Inside(lbl_803D6A08.probe);
            fn_801BDB48(&lbl_803D6A08.probe, 6, 0.2f);
        }
        if (in) {
            PartitionVolume__SetActive(r, 1);
            any = 1;
            if (lbl_803D6A08.mode > 2) fn_8028308C(r, 6);
            for (unsigned j = 0; j < r->nchild; j++) {
                PartitionVolume__SetActive(r->child[j].o, 1);
                if (lbl_803D6A08.mode > 2) fn_8028308C(r->child[j].o, 5);
            }
        }
    }
    if (!any && force) {
        fn_802720AC(o->frustum);
        for (i = 0; i < o->rooms->n; i++) {
            Room* r = dblGetItem(o->rooms, i);
            if (fn_80271F2C(r, 0)) PartitionVolume__SetActive(r, 1);
        }
    }
}
