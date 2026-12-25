// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
#include "port/types.h"
#include "math/vec.h"
struct ModelDesc { S32 w[2]; };
struct Thrown { char pad0[0x128]; S32 mask; char pad12c[0x70]; F32 f19c, f1a0; char pad1a4[0x1d8]; void SetF(float a, float b) { f19c = a; f1a0 = b; } };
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
static inline const Vec3f& Self2(const Vec3f& v) { return v; }
struct Piece { GP(void) model; GP(Thrown) obj; Vec3f pos; GP(Piece) next; const Vec3f& Pos() const { return pos; } Vec3f To(const Vec3f& o) const { return o - pos; } };
struct Sound { char key[0x32]; char name[0x32]; F32 volume; };
extern "C" Sound lbl_803A0280[];         // break sound by kind
struct Prop {
    char pad0[0x34]; Vec3f pos; Mtx33 rot; char pad64[0x130]; char name[0x438];
    char kind[0x32]; char effect[0x32]; char bone[0x32]; char sound[0xce];
    char pad730[0x24]; S32 drops; char pad758[4]; S32 armed; S32 f760, f764; char pad768[0x2c]; F32 f794; char pad798[0x14];
    GP(Piece) pieces; S32 active;
    const Vec3f& Pos() const { return pos; } Vec3f To(const Vec3f& o) const { return o - pos; }
    const Mtx33& Rot() const { return rot; }
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; Self(r).Set(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y); return r; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern S32 lbl_8040706C;
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8008BA90(char* kind, GP(Piece)* pieces);
void fn_801B20C4(const Vec3f&);
void fn_8008F3E8(Prop*);
}
// Breaks the object apart away from an impact: every piece is rotated into the object frame and thrown toward
// `target` at a random speed, spinning about the axis across the impact direction d. Then the break effect,
// the break sound and the item drops, and the object is reset.
extern "C" void fn_8008EC84(Prop* p, const Vec3f& target, const Vec3f& d)
{
    Vec3f pos, away, up, side;
    away = -d * 10.0f;
    SetY(away, -0.1f);
    up.Set(0.0f, 1.0f, 0.0f);
    side = -Cross(d, up);
    fn_8008BA90(p->kind, &p->pieces);
    for (Piece* c = p->pieces; c != 0; c = c->next) {
        Vec3f dir, spin;
        c->pos = c->pos * p->rot;
        dir = target - p->Pos();
        dir.Normalize();
        dir *= fn_801CDFCC(&lbl_80405F88, 1.5f, 2.5f);
        { float y = dir.y; dir.y = y * fn_801CDFCC(&lbl_80405F88, 1.0f, 2.0f); }
        spin = side * fn_801CDFCC(&lbl_80405F88, 2.0f, 5.5f);
        ModelDesc m;
        fn_802760C4(c->model, &m);
        c->obj = fn_800A08A0(::operator new(0x37c), &m, p->pos + c->pos, p->rot, dir, spin, p->f794, 0, p->f764, 2.0f);
        dir = target - c->pos;
        dir.Normalize();
        fn_801B20C4(Vec3f(away));
        c->obj->SetF(0.001f, 999.99994f);
        c->obj->mask = lbl_8040706C;
        fn_80253E94(lbl_80405778, c->obj);
        if (p->bone[0] != 0) fn_800A09C4(c->obj, p->bone);
    }
    if (p->effect[0] != 0) {
Vec3f dir; Zero(dir); SetY(dir, 1.0f);pos = p->pos;Self(pos).y += 1.0f;
        fn_8028D774(p->effect, &pos, &dir, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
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
    if (p->drops != 0) fn_8008F3E8(p);
    fn_800922E4(p, 0.0f);
    p->active = 0;
    p->armed = 0;
    fn_8020B34C(p);
}
