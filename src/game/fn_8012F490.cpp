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
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);    // set an animation input
void fn_8012F080(Ability*);
void fn_8012F8C8(Ability*);
Vec3f fn_8023BF5C(Player*, int);         // bone position
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);       // drain the item meter
float fn_80182684(Inv*, int);
int CActor_GetBoneMatrixAlt(Player*, const char*);   // bone index
int ts_GetCurrentScript(Model*, int);            // current animation id
}
static inline bool Past(float now, float t) { return t < now; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }
// Breath-attack tick of a player component (s; *s = player). In animation 0x7101 the stream direction (s+0x330 =
// 4 units along the player's forward axis) and origin (s+0x33c = head bone + (0, 0.025, 0.3) in the player's frame)
// are refreshed; once the repeat time (s+0x32c) has passed, the attack either fires again (standing on the right
// ground, item meter at least player+0x328: consume the input, drain the meter, next shot in 0.1 s) or ends
// (fn_8012F8C8). Animation 0x101 starts it (fn_8012F080).
extern "C" void fn_8012F490(Ability* s)
{
    int a = (S16)ts_GetCurrentScript(s->pl->model, 0);
    if (a == 0x7101) {
        Zero(s->dir); SetZ(s->dir, 4.0f);
        s->dir = s->dir * s->pl->rot;
        Vec3f p(0.0f, 0.025f, 0.3f);
        p = p * s->pl->rot;
        int bone = CActor_GetBoneMatrixAlt(s->pl, "head");
        s->pos = fn_8023BF5C(s->pl, bone);
        s->pos += p;
        if (Past(gTime.time, s->next)) {
            if (s->mount->on && fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m328)) {
                CActor_SetAnimScriptVarInt(s->pl, "iSpiritAminalAttackState", 0, 0);
                fn_8011B0F8(s->pl->inv, 0, s->pl->m328);
                s->next = gTime.time + 0.1f;
            } else {
                fn_8012F8C8(s);
            }
        }
    } else if (a == 0x101) {
        fn_8012F080(s);
    }
}
