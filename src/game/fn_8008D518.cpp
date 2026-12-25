// ppcdiff-plain: off the piece list at p+0x7ac must end; random memory makes it endless
// ppcdiff-run: PPC_POKE=a1+0x7ac=0,a1+0x5fc=0 PPC_RET=fn_80190D44=1
// ppcdiff-run: PPC_POKE=a1+0x7ac=0,a1+0x5fc=0x4100 PPC_RET=fn_80190D44=0,fn_80190C20=1
// ppcdiff-run: PPC_POKE=a1+0x7ac=0x92100000,0x92100014=0x92100100,0x92100114=0,a1+0x5fc=0x4100 PPC_RET=fn_80190D44=0 PPC_RETSEQ=fn_80190C20=1/1/0
// ppcdiff-run: PPC_POKE=a1+0x7ac=0x92100000,0x92100014=0,a1+0x5fc=0 PPC_RET=fn_80190D44=0,fn_80190C20=0 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Tint/animation pair taken from a model (fn_802760C4).
struct Desc { S32 a, b; };
struct Debris;
// One piece of a breakable prop: its model, the debris object made from it and its offset from the prop.
struct Piece { GP(char) model; GP(Debris) obj; Vec3f off; GP(Piece) next; };
struct Prop {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x130]; char snd194[0x438]; char kind[0x32];
    char effect[0x64]; char sound[0xfa]; S32 f75c; S32 f760; S32 f764; char pad768[0x2c]; F32 f794;
    char pad798[0x14]; GP(Piece) pieces; S32 f7b0;
};
struct PropKind { char name[0x32]; char sound[0x32]; F32 volume; };
extern "C" {
extern PropKind lbl_803A0280[7];
extern GP(char) lbl_80405778;               // object manager
extern char lbl_803D5340[];              // message hub
void fn_800922E4(Prop*, float);
Debris* fn_800A08A0(void*, Desc*, Vec3f*, Mtx33*, Vec3f*, Vec3f*, float, int, int, float);
int fn_80190C20(const char*, const char*);      // strcmp
int fn_80190D44(const char*, const char*);
int fn_801C0A78(const char*, Vec3f*, int, int);        // sound by name at a position
int fn_801C0BD0(const char*, Prop*, float, float, int);
void fn_801CA6EC(char*, int, Prop*, Prop*, char*);     // post a message
void fn_8020B34C(Prop*);
void fn_80253E94(char*, Debris*);
void fn_802760C4(char*, Desc*);
int fn_8028D774(const char*, Vec3f*, Vec3f*, int, int, float, float, int, float, float, int, int, int, int);
}
// Breaks a prop apart: every piece on its list has its offset turned by the prop's matrix and becomes a debris
// object there, registered with the object manager; the break effect plays one unit above the prop, the break sound
// is either the prop's own or the one of its kind; then the prop is retired and message 0x2005c is posted.
extern "C" void fn_8008D518(Prop* p)
{
    PORT_TEMP0(Vec3f, at);
    PORT_TEMP(Vec3f, zero)(0.0f, 0.0f, 0.0f);
    for (Piece* n = p->pieces; n; n = n->next) {
        n->off = n->off * p->rot;
        PORT_TEMP0(Desc, desc);
        fn_802760C4(n->model, &desc);
        void* mem = ::operator new(0x37c);
        PORT_TEMP(Vec3f, q)(p->pos + n->off);
        n->obj = fn_800A08A0(mem, &desc, &q, &p->rot, &zero, &zero, p->f794, p->f760, p->f764, 2.0f);
        fn_80253E94(lbl_80405778, n->obj);
    }
    if (p->effect[0]) {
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
    fn_800922E4(p, 0.0f);
    p->f7b0 = 0;
    p->f75c = 0;
    fn_8020B34C(p);
    fn_801CA6EC(lbl_803D5340, 0x2005c, p, p, p->snd194);
}
