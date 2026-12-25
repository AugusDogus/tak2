#include "port/types.h"
#include "math/vec.h"
struct Model;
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
struct World { char p0[0x2c]; GP(Node) nests; };
struct Creature {
    char p0[0x838];
    F32 range;              // 0x838, squared
    char p83c[0x868 - 0x83c];
    S32 f868;               // 0x868
    char p86c[0x894 - 0x86c];
    S32 rank;               // 0x894
    char p898[0x94c - 0x898];
    GP(Obj) target;         // 0x94c
    char p950[0xa84 - 0x950];
    Vec3f home;             // 0xa84
};
extern "C" {
extern GP(World) gActorMgr;               // object manager
extern S32 kClass_Simple[];               // class id / mask
void CEnemy_TurnToward(Creature*, Vec3f*);         // turn towards a point
void CEnemy_SetState(Creature*, int);            // set state
int ts_GetVarInt(Model*, int, const char*);      // model int property
extern char lbl_8035C010[];              // property name
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Look for a nest (class kClass_Simple, type 0xe1) near the creature's home point (+0xa84): the nearest one found
// so far that is also within range (squared, +0x838) becomes the target (+0x94c); if its occupancy property is at
// least the creature's rank (+0x894) the creature heads for the point 10 above it (state 0x15); a negative value
// sends it back to state 1 with +0x868 cleared. Returns whether any nest was taken.
extern "C" int fn_800D3908(Creature* s)
{
    int found = 0;
    s->target = 0;
    float best = 3.39e38f;
    for (Node* n = gActorMgr->nests; n; n = n->next) {
        Obj* o = n->obj;
        if (o->Is(kClass_Simple) && o->type == 0xe1) {
            Vec3f d = s->home - o->Pos();
            if (!(LenSq(d) >= best)) {
                best = LenSq(s->home - o->pos);
                if (!(best >= s->range)) {
                    s->target = o;
                    found = 1;
                    int v = ts_GetVarInt(o->model, 3, lbl_8035C010);
                    if (v >= s->rank) {
                        Vec3f up;
                        Zero(up);
                        SetY(up, 10.0f);
                        PORT_TEMP(Vec3f, p)(o->pos + up);
                        CEnemy_TurnToward(s, &p);
                        CEnemy_SetState(s, 0x15);
                    } else if (v < 0) {
                        s->f868 = 0;
                        CEnemy_SetState(s, 1);
                    }
                }
            }
        }
    }
    return found;
}
