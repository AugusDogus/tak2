// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=1,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0,a1+0x704=1,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=6,a1+0x5fe=0,a1+0x744=0,a1+0x630=0x41000000,a1+0x704=1,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=7,a1+0x5fe=0,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=0,a1+0x5fe=0x41000000,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=8,a1+0x5fe=0,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=3,a1+0x5fe=0x41000000,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=7,a1+0x5fe=0,a1+0x744=1,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=9,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0,a1+0x704=1,a1+0x754=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=2,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=5,a1+0x5fe=0,a1+0x744=0,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=7,a1+0x5fe=0x41000000,a1+0x744=1,a1+0x630=0x41000000,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x6f8=12,a1+0x5fe=0,a1+0x744=0,a1+0x630=0,a1+0x704=0,a1+0x754=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92580000 PPC_POKE=a1+0x7ac=0
#include "port/types.h"
#include "math/vec.h"
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Tint/animation pair taken from a model (fn_802760C4).
struct Desc { S32 a, b; };
struct Debris;
struct Camera;
// One piece of a breakable prop: its model, the debris object made from it and its offset from the prop.
struct Piece { GP(char) model; GP(Debris) obj; Vec3f off; GP(Piece) next; };
struct Prop {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x130]; char snd194[0x438]; char kind[0x32];
    char effect[0x32]; char material[0x32]; char sound[0x96]; S32 breakKind; char pad6fc[8]; S32 f704; char pad708[0x3c];
    S32 effectPerPiece; char pad748[0xc]; S32 f754; S32 f758;
    S32 f75c; S32 f760; S32 f764; char pad768[0x20]; F32 blastRadius; F32 blastPower; char pad790[4]; F32 f794;
    char pad798[0x14]; GP(Piece) pieces; S32 f7b0;
};
struct PropKind { char name[0x32]; char sound[0x32]; F32 volume; };
// Blast message: who set it off, where, inner and outer radius, power.
struct Blast {
    S32 kind, who;
    Vec3f pos;
    F32 half, radius, power;
    S32 on;
    Blast() { kind = 0; who = -1; }
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern PropKind lbl_803A0280[7];
extern GP(char) lbl_80405778;               // object manager
extern GP(Camera) lbl_8040572C;          // camera manager
extern char lbl_803D5340[];              // message hub
void fn_8008F3E8(Prop*);
float fn_801CDFCC(S32*, float, float);       // random in [a, b]
void fn_800922E4(Prop*, float);
Debris* fn_800A08A0(void*, Desc*, const Vec3f&, Mtx33*, Vec3f*, Vec3f*, float, int, int, float);
int fn_800A09C4(Debris*, char*);
int fn_80190C20(const char*, const char*);      // strcmp
int fn_80190D44(const char*, const char*);
int fn_801C0A78(const char*, Vec3f*, int, int);        // sound by name at a position
int fn_801C0BD0(const char*, Prop*, float, float, int);
void fn_801CA6EC(char*, int, Prop*, Prop*, char*);     // post a message
void fn_801CA8D4(char*, int, Blast*, Prop*);
void fn_80215348(float, float, float, float, float, Camera*, Vec3f);   // camera shake
void fn_8020B34C(Prop*);
void fn_80253E94(char*, Debris*);
void fn_802760C4(char*, Desc*);
int fn_8028D774(const char*, Vec3f*, Vec3f*, int, int, float, float, int, float, float, int, int, int, int);
}
#define SCALE(d, e) { float t = d; t *= e; d = t; }
// Breaks the prop apart: every piece is turned into the prop's frame and becomes a debris object. Kinds 1..6 scatter
// sideways and up, kind 7 down, the rest fly out along their own offset (x4, 5 up); `push` is added to all. Then the
// break effect (per piece or once) and sound, an optional blast message and the "broken" notification.
extern "C" void fn_8008D7F0(Prop* p, Vec3f* push)
{
    PORT_TEMP0(Vec3f, at);
    for (Piece* n = p->pieces; n; n = n->next) {
        PORT_TEMP0(Vec3f, d);
        PORT_TEMP0(Vec3f, side);
        if (p->breakKind >= 1 && p->breakKind <= 6) {
            n->off = n->off * p->rot;
            d = n->off;
            d.Normalize();
            side = d;
            d += *push;
            SCALE(d.x, fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f));
            SCALE(d.z, fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f));
            SetY(d, 6.0f);
        } else if (p->breakKind == 7) {
            n->off = n->off * p->rot;
            d = n->off;
            d.Normalize();
            side = d;
            d += *push;
            SCALE(d.x, fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f));
            SCALE(d.z, fn_801CDFCC(&lbl_80405F88, -1.5f, 1.5f));
            SetY(d, -6.0f);
        } else {
            n->off = n->off * p->rot;
            d = n->off;
            d.Normalize();
            side = d * 4.0f;
            d *= 4.0f;
            d.y += 5.0f;
            d += *push;
        }
        PORT_TEMP0(Desc, desc);
        fn_802760C4(n->model, &desc);
        void* mem = ::operator new(0x37c);
        n->obj = fn_800A08A0(mem, &desc, p->pos + n->off, &p->rot, &d, &side, p->f794, p->f760, p->f764, 2.0f);
        fn_80253E94(lbl_80405778, n->obj);
        if (p->material[0]) fn_800A09C4(n->obj, p->material);
        if (p->effect[0] && p->effectPerPiece) {
            PORT_TEMP0(Vec3f, up); Zero(up); SetY(up, 1.0f);
            at = p->pos + n->off;
            fn_8028D774(p->effect, &at, &up, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        }
    }
    if (p->effect[0] && !p->effectPerPiece) {
        PORT_TEMP0(Vec3f, up); Zero(up); SetY(up, 1.0f);
        at = p->pos;
        AddY(at, 1.0f);
        fn_8028D774(p->effect, &at, &up, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    if (fn_80190D44(p->sound, "") == 0) {
        for (unsigned i = 0; i <= 6; i++) {
            if (fn_80190C20(lbl_803A0280[i].name, p->kind) == 0) {
                fn_801C0BD0(lbl_803A0280[i].sound, p, lbl_803A0280[i].volume, 0.0f, 0);
                break;
            }
        }
    } else {
        fn_801C0A78(p->sound, &p->pos, 0, 0);
    }
    if (p->f754) fn_8008F3E8(p);
    fn_800922E4(p, 0.0f);
    p->f7b0 = 0;
    p->f75c = 0;
    if (p->f704) {
        PORT_TEMP0(Blast, b);
        b.kind = 4;
        b.pos = p->pos;
        b.half = p->blastRadius * 0.5f;
        b.radius = p->blastRadius;
        b.power = p->blastPower;
        b.on = 1;
        fn_801CA8D4(lbl_803D5340, 0xb0015, &b, p);
        fn_80215348(0.5f, 0.25f, 20.0f, 5.0f, 15.0f, lbl_8040572C, p->pos);
    }
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, p->snd194);
}
