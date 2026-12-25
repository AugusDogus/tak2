// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=-1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x41200000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x40000000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe0,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92300034=0x40000000,0x92300038=0,0x9230003c=0,0x92310034=0x3f800000,0x92310038=0,0x9231003c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_RET=fn_802ABAD4=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x80405778=0x92100000,0x9210002c=0x92200000,0x92200000=0x92300000,0x92200014=0x92210000,0x92210000=0x92310000,0x92210014=0,0x923001fc=0xe1,0x923101fc=0xe1,0x92300000=0,0x92310000=0,0x92000838=0x47c35000,0x92000a84=0,0x92000a88=0,0x92000a8c=0,0x92000894=2 PPC_ZEROBSS=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=0x80405778=0x92100000,0x9210002c=0
// ppcdiff-plain: off the object list is random memory; the runs build a two-object list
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
extern GP(World) lbl_80405778;               // object manager
extern S32 lbl_803C5D1C[];               // class id / mask
void fn_800B5820(Creature*, Vec3f*);         // turn towards a point
void fn_800B65C8(Creature*, int);            // set state
int fn_802ABAD4(Model*, int, const char*);      // model int property
extern char lbl_8035C010[];              // property name
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Look for a nest (class lbl_803C5D1C, type 0xe1) near the creature's home point (+0xa84): the nearest one found
// so far that is also within range (squared, +0x838) becomes the target (+0x94c); if its occupancy property is at
// least the creature's rank (+0x894) the creature heads for the point 10 above it (state 0x15); a negative value
// sends it back to state 1 with +0x868 cleared. Returns whether any nest was taken.
extern "C" int fn_800D3908(Creature* s)
{
    int found = 0;
    s->target = 0;
    float best = 3.39e38f;
    for (Node* n = lbl_80405778->nests; n; n = n->next) {
        Obj* o = n->obj;
        if (o->Is(lbl_803C5D1C) && o->type == 0xe1) {
            Vec3f d = s->home - o->Pos();
            if (!(LenSq(d) >= best)) {
                best = LenSq(s->home - o->pos);
                if (!(best >= s->range)) {
                    s->target = o;
                    found = 1;
                    int v = fn_802ABAD4(o->model, 3, lbl_8035C010);
                    if (v >= s->rank) {
                        Vec3f up;
                        Zero(up);
                        SetY(up, 10.0f);
                        PORT_TEMP(Vec3f, p)(o->pos + up);
                        fn_800B5820(s, &p);
                        fn_800B65C8(s, 0x15);
                    } else if (v < 0) {
                        s->f868 = 0;
                        fn_800B65C8(s, 1);
                    }
                }
            }
        }
    }
    return found;
}
