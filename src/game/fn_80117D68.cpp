// ppcdiff: vstk=0 vfill=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Rot33 {
    F32 m[9];
    Rot33& operator=(const Rot33& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Pair { S32 a, b; };
struct Entity { char pad[0x108]; S32 id; };
// Animation property (vptr at +4): slot 1 reads the current value.
struct Prop { S32 pad; virtual void Set(void* in); virtual void Get(void* out); };
struct Props {
    GP(Prop) p[13];
    void Get(int i, void* out) { p[i]->Get(out); }
};
struct Inventory { char pad[0x220]; virtual int Size(); virtual void Pack(char* dst, int save); };
struct SaveState {
    Vec3f f0, fc, f18, f24, f30, f3c, f48, f54, f60, f6c;   // 0x00
    Pair f78;
    Vec3f f80, f8c, f98;
    Vec3f trailPos[20];           // 0xa4
    Vec3f f194;
    Rot33 rot;                    // 0x1a0
    S32 f1c4;
    F32 f1c8, f1cc, f1d0, f1d4, f1d8, f1dc, f1e0, f1e4;
    F32 trailAngle[20];           // 0x1e8
    S32 f238;
    S32 trailOn[20];              // 0x23c
    S32 id[4];                    // 0x28c
    S32 f29c;
    U32 b0 : 1, b1 : 1, b2 : 1;   // 0x2a0
    S32 f2a4, f2a8, f2ac;
    char f2b0[0x44];
    char f2f4[0x18];
    char f30c[0x18];
    S32 f324, f328;
};
struct Object { char pad0[0x30]; VS8(a) VS8(b) VS1(c) virtual void Init(); VS2(d) virtual void Start(); };
struct Player : Object {
    Vec3f pos;                    // 0x34
    char p40[0x190];
    Vec3f f1d0; S32 f1dc; char p1e0[4]; F32 f1e4;
    char p1e8[0x34]; F32 f21c, f220; char p224[0x110];
    Vec3f f334, f340, f34c, f358; char p364[8];
    F32 f36c, f370; Vec3f f374; Rot33 f380; Vec3f f3a4, f3b0;
    Props props;                  // 0x3bc
    char p3f0[0x5808]; GP(Inventory) inv;   // 0x5bf8
    char p5bfc[0x500]; S32 slot;  // 0x60fc
    char p6100[0x90];
    Vec3f trailPos[20];           // 0x6190
    F32 trailAngle[20];           // 0x6280
    S32 trailOn[20];              // 0x62d0
    S32 restoring; char p6324[0x10]; F32 f6334, f6338; char p633c[0xc];
    Vec3f f6348, f6354; char p6360[4]; GP(Entity) f6364; char p6368[0x150];
    F32 f64b8; Vec3f f64bc, f64c8; char p64d4[4];
    GP(Entity) f64d8; GP(Entity) f64dc; GP(Entity) f64e0; char p64e4[4];
    Pair f64e8; Vec3f f64f0, f64fc; char p6508[0x1c]; S32 f6524;
};
struct Camera { char pad[0x260]; };
struct Game { char pad[0x2d18]; Camera cam[4]; };
extern "C" {
int fn_80117CD0(Player*);
int fn_80117CD8(Player*);
Entity* fn_8010F4E0(Player*);
void fn_8011A864(Inventory*);
Game* fn_80066874();
void fn_800FC350(Camera*);
int fn_8023D070(Player*);
void fn_80110C5C(Player*, int);
}

// Player state archive: save != 0 copies the player's state into s (positions, rotation, scalars, the 20 trail records, ids of
// the held objects and the animation properties), save == 0 restores it and re-initialises the camera and helpers. The
// inventory packs its own part behind the block; when saving, the total size is returned.
extern "C" int fn_80117D68(Player* p, SaveState* s, int save) {
    float f31;
    if (save) {
        s->f0 = p->f1d0;
        s->fc = p->f334;
        s->f18 = p->f340;
        s->f24 = p->f34c;
        s->f30 = p->f358;
        s->f3c = p->f374;
        s->f48 = p->f3a4;
        s->f54 = p->f3b0;
        s->f60 = p->f6348;
        s->f6c = p->f6354;
        s->f78 = p->f64e8;
        s->f80 = p->f64f0;
        s->f8c = p->f64bc;
        s->f98 = p->f64c8;
        s->rot = p->f380;
        s->f1c4 = p->f6524;
        s->f1c8 = p->f1e4;
        s->f1cc = p->f21c;
        s->f1d0 = p->f220;
        s->f1d4 = p->f36c;
        s->f1d8 = p->f370;
        s->f1dc = p->f6334;
        s->f1e0 = p->f6338;
        s->f1e4 = p->f64b8;
        s->f238 = p->f1dc;
        s->f194 = p->f64fc;
        for (int i = 0; i < 20; i++) {
            s->trailOn[i] = p->trailOn[i];
            s->trailAngle[i] = p->trailAngle[i];
            s->trailPos[i] = p->trailPos[i];
        }
        s->id[0] = 0;
        s->id[1] = 0;
        s->id[2] = 0;
        s->id[3] = 0;
        if (p->f6364) s->id[0] = p->f6364->id;
        if (p->f64d8) s->id[1] = p->f64d8->id;
        if (p->f64dc) s->id[2] = p->f64dc->id;
        if (p->f64e0) s->id[3] = p->f64e0->id;
        PORT_TEMP0(S32, on);
        p->props.Get(0, &on);
        s->b0 = on;
        p->props.Get(4, &on);
        s->b1 = on;
        p->props.Get(9, &on);
        s->b2 = on;
        p->props.Get(2, &s->f2a4);
        p->props.Get(3, &s->f2a8);
        p->props.Get(5, &s->f2ac);
        p->props.Get(1, &s->f2b0);
        p->props.Get(12, &s->f2f4);
        p->props.Get(10, &s->f30c);
        PORT_TEMP0(GP(Entity), e);
        p->props.Get(7, &e);
        if (e) s->f324 = e->id;
        else s->f324 = 0;
        Entity* e2 = fn_8010F4E0(p);
        if (e2) s->f328 = e2->id;
        else s->f328 = 0;
    } else {
        p->restoring = 1;
        p->f1d0 = s->f0;
        p->f334 = s->fc;
        p->f340 = s->f18;
        p->f34c = s->f24;
        p->f358 = s->f30;
        p->f374 = s->f3c;
        p->f3a4 = s->f48;
        p->f3b0 = s->f54;
        p->f6348 = s->f60;
        p->f6354 = s->f6c;
        p->f64e8 = s->f78;
        p->f64f0 = s->f80;
        p->f64bc = s->f8c;
        p->f64c8 = s->f98;
        p->f380 = s->rot;
        p->f6524 = s->f1c4;
        p->f1e4 = s->f1c8;
        f31 = s->f1cc;
        p->f21c = f31;
        p->f220 = s->f1d0;
        p->f36c = s->f1d4;
        p->f370 = s->f1d8;
        p->f6334 = s->f1dc;
        p->f6338 = s->f1e0;
        p->f64b8 = s->f1e4;
        p->f1dc = s->f238;
        p->f64fc = s->f194;
        for (int i = 0; i < 20; i++) {
            p->trailOn[i] = s->trailOn[i];
            p->trailAngle[i] = s->trailAngle[i];
            p->trailPos[i] = s->trailPos[i];
        }
        p->f64d8 = 0;
    }
    char* data = (char*)s;
    data += fn_80117CD0(p);
    p->inv->Pack(data, save);
    data += p->inv->Size();
    if (!save) {
        if (p->trailOn[0]) {
            p->pos = p->trailPos[0];
            p->f36c = p->trailAngle[0];
        }
        fn_8011A864(p->inv);
        p->Init();
        p->Start();
        fn_800FC350(&fn_80066874()->cam[p->slot]);
        fn_8023D070(p);
        fn_80110C5C(p, 0);
        p->f21c = f31;
        p->restoring = save;
        return 0;
    } else {
        return fn_80117CD8(p);
    }
}
