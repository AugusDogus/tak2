#include "port/types.h"
#include "math/vec.h"
struct TypeId { S32 value, mask; };
struct State;
struct Model;
// camera mode settings; the copy constructor is out of line
struct CamSettings {
    char p0[0x110]; F32 height; char p114[0x1c];
    CamSettings(const CamSettings&) asm("fn_8000FC28");
};
struct Inv {
    char p0[0x1b8];
    S32 state;
};
struct CamMgr {
    char p0[0x70];
    char modes[4];
};
struct Ability {
    char p0[0x10d4];
    CamSettings cam;
};
struct Mover { S32 type; int Is(const TypeId* t) const { return (type & t->mask) == t->value; } };
struct Contact { S32 on; GP(Mover) mover; S32 id; F32 dist; };
struct ContactProp { char p0[4]; virtual void Get(Contact*); };
struct FloatProp { char p0[4]; virtual void Set(F32*); };
struct FlagProp { char p0[4]; virtual void Set(S32*); virtual void Get(S32*); };
static inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Player {
    char p0[0x40];
    Mtx33 rot;
    Vec3f vel;
    char p70[0x4];
    F32 turnRate;
    char p78[0x164];
    U32 flags;
    char p1e0[0x10c];
    F32 cost;
    char p2f0[0xb4];
    Vec3f oldVel;
    char p3b0[0xc];
    GP(ContactProp) contact;
    char p3c0[0x4];
    GP(FloatProp) ground;
    char p3c8[0x18];
    GP(FlagProp) control;
    char p3e4[0x54];
    GP(Ability) ability;
    char p43c[0x5788];
    GP(CamMgr) cams;
    char p5bc8[0x30];
    GP(Inv) inv;
    char p5bfc[0x928];
    S32 f6524;
    void SetGround(float y) { F32 v = y; ground->Set(&v); }
};
struct Tune {
    char p0[0x60];
    F32 f60;
};
struct Anims {
    GP(Tune) tune;
};
struct State {
    GP(Player) pl;
    char p4[0x124];
    Anims aim;
    char p12c[0x4a8];
    F32 f5d4;
    char p5d8[0x2220];
    F32 speed;
    char p27fc[0x28];
    Contact hit;
    char p2834[0x10];
    Vec3f pos;
    char p2850[0x4];
    F32 longSpeed;
    Contact cur;
    char p2868[0x48];
    Vec3f move;
    char p28bc[0x28];
    F32 f28e4;
    F32 f28e8;
};
struct Cam;
extern "C" {
extern TypeId lbl_803C5DCC[];                 // class id / mask
void AvatarSetScriptVarFloat(Player*, const char*, float, int);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
int fn_8011A730(Inv*);
float fn_80182684(Inv*, int);
Cam* CameraList_Find(char*, int);
void fn_800FE834(Cam*, int, float);
void fn_80138770(State*);
float fn_80140E24(Anims*, int, int);
int fn_8011B0F8(Inv*, int, float);
}
static inline int Flag(int x) { int r = 0; if (x) r = 1; return r; }
static inline int On(int x) { int r = 1; if (!x) r = 0; return r; }
static inline int Both(int a, int b) { return On(a) & On(b); }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }

// Per-frame debug HUD update of the camera/controller object p (*p = the game object).
extern "C" void fn_80135FC0(State* p)
{
    AvatarSetScriptVarFloat(p->pl, "previousLongitudinalSpeed", p->longSpeed, 0);
    p->longSpeed = (p->pl->rot * p->move).Ref().z;
    if (!(p->longSpeed >= 0.0f)) p->longSpeed = 0.0f;
    p->pl->contact->Get(&p->hit);
    if (p->hit.on) p->pl->SetGround(p->pos.y);
    S32 control;
    p->pl->control->Get(&control);
    CActor_SetAnimScriptVarInt(p->pl, "onGround", Flag(p->hit.on), 0);
    CActor_SetAnimScriptVarInt(p->pl, "underControl", Flag(control), 0);
    AvatarSetScriptVarFloat(p->pl, "turnRate", p->pl->turnRate, 0);
    AvatarSetScriptVarFloat(p->pl, "longitudinalSpeed", p->longSpeed, 0);
    AvatarSetScriptVarFloat(p->pl, "verticalSpeed", p->pl->vel.y, 0);
    AvatarSetScriptVarFloat(p->pl, "previousVerticalSpeed", p->pl->oldVel.y, 0);
    CActor_SetAnimScriptVarInt(p->pl, "jujuOn", Both(fn_8011A730(p->pl->inv), HasPower(p->pl, p->pl->cost)), 0);
    if (p->hit.on && !p->cur.on && !(p->pl->oldVel.y >= p->aim.tune->f60)) {
        if (!p->hit.mover || !p->hit.mover->Is(lbl_803C5DCC)) CActor_SetAnimScriptVarInt(p->pl, "trampSupport", 0, 0);
        else CActor_SetAnimScriptVarInt(p->pl, "trampSupport", 1, 0);
    }
    if (p->hit.on && !p->cur.on) {
        if (p->hit.mover && p->hit.mover->Is(lbl_803C5DCC)) {
            p->pl->flags |= 2;
        } else {
            if (p->pl->flags & 2) {
                Cam* cam = CameraList_Find(p->pl->cams->modes, 0xa);
                CamSettings set = p->pl->ability->cam;
                fn_800FE834(cam, 0, set.height);
            }
            p->pl->flags &= ~2;
        }
    }
    fn_80138770(p);
    if (!p->cur.on || !p->hit.on) {
        p->f28e8 = p->pl->vel.y;
    } else {
        float a = p->f5d4;
        float b = p->f28e4;
        float den = b + a;
        float num = b * p->pl->vel.y + a * p->f28e8;
        if (!IsZero(den, num)) p->f28e8 = num / den;
    }
    if (p->pl->f6524 > 0 && p->hit.on && fn_8011A730(p->pl->inv) && !(p->pl->inv->state >= 9 && p->pl->inv->state <= 12)) {
        float k = p->speed / fn_80140E24(&p->aim, p->hit.id, p->hit.on);
        fn_8011B0F8(p->pl->inv, 0, p->pl->cost * p->f28e4 * k);
    }
}
