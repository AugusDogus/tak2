// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=1,0x920000d8=1,0x920000dc=0,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x920000d4=0,0x920000d8=0,0x920000dc=1,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=10
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x920000d4=0,0x920000d8=0,0x920000dc=1,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=2,0x920000d8=2,0x920000dc=1,0x920000e0=0,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=10,0x92000014=0x92400000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=3 PPC_POKE=0x920000d4=1,0x920000d8=1,0x920000dc=0,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x920000d4=1,0x920000d8=0,0x920000dc=1,0x920000e0=2,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=2,0x920000d8=2,0x920000dc=1,0x920000e0=0,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0,0x9210032c=0,0x92000014=0,0x92000018=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000d4=2,0x920000d8=2,0x920000dc=1,0x920000e0=0,0x920000e4=0x11,0x92000000=0x92100000,0x92100080=0x92200000,0x92200090=0x92300000,0x9210032c=0,0x9210021c=0x3f000000,0x92100220=0x3f800000,0x92300010=0x92500000,0x9250000c=11
// ppcdiff-plain: off the history list at +0xd8 is scanned for the index or the 0x11 sentinel (random memory never ends); the runs set it
#include "port/types.h"
struct Row { char p0[0x18]; S32 v; };
struct AnimData { char p0[0xc]; U32 frames; };
struct Anim { char p0[0xa]; S16 fa; char pc[4]; GP(AnimData) data; };
struct Model { char p0[0x90]; GP(Anim) anim; char p94[0x70]; U32 flags; };
struct Player {
    char p0[0x80]; GP(Model) model; char p84[0x1c]; S32 skel; char pa4[0x128]; S32 map; char p1d0[0x4c];
    F32 health, maxHealth; char p224[0x108]; S32 state;
};
struct Entry { S32 loaded; GP(Model) model; S32 skel; };
struct Models { GP(Player) o; S32 f4; Entry e[17]; S32 cur; S32 recent[18]; };
extern "C" {
extern Row lbl_80376308[];               // model table (0x1c bytes per entry)
int fn_801187FC(Player*, int, int, int, int, int);   // start a move
void fn_801197A8(Player*);
void fn_8011A3AC(Models* s, int idx);     // load model idx
int fn_8023AEF8(Player* o, Model* n);    // set the object's model
int fn_802A5B6C(Model* a, int i, Model* b, int j);
int fn_802B742C(Anim*, int);             // set animation frame
}
// Switch the player's model to `idx` (s: player at +0, models in 0xc-byte entries from +8, current +0xd4,
// most-recently-used list +0xd8 ending in 0x11): unless the current one is 2 the switch move 0x2100 starts; the
// model is loaded on demand (0 is returned if that fails); the list is rotated so idx comes first, each moved model
// being linked to the new one; leaving model 0 in state 0xa clears flag 0x200 of the old model's +0x104; the model
// is installed with its table value (+0x1cc) and its +0x10 entry (+0xa0), and the health animation, if any, is set
// to the frame matching health / maximum. The player's display is refreshed; returns 1.
extern "C" int fn_8011A0B8(Models* s, int idx)
{
    if (idx != s->cur) {
        if (s->cur != 2) fn_801187FC(s->o, 0x2100, 1, 1, 0, 1);
        if (!s->e[idx].loaded) fn_8011A3AC(s, idx);
        if (!s->e[idx].model) return 0;
        int i;
        for (i = 0; s->recent[i] != idx && s->recent[i] != 17; i++) {}
        for (i--; i >= 0; i--) {
            s->recent[i + 1] = s->recent[i];
            fn_802A5B6C(s->e[idx].model, 0, s->e[s->recent[i]].model, 0);
        }
        if (s->cur == 0 && s->o->state == 10) s->o->model->flags &= ~0x200;
        s->recent[0] = idx;
        fn_8023AEF8(s->o, s->e[idx].model);
        s->o->map = lbl_80376308[idx].v;
        s->o->skel = s->e[idx].skel;
        s->cur = idx;
        if (s->o->model->anim) {
            s->o->model->anim->fa = -1;
            float ratio = s->o->health / s->o->maxHealth;
            fn_802B742C(s->o->model->anim, (U16)(ratio * (float)(s->o->model->anim->data->frames - 1)));
        }
    }
    fn_801197A8(s->o);
    return 1;
}
