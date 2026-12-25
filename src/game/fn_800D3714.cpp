#include "port/types.h"
#include "math/vec.h"
struct Def { char p0[0x20]; char name[1]; };
struct Model { U16 f0; U16 flags; char p4[0x90]; GP(Def) def; };
struct Obj {
    S32 cls;                // 0x00
    char p4[0x34 - 4];
    Vec3f pos;              // 0x34
    char p40[0x80 - 0x40];
    GP(Model) model;        // 0x80
    char p84[0x1fc - 0x84];
    S32 type;               // 0x1fc
    const Vec3f& Pos() const { return pos; }
    bool Is(const S32* c) const { return (cls & c[1]) == c[0]; }
};
struct Node { GP(Obj) obj; char p4[0x10]; GP(Node) next; };
struct World { char p0[0x20]; GP(Node) props; };
struct Creature {
    char p0[0x34];
    Vec3f pos;              // 0x34
    char p40[0x838 - 0x40];
    F32 range;              // 0x838, squared
    char p83c[0x94c - 0x83c];
    GP(Obj) target;         // 0x94c
    char p950[0xa7c - 0x950];
    GP(char) group;         // 0xa7c
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern GP(World) gActorMgr;               // object manager
extern S32 lbl_803C5E7C[], kClass_Simple[];     // class ids / masks
void CEnemy_TurnToward(Creature*, Vec3f*);         // turn towards a point
int fn_800DA700(char*, Creature*, char*);    // group: is this name already taken
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Look for a disabled type 0xd9 object (class lbl_803C5E7C or kClass_Simple) in the manager's +0x20 list: the
// nearest one not already claimed by the creature's group (+0xa7c, by name) that is within range (squared,
// +0x838) becomes the target (+0x94c) and is faced. Returns whether one was taken.
extern "C" int fn_800D3714(Creature* s)
{
    int found = 0;
    float best = 3.39e38f;
    for (Node* n = gActorMgr->props; n; n = n->next) {
        Obj* o = n->obj;
        if ((o->Is(lbl_803C5E7C) || o->Is(kClass_Simple)) && o->type == 0xd9 && (o->model->flags & 1)) {
            Vec3f d = s->Pos() - o->Pos();
            if (!(LenSq(d) >= best)) {
                if (!s->group || !fn_800DA700(s->group, s, o->model->def->name)) {
                    best = LenSq(s->Pos() - o->Pos());
                    if (!(best >= s->range)) {
                        s->target = o;
                        PORT_TEMP(Vec3f, p)(o->pos);
                        CEnemy_TurnToward(s, &p);
                        found = 1;
                    }
                }
            }
        }
    }
    return found;
}
