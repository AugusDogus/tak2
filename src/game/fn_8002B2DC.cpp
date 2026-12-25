#include "port/types.h"
extern "C" float lbl_80347410[];  // 1.0f, shared with the rest of the original TU
#define VEC_ONE lbl_80347410[0]
#include "math/vec.h"
struct Inventory { GP(void) items[4]; S32 f10; };
struct List { char pad[0x10]; S32 f10; };
struct Actor {
    char pad[0x34]; Vec3f pos;
    char pad2[0x27c - 0x40]; Vec3f pos27c;
    Vec3f GetPos() const { return pos27c; }
    char pad3[0x32c - 0x288]; S32 slot;
    char pad4[0x40c - 0x330]; Inventory inv;
    char pad5[0x115c - 0x420]; S32 f115c;
    char pad6[0x13a0 - 0x1160]; Vec3f target; char pad7[4]; Vec3f vel;
    char pad8[0x13d4 - 0x13bc]; S32 mode;
};
struct Level { S32 f0; S32 type; };
struct Game { char pad[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Game) gWorld;
extern F32 lbl_80347414[];
Actor* ts_PopActor(void* a, void* b, int c);
float ts_PopFloat(void* a, void* b);
int fn_8012A23C(int x);
void* fn_8012A260(void* item);
void fn_800E7C10(void* o);
void fn_800E7CA0(void* o);
void fn_8010F7AC(Actor* a, int x);
int fn_80146D00(S32* p, int x);
void RiftWorld_LaunchTakIntoRift(void* a, void* b) {
    int mode = 1;
    Actor* self = ts_PopActor(a, b, 0);
    Actor* other = ts_PopActor(a, b, 0);
    float speed = ts_PopFloat(a, b);
    int type = gWorld->level->type;
    if (type == 0x15) {
        mode = 2;
    } else if (type == 9) {
        if (self->slot == 4) {
            Inventory* inv = &self->inv;
            if (!fn_8012A23C(inv->f10)) goto done;
            void* o = fn_8012A260(inv->items[self->slot]);
            fn_800E7C10(o);
            fn_800E7CA0(o);
        }
    } else if (type == 15) {
        if (self->slot == 4) {
            Inventory* inv = &self->inv;
            if (fn_8012A23C(inv->f10))
                fn_800E7C10(fn_8012A260(inv->items[self->slot]));
        }
    }
done:
    fn_8010F7AC(self, 0);
    Vec3f dir;
    self->target = other->GetPos();
    dir = self->target - self->pos;
    dir.Normalize();
    self->vel = dir * speed;
    self->mode = mode;
    fn_80146D00(&self->f115c, 0x15);
    Vec3f& pos = self->pos;
    pos.y += lbl_80347414[0];
}
}
