#include "port/types.h"
#include "math/vec.h"
struct Box { Vec3f lo; Vec3f hi; };
struct Mark { GP(void) owner; char pad4[8]; GP(Mark) next; U32 pad10; U32 flags; };
struct Cell { Box box; char name[0x70]; GP(Mark) mark; };   // one named region of a shadow set
struct Cells;
struct Set {
    GP(Set) next;
    S32 id;
    char pad8[0x2d0 - 8];
    GP(Mark) mark;                       // +0x2d0
    GP(Cells) cells;                     // +0x2d4
    S32 nCells;                          // +0x2d8
    char pad2dc[0x328 - 0x2dc];
    S32 off;                             // +0x328
};
struct Actor { U32 flags; char pad4[0x408 - 4]; S32 cell; };
struct Link { char pad[0x18]; GP(Actor) actor; };
struct Inst {
    U16 h0;
    U16 flags;
    char pad4[0x60 - 4];
    Box box;                             // +0x60
    char pad78[0x94 - 0x78];
    GP(Link) link;                       // +0x94
};
struct Mgr { char pad[0x10]; GP(Set) sets; char pad14[0x30 - 0x14]; S32 on; S32 useCells; };
extern "C" {
extern Mgr lbl_803D6A08;
extern U32 kClass_Simple[];
Set* fn_8029ABE0(int);
int SceneMgr__IsInstanceInScene(Inst*, int);
Cell* dblGetItem(Cells*, int);
int strcasecmp(const char*, const char*);   // strcmp
int fn_8026FD28(Box*, Box*, Box*);           // out a3=6
Mark* SceneMgr__AllocSceneNode(void);
void fn_80281F80(Mark*, Mark*);
}
extern "C" int fn_8029AEA0(Inst* o, int id, const char* name)
{
    if (!lbl_803D6A08.on) return 0;
    if (id) {
        Set* s = fn_8029ABE0(id);
        if (!s) return 0;
        if (s->off) return 1;
        if (!s->mark) return 0;
        if (SceneMgr__IsInstanceInScene(o, id)) return 1;
        int idx = -1;
        Mark* mark = s->mark;
        if (s->cells && lbl_803D6A08.useCells) {
            Mark* best = 0;
            if (name) {
                for (int i = 0; i < s->nCells; i++) {
                    Cell* c = dblGetItem(s->cells, i);
                    if (!strcasecmp(name, c->name)) {
                        best = c->mark;
                        idx = i;
                        break;
                    }
                }
            } else {
                float most = 0.1f;
                float least = 3.39e38f;
                for (int i = 0; i < s->nCells; i++) {
                    Cell* c = dblGetItem(s->cells, i);
                    Box hit;
                    if (fn_8026FD28(&c->box, &o->box, &hit)) {
                        Vec3f d = hit.hi - hit.lo;
                        float v = d.x * d.y * d.z;
                        if (!(v < most)) {
                            d = c->box.hi - c->box.lo;
                            float size = d.x * d.y * d.z;
                            int take = 0;
                            if (v > most || (v == most && !(size >= least))) take = 1;
                            if (take) {
                                best = c->mark;
                                most = v;
                                least = size;
                                idx = i;
                            }
                        }
                    }
                }
            }
            if (best) mark = best;
        }
        Mark* n = SceneMgr__AllocSceneNode();
        if (!n) return 0;
        n->flags &= ~3;
        n->owner = o;
        fn_80281F80(mark, n);
        Actor* a = o->link->actor;
        if (a && (a->flags & kClass_Simple[1]) == kClass_Simple[0]) a->cell = idx;
        if (o->flags & 0x200)
            for (Mark* m = n; m; m = m->next) m->flags |= 0x20000000;
        return 1;
    } else {
        Set* s;
        for (s = lbl_803D6A08.sets; s; s = s->next)
            if (s->mark) s->mark->flags &= ~0x10000000;
        int r = 1;
        for (s = lbl_803D6A08.sets; s; s = s->next) {
            if (s->mark && !(s->mark->flags & 0x10000000)) {
                if (!fn_8029AEA0(o, s->id, name)) r = 0;
                s->mark->flags |= 0x10000000;
            }
        }
        return r;
    }
}
