// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0x41000000,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0x41000000,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0x41000000,a1+0x630=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=1 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0,a1+0x630=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=0 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0x92610000,0x92610014=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=0,fn_80190C20=1 PPC_POKE=a1+0x7ac=0,a1+0x5fe=0,a1+0x630=0x41000000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80190D44=1,fn_80190C20=1 PPC_POKE=a1+0x7ac=0x92600000,0x92600014=0,a1+0x5fe=0,a1+0x630=0x41000000
#include "port/types.h"
#include "math/vec.h"
struct ModelDesc { S32 w[2]; };
struct Thrown { char pad0[0x128]; S32 mask; char pad12c[0x70]; F32 f19c, f1a0; char pad1a4[0x1d8]; };
extern "C" {
void fn_802760C4(void* model, ModelDesc* out);
Thrown* fn_800A08A0(void*, ModelDesc*, const Vec3f&, const Mtx33&, const Vec3f&, const Vec3f&, float, int, int, float);
void fn_80253E94(void* list, Thrown*);
int fn_800A09C4(Thrown*, const char*);
int fn_8028D774(const char*, const Vec3f*, const Vec3f*, int, int, float, float, int, float, float, int, int, int, int);
int fn_80190D44(const char*, const char*);   // strcmp
int fn_80190C20(const char*, const char*);   // stricmp
int fn_801C0BD0(const char*, void*, float, float, int);
int fn_801C0A78(const char*, const Vec3f*, int, int);
void fn_800922E4(void*, float);
void fn_8020B34C(void*);
void fn_801CA6EC(void*, int, void*, void*, void*);
extern GP(void) lbl_80405778;            // object list
extern char lbl_803D5340[];              // message hub
}
struct Piece { GP(void) model; GP(Thrown) obj; Vec3f pos; GP(Piece) next; };
struct Sound { char key[0x32]; char name[0x32]; F32 volume; };
extern "C" Sound lbl_803A0280[];         // break sound by kind
struct Prop {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x130]; char name[0x438];
    char kind[0x32]; char effect[0x32]; char bone[0x32]; char sound[0xce];
    char pad730[0x24]; S32 drops; char pad758[4]; S32 armed; S32 f760, f764; char pad768[0x2c]; F32 f794; char pad798[0x14];
    GP(Piece) pieces; S32 active;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Breaks the object apart without an impulse (see fn_8008D7F0): every piece is rotated into the object frame and
// spawned as a thrown object dropping straight down (velocity (0, -1, 0), spin = its own direction x4). Then the
// break effect at the object, the break sound and the "broken" notification.
extern "C" void fn_8008E868(Prop* p)
{
    Vec3f pos, dir, spin;
    for (Piece* c = p->pieces; c != 0; c = c->next) {
        c->pos = c->pos * p->rot;
        dir = c->pos;
        dir.Normalize();
        spin = dir * 4.0f;
        dir.x = 0.0f; dir.z = 0.0f; dir.y = -1.0f;
        ModelDesc d;
        fn_802760C4(c->model, &d);
        c->obj = fn_800A08A0(::operator new(0x37c), &d, p->pos + c->pos, p->rot, dir, spin, p->f794, p->f760, p->f764, 2.0f);
        fn_80253E94(lbl_80405778, c->obj);
        if (p->bone[0] != 0) fn_800A09C4(c->obj, p->bone);
    }
    if (p->effect[0] != 0) {
        pos = p->pos;
        fn_8028D774(p->effect, &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    if (fn_80190D44(p->sound, "") == 0) {
        for (unsigned i = 0; i <= 6; i++) {
            if (fn_80190C20(lbl_803A0280[i].key, p->kind) == 0) {
                fn_801C0BD0(lbl_803A0280[i].name, p, lbl_803A0280[i].volume, 0.0f, 0);
                break;
            }
        }
    } else {
        fn_801C0A78(p->sound, &p->pos, 0, 0);
    }
    fn_800922E4(p, 0.0f);
    p->active = 0;
    p->armed = 0;
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, p->name);
}
