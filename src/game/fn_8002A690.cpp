#include "port/types.h"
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
int ts_PopInt(Script*, void*);
int ActorTypeIdFromName(const char*);                       // type by name
Actor* fn_8002F040(S32*, int, Actor*, Actor*, int); // next object of the types
int atoi(const char*);                       // atoi
int sprintf(char*, const char*, ...);           // sprintf
Actor* fn_801D5A28(const char*);                    // object by name
void fn_8008D7F0(Actor*, Vec3f*);
void fn_800922E4(Actor*, float);
void CActor_MarkForDeath(Actor*, float);
}

// Script: show/clear numbered objects (name + number) over the ranges of table lbl_80390D50.
extern "C" void DreamTower__BigDestruction(Script* a, void* b)
{
    char buf[16];
    int mode = ts_PopInt(a, b);
    Actor* self = a->self;
    S32 type = ActorTypeIdFromName("drmtwrexploder");
    Actor* t = fn_8002F040(&type, 1, self, 0, 0);
    if (!t) return;
    LevelData* d = t->model->data;
    if (d->name[0] == 'W') fn_8002F040(&type, 1, self, t, 0);
    Vec3f v(0.0f, 2.0f, 0.0f);
    int m = atoi(d->name + 9) + 1;
    int i, j;
    Actor* o;
    if (mode) {
        for (i = 0; i < 35; i++) {
            if ((lbl_80390D50[i][0].lo <= m && lbl_80390D50[i][0].hi >= m) || (lbl_80390D50[i][1].lo <= m && lbl_80390D50[i][1].hi >= m)) {
                sprintf(buf, "Wall_piece%d", i);
                o = fn_801D5A28(buf);
                if (o) fn_8008D7F0(o, &v);
            }
            if (lbl_80390D50[i][0].lo <= m && lbl_80390D50[i][0].hi >= m) {
                for (j = lbl_80390D50[i][0].hi; j > 0 && j >= lbl_80390D50[i][0].lo; j--) {
                    sprintf(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = m - 20; j > 0 && j > m - 27; j--) {
                    sprintf(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = lbl_80390D50[i][0].hi - 1; j > 0; j--) {
                    sprintf(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o && !o->Dead()) {
                        fn_800922E4(o, 0.0f);
                        CActor_MarkForDeath(o, 0.0f);
                    }
                }
            }
            if (lbl_80390D50[i][1].lo <= m && lbl_80390D50[i][1].hi >= m) {
                for (j = lbl_80390D50[i][1].hi; j > 0 && j >= lbl_80390D50[i][1].lo; j--) {
                    sprintf(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = m - 20; j > 0 && j > m - 27; j--) {
                    sprintf(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o) fn_8008D7F0(o, &v);
                }
                for (j = lbl_80390D50[i][1].hi - 1; j > 0; j--) {
                    sprintf(buf, "FLR_break%d", j);
                    o = fn_801D5A28(buf);
                    if (o && !o->Dead()) {
                        fn_800922E4(o, 0.0f);
                        CActor_MarkForDeath(o, 0.0f);
                    }
                }
            }
        }
    } else {
        int lim = m - 2;
        for (; m > lim; m--) {
            sprintf(buf, "FLR_break%d", m);
            o = fn_801D5A28(buf);
            if (o) fn_8008D7F0(o, &v);
        }
    }
}
