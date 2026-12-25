#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Decals { char p0[0x10]; S32 kind; };
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x64 - 0x40]; Vec3f vel; char p70[0xc8 - 0x70]; F32 size; char pcc[0x200 - 0xcc];
    GP(Decals) decals; S32 leftDecal; S32 rightDecal; char p20c[0x36c - 0x20c]; F32 heading; char p370[0x632f - 0x370]; U8 leftBone, rightBone;
};
struct Ground { U32 type; char p4[0x1fc - 4]; S32 kind; bool Is(const TypeId& t) const { return (type & t.mask) == t.value; } };
struct Feet {
    GP(Player) player; char p4[0x128 - 4]; char surf[0x280c - 0x128]; S32 airborne; char p2810[0x2824 - 0x2810]; S32 onSurface; GP(Ground) ground; S32 surface;
};
extern "C" {
extern F32 lbl_80406F8C;                 // radians to degrees
extern TypeId kClass_Simple[];
extern S32 lbl_803A2D90[];               // per surface: footprint decal allowed
extern GP(char) lbl_803A2DE4[];          // per surface: walking step effect, leading foot
extern GP(char) lbl_803A2E38[];          // per surface: walking step effect, other foot
extern GP(char) lbl_803A2E8C[];          // per surface: running step effect, leading foot
extern GP(char) lbl_803A2EE0[];          // per surface: running step effect, other foot
int fn_801150AC(Player*, int);           // feet that touched down this frame (bit 1 left, bit 2 right)
int fn_80140F58(char*, int);             // surface kind
void fn_8013C8CC(Feet*, int);
Vec3f fn_8023BF5C(Player*, int);         // bone position
void fn_802EABA0(Decals* o, Vec3f* p, float t);   // footprint decal
void fn_80139748(Feet*, Vec3f*);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Player footsteps: for the feet that touched down (positions from the two foot bones, 0.05 above the player's
// origin height) a footprint decal where the surface takes one (not while standing on certain objects), the step
// handler fn_80139748, and the surface's step effects (running set above speed 3), scaled by the player's size.
extern "C" void Footprint(Feet* s)
{
    int feet = fn_801150AC(s->player, 0);
    if (!s->onSurface && s->airborne) return;
    int surf = fn_80140F58(s->surf, s->surface);
    fn_8013C8CC(s, surf);
    PORT_TEMP(Vec3f, left)(fn_8023BF5C(s->player, s->player->leftBone));
    SetY(left, s->player->pos.y + 0.05f);
    PORT_TEMP(Vec3f, right)(fn_8023BF5C(s->player, s->player->rightBone));
    right.y = s->player->pos.y + 0.05f;
    if (lbl_803A2D90[surf]) {
        int allow = 1;
        if (s->ground && s->ground->Is(kClass_Simple[0])) {
            switch (s->ground->kind) {
            case 1: case 2: case 8: case 9: case 10: case 0x7b: case 0x92: allow = 0; break;
            }
        }
        if (allow) {
            if (feet & 1) {
                s->player->decals->kind = s->player->leftDecal;
                fn_802EABA0(s->player->decals, &left, s->player->heading * lbl_80406F8C);
            }
            if (feet & 2) {
                s->player->decals->kind = s->player->rightDecal;
                fn_802EABA0(s->player->decals, &right, s->player->heading * lbl_80406F8C);
            }
        }
    }
    if (feet & 1) { PORT_TEMP(Vec3f, at)(left); fn_80139748(s, &at); }
    if (feet & 2) { PORT_TEMP(Vec3f, at)(right); fn_80139748(s, &at); }
    char* a;
    char* b;
    if (LenSq(s->player->vel) > 9.0f) {
        a = lbl_803A2E8C[surf];
        b = lbl_803A2EE0[surf];
    } else {
        a = lbl_803A2DE4[surf];
        b = lbl_803A2E38[surf];
    }
    char* l = 0;
    char* r = 0;
    switch (feet) {
    case 1: l = a; r = b; break;
    case 2: l = b; r = a; break;
    case 3: r = a; l = a; break;
    }
    ParticleEffect_Spawn(l, &left, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, s->player->size, 0, -1, 0, 0);
    ParticleEffect_Spawn(r, &right, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, s->player->size, 0, -1, 0, 0);
}
