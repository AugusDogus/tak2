// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Kind { S32 f0; S32 type; U32 flags; S32 fc; GP(char) effect; };
struct Anim { char pad[0xc]; S32 id; };
struct Model { U8 b0; U8 b1; U16 flags; char pad4[0x90]; GP(Anim) anim; };
struct Level { S32 f0; S32 index; };
struct Globals { char pad[0x3a0]; GP(Level) level; };
struct LevelRow { U32 flags; char pad[0x30]; };
struct LevelTable { char pad[0x20]; LevelRow rows[1]; };
struct Base {
    char pad0[0x28]; S32 f28; char pad2c[4];
    VS8(a) VS3(b) virtual void Show(int); VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS2(h) virtual int Hidden();
};
struct Pickup : Base {
    Vec3f pos; char pad40[0x24]; Vec3f vel; char pad70[0x10]; GP(Model) model; char pad84[0x1c4];
    S32 f248; S32 f24c; S32 f250; char pad254[0x120]; S32 f374; S32 f378; char pad37c[0x184];
    S32 f500; char pad504[0x88]; F32 f58c; char pad590[0x4c]; GP(Kind) kind; char pad5e0[0x1c];
    S32 f5fc; char pad600[8]; S32 f608; F32 f60c; F32 f610; F32 f614; GP(Pickup) f618; F32 f61c; char pad620[0x10];
    F32 f630; F32 f634; F32 f638; S32 f63c; F32 f640;
};
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern Vec3f lbl_803D613C[];             // zero vector
extern S32 lbl_803D6A94[];
extern S32 lbl_80405F88;                 // random state
extern GP(Globals) lbl_80404F64;
extern LevelTable lbl_80399440;
void fn_801E4F90(Pickup*);
int fn_8028D774(const char* name, Vec3f* pos, int, int, int, float, float, int, float, float, int, int, int, int);
int fn_8009C0C0(Pickup*);
void fn_8023AF58(Pickup*, float);
void fn_8020B34C(Pickup*);
void fn_8020B5C8(Pickup*, int);
void fn_802523D0(Pickup*);
int fn_801E2870(Pickup*, int);
void fn_8009B50C(Pickup*);
void fn_80206BCC(Pickup*, float);
int fn_8009C20C(Pickup*);
int fn_8009BA50(Pickup*, int);
float fn_801CDFCC(S32*, float, float);   // random in [a, b]
void fn_801E3D78(Pickup*, int);
int fn_801C0BFC(const char*, Vec3f*, int);
}

// Per-frame timers of a hurt/stunned actor: +0x634 (flash end), +0x640 (stun), +0x60c, +0x630,
// +0x638 (idle sound countdown), the follow target release (+0x618 within +0x61c), the
// stop-velocity reset and the sparkle spawned when +0x58c becomes positive.
extern "C" void fn_8009A8D8(Pickup* p)
{
    fn_801E4F90(p);
    if (p->f634 > 0.0f) {
        p->f634 -= lbl_803D5278[0];
        if (p->f634 <= 0.0f) {
            if (p->kind && p->kind->effect && p->kind->effect[0])
                fn_8028D774(p->kind->effect, &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            if (p->f63c) fn_8009C0C0(p);
            fn_8023AF58(p, 0.0f);
        }
    }
    if (p->f640 != 0.0f) {
        p->f640 -= lbl_803D5278[0];
        if (p->f640 > 0.0f) {
            if (!p->f24c) {
                p->f250 = 0;
                fn_8020B34C(p);
            }
        } else {
            p->f640 = 0.0f;
            p->Show(0);
            fn_8020B5C8(p, 0);
            fn_802523D0(p);
            fn_801E2870(p, 0);
            if (p->kind->flags & 0x2000) fn_8009B50C(p);
            if (p->kind->flags & 0x1000000) {
                fn_80206BCC(p, 0.0f);
                fn_8020B5C8(p, 1);
            }
            if (p->kind->effect && p->kind->effect[0])
                fn_8028D774(p->kind->effect, &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            if (p->kind->type == 1 && !(lbl_80399440.rows[lbl_80404F64->level->index].flags & 0x80)) fn_8009C20C(p);
        }
    }
    if (!p->f250) return;
    if (p->f608) {
        if (p->f60c <= 0.0f) fn_8009BA50(p, 0);
        else p->f60c -= lbl_803D5278[0];
    }
    if (p->f630 > 0.0f) p->f630 -= lbl_803D5278[0];
    if (p->f638 > 0.0f) {
        p->f638 -= lbl_803D5278[0];
        if (p->f638 <= 0.0f) {
            if (p->model->flags & 1) {
                p->f638 = p->f634 * 0.25f;
                p->Show(0);
            } else {
                p->f638 = fn_801CDFCC(&lbl_80405F88, 0.1f, 0.25f);
                p->Show(1);
            }
        }
    }
    if (p->f618) {
        if ((p->pos - p->f618->pos).Length() > p->f61c) {
            p->f374 = 0;
            p->f28 = 0;
            p->f378 = 0;
            p->f618 = 0;
        }
    }
    if (p->f5fc || (p->f500 && (p->vel * p->vel).Ref().Sum() == 0.0f)) {
        p->vel = lbl_803D613C[0];
        if (!(p->kind->flags & 0x200)) fn_801E3D78(p, 1);
        if (!p->f618) {
            p->f374 = 0;
            p->f28 = 0;
            p->f378 = 0;
        }
    }
    if ((p->kind->flags & 0x2000) && !p->f608) {
        if (p->f248) {
            p->f610 += fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f);
            fn_8009B50C(p);
        }
        if (p->model->anim->id == lbl_803D6A94[0]) {
            p->f610 += lbl_803D5278[0];
            fn_8009B50C(p);
        }
    }
    if (p->Hidden()) return;
    if (p->kind->flags & 0x200000) return;
    if (p->f58c > 0.0f && p->f614 == 0.0f) {
        fn_8028D774("OneHand_Object_splash", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        fn_801C0BFC("water_splash", &p->pos, 0);
    }
    p->f614 = p->f58c;
}
