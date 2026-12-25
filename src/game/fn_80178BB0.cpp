#include "port/types.h"
struct Key { S32 id; S32 state; };
struct Combo {
    char pad0[0x14];
    S32 kind;                            // +0x14
    S32 axis;                            // +0x18
    Key keys[8];                         // +0x1c
    S32 trick;                           // +0x5c
    char pad60[4];
    S32 heldTrick;                       // +0x64
    char pad68[8];
    GP(Combo) next;                      // +0x70
};
struct Trail {
    S32 mode, m4;
    char pad8[0x54];
    GP(Combo) cur;                       // +0x5c
    void SetMode(int m) { m4 = 0; mode = m; }
};
struct Result { U32 flags; S32 trick; S32 r[3]; };
extern "C" {
extern U32 lbl_80405184;
extern U32 lbl_8040516C, lbl_80405170, lbl_80405174;
extern U32 lbl_80405178, lbl_8040517C, lbl_80405180;
int fn_80178AC0(Trail*, char*, Combo*);
void fn_80178570(Trail*, float);
void fn_801783F4(Trail*, float, char*, int);
void fn_8017898C(Trail*, char*);
void fn_8017854C(Trail*, float, char*);
int fn_80178600(Trail*, Combo*, char*);
void fn_80178328(Trail*, Combo*);
float fn_80178B48(char*, int);
}
// Combo step: updates the current combo (kind 0: held, kind 5: sequence with the state in mode) and scans the list. For
// type 6 the kinds 0 and 4 start when the input history fits, kinds 1 to 3 report the side of a stick axis; kind 5
// starts whenever none is current. Results are flag bits and a trick id.
extern "C" int fn_80178BB0(Trail* s, Result* out, float dt, char* pad, Combo* q, int type)
{
    out->flags = 0;
    int fresh = 1;
    int can = 1;
    if (s->cur && s->cur->kind == 0) {
        if (fn_80178AC0(s, pad, s->cur)) fn_80178570(s, dt);
        else {
            if (s->cur->heldTrick != -1) {
                fresh = 0;
                out->flags |= lbl_80405184;
                out->trick = s->cur->heldTrick;
            }
            fn_801783F4(s, dt, pad, 1);
        }
    } else fn_8017898C(s, pad);
    if (s->cur && s->cur->kind == 5) {
        if (s->mode == 0) fn_8017854C(s, dt, pad);
        else {
            if (s->mode == 2) {
                can = 0;
                fn_80178570(s, dt);
            }
            if (s->mode == 1) {
                if (!fn_80178AC0(s, pad, s->cur) && s->m4 == 0) fn_8017854C(s, dt, pad);
            }
        }
    }
    if (s->mode == 3) fn_801783F4(s, dt, pad, 1);
    for (; q; q = q->next) {
        if (type == 6) {
            if ((q->kind == 0 || q->kind == 4) && !s->cur && fresh) {
                if (fn_80178600(s, q, pad)) {
                    fn_80178328(s, q);
                    out->flags |= lbl_80405184;
                    out->trick = q->trick;
                }
            } else if (q->kind == 1 && can) {
                float d = fn_80178B48(pad, q->axis);
                if (!(d >= -0.3f)) out->flags |= lbl_8040516C;
                else if (!(d <= 0.3f)) out->flags |= lbl_80405178;
            } else if (q->kind == 2 && can) {
                float d = fn_80178B48(pad, q->axis);
                if (!(d >= -0.3f)) out->flags |= lbl_80405170;
                else if (!(d <= 0.3f)) out->flags |= lbl_8040517C;
            } else if (q->kind == 3 && can) {
                float d = fn_80178B48(pad, q->axis);
                if (!(d >= -0.3f)) out->flags |= lbl_80405174;
                else if (!(d <= 0.3f)) out->flags |= lbl_80405180;
            }
        }
        if (q->kind == 5 && !s->cur) {
            if (fn_80178600(s, q, pad)) {
                fn_80178328(s, q);
                s->SetMode(1);
            }
        }
    }
}
