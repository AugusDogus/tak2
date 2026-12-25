#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=0
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=3
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=18
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=49
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=72
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=100
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=110
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=134
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=142
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=200
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=0
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=5
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=40
// ppcdiff-run: PPC_RET=fn_8002F040=0
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=49,fn_8002F040=0x92000000 PPC_POKE=0x92000080=0x92100000,0x92100094=0x92200000,0x92200020=0x57000000
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=5,fn_8002F040=0x92000000 PPC_POKE=0x92000080=0x92100000,0x92100094=0x92200000,0x92200020=0x57000000
#include "math/vec.h"
struct LevelData { char pad[0x20]; char name[1]; };
struct Model { char pad[0x94]; GP(LevelData) data; };
struct Actor {
    char pad0[0x80];
    GP(Model) model;
    char pad84[0x8c - 0x84];
    S32 maxHealth;
    S32 health;
    bool Dead() const { bool dead = false; if (maxHealth != 0 && health <= 0) dead = true; return dead; }
};
struct Script { char pad[0xc8]; GP(Actor) self; };
struct Span { U8 lo, hi; };
extern "C" {
extern Span lbl_80390D50[35][2];
int fn_802AB650(Script*, void*);
int fn_800875B8(const char*);                       // type by name
Actor* fn_8002F040(S32*, int, Actor*, Actor*, int); // next object of the types
int fn_8018F71C(const char*);                       // atoi
int fn_8018E650(char*, const char*, ...);           // sprintf
Actor* fn_801D5A28(const char*);                    // object by name
void fn_8008D7F0(Actor*, Vec3f*);
void fn_800922E4(Actor*, float);
void fn_8023AF58(Actor*, float);
}

// Script: show/clear numbered objects (name + number) over the ranges of table lbl_80390D50.
extern "C" void fn_8002A690(Script* a, void* b)
{
    char buf[16];
    int mode = fn_802AB650(a, b);
    Actor* self = a->self;
    S32 type = fn_800875B8("drmtwrexploder");
    Actor* t = fn_8002F040(&type, 1, self, 0, 0);
    if (!t) return;
    LevelData* d = t->model->data;
    if (d->name[0] == 'W') fn_8002F040(&type, 1, self, t, 0);
    Vec3f v(0.0f, 2.0f, 0.0f);
    int m = fn_8018F71C(d->name + 9) + 1;
    int i, j;
    Actor* o;
    if (mode) {
        for (i = 0; i < 35; i++) {
            if ((lbl_80390D50[i][0].lo <= m && lbl_80390D50[i][0].hi >= m) || (lbl_80390D50[i][1].lo <= m && lbl_80390D50[i][1].hi >= m)) {
                fn_8018E650(buf, "Wall_piece%d", i);
                o = fn_801D5A28(buf);
                if (o) fn_8008D7F0(o, &v);
            }
            if (lbl_80390D50[i][0].lo <= m && lbl_80390D50[i][0].hi >= m) {
                for (j = lbl_80390D50[i][0].hi; j > 0 && j >= lbl_80390D50[i][0].lo; j--) {
                    fn_8018E650(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = m - 20; j > 0 && j > m - 27; j--) {
                    fn_8018E650(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = lbl_80390D50[i][0].hi - 1; j > 0; j--) {
                    fn_8018E650(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o && !o->Dead()) {
                        fn_800922E4(o, 0.0f);
                        fn_8023AF58(o, 0.0f);
                    }
                }
            }
            if (lbl_80390D50[i][1].lo <= m && lbl_80390D50[i][1].hi >= m) {
                for (j = lbl_80390D50[i][1].hi; j > 0 && j >= lbl_80390D50[i][1].lo; j--) {
                    fn_8018E650(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = m - 20; j > 0 && j > m - 27; j--) {
                    fn_8018E650(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = lbl_80390D50[i][1].hi - 1; j > 0; j--) {
                    fn_8018E650(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o && !o->Dead()) {
                        fn_800922E4(o, 0.0f);
                        fn_8023AF58(o, 0.0f);
                    }
                }
            }
        }
    } else {
        int lim = m - 2;
        for (; m > lim; m--) {
            fn_8018E650(buf, "FLR_break%d", m);
            o = fn_801D5A28(buf);
            if (o) fn_8008D7F0(o, &v);
        }
    }
}
