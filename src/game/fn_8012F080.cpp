#include "port/types.h"
#include "math/vec.h"
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct Model;
struct Inv;
struct Player {
    char pad[0x40]; Mtx33 rot; char pad64[0x1c]; GP(Model) model; char pad84[0x2a4]; F32 m328; char pad32c[0x58cc]; GP(Inv) inv;
};
struct Mount { char pad[0x2824]; S32 on; };
struct Ability { GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x238]; F32 next; Vec3f dir; Vec3f pos; };
extern "C" {
extern Clock gTime;               // game clock
int CAvatar_StartAnimation(Player*, int, int, int, int, int);  // start a move
void fn_801194EC(Player*, Vec3f*, Vec3f*);
Vec3f fn_8023BE1C(Player*, int, Vec3f*); // bone-space point to world
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);       // drain the item meter
float fn_80182684(Inv*, int);
int CActor_GetBoneMatrixAlt(Player*, const char*);   // bone index
int ts_GetCurrentScript(Model*, int);            // current animation id
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }
// Fire the charged shot of a player component (s; *s = player) unless move 0x7100 is already playing: the refire
// time +0x32c is set; with the charge enabled and at least 600 in the power meter, the move starts, 500 is taken,
// the shot velocity (+0x330) becomes 4.5 along the player's forward axis and the muzzle (+0x33c) the point
// (0, -0.4, 0.25) in the player's frame taken through the named bone; then the shot is launched.
extern "C" void fn_8012F080(Ability* s)
{
    if ((S16)ts_GetCurrentScript(s->pl->model, 0) == 0x7100) return;
    s->next = gTime.time + 0.1f;
    if (!s->mount->on) return;
    if (!fn_8011A730(s->pl->inv)) return;
    if (!HasPower(s->pl, 600.0f)) return;
    CAvatar_StartAnimation(s->pl, 0x7100, 1, 1, 0, 1);
    fn_8011B0F8(s->pl->inv, 0, 500.0f);
    Zero(s->dir); SetZ(s->dir, 4.5f);
    s->dir = s->dir * s->pl->rot;
    Vec3f p(0.0f, -0.4f, 0.25f);
    p = p * s->pl->rot;
    int bone = CActor_GetBoneMatrixAlt(s->pl, "head");
    s->pos = fn_8023BE1C(s->pl, bone, &p);
    fn_801194EC(s->pl, &s->pos, &s->dir);
}
