#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Flags {
    U32 v;
    Flags() {}
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    void operator|=(const Flags& o) { v |= o.v; }
};
struct Player;
typedef void (Player::*Method)();
struct Rot {
    F32 m[9];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
struct Lazy { S32 valid; GP(char) vt; GP(Player) owner; Method fn; F32 value; void Set(Player* o, Method f) { owner = o; fn = f; } };
struct Link { char pad[0x20]; GP(Rot) f20; GP(void) f24; void Set(Rot* a, void* b) { f20 = a; f24 = b; } };
struct State { char pad[4]; virtual void Go(); };
struct Node { char pad[0xa]; S16 s0a; };
struct Model {
    char pad[0x90]; GP(Node) node; char p94[6]; S16 s9a; char p9c[8]; F32 fa4; char pa8[2]; U16 uaa; char pac[0x24];
    char name[0x30]; GP(Player) owner;       // 0xd0, 0x100
};
struct Particles { char pad[0x24]; F32 f24; void SetRate(float r) { f24 = r * 0.5f; } };
struct Powers { char pad[0x218]; S32 show; };
struct Trail { S32 f0; F32 f4, f8; char pc[0x1c]; S16 s28; S32 f2c; void SetSize(float a, float b) { f8 = a; f4 = b; } };
struct LevelInfo { S32 x; S32 world; };
struct Globals { char pad0[0x3a0]; GP(LevelInfo) info; int World() { return info->world; } };
struct WorldDef { char pad[0x20]; U32 flags; char p24[0x10]; };
struct Save { char pad[0x15c]; char store[0x535c]; S32 busy; };
struct Files { GP(char) path; char p4[0x10]; inline void GetPath(char* out); };
struct Entity {                              // the vtable pointer follows the data, at 0x30
    char pad0[0x10]; Flags flags; U32 f14; char p18[0x10]; S32 f28; char p2c[4];
    VS8(a) VS8(b) VS1(c) virtual void Call17();
    VS8(d) VS8(e) VS3(f) virtual void Call37(int);
};
struct Player : Entity {
    Vec3f pos; Rot rot; Vec3f vel, v70;      // 0x34, 0x40, 0x64, 0x70
    S32 f7c; GP(Model) model; char p84[0x30]; F32 fb4; char pb8[0x20]; GP(void) fd8; char pdc[0x2c];
    U32 f108; char p10c[0x2c]; Link link; char p160[0x34];
    char events[0x1c];                       // 0x194
    F32 f1b0, f1b4; U8 f1b8; char p1b9[7]; F32 f1c0, f1c4; char p1c8[8];
    Vec3f f1d0; S32 f1dc; char p1e0[4]; F32 f1e4; char p1e8[0x18];
    GP(Trail) f200; S32 f204, f208; char p20c[0xc]; S32 f218; char p21c[4]; F32 f220, f224; char p228[4];
    char m22c[0x100]; S32 f32c; GP(void) f330; char p334[0xc]; char f340[0x18];
    Vec3f spine; S32 f364; char p368[4]; F32 f36c; char p370[0x78]; GP(Lazy) f3e8; char p3ec[0x20];
    GP(State) states[12];                    // 0x40c
    char p43c[0x5764]; S32 f5ba0, f5ba4, f5ba8;
    Lazy lazy;                               // 0x5bac
    GP(void) f5bc4; S32 f5bc8, f5bcc; char p5bd0[0xc]; S32 f5bdc; char p5be0[0x18]; GP(Powers) powers;
    char m5bfc[0x3e4]; char m5fe0[0x11c]; S32 slot; char p6100[0x88]; GP(void) f6188; GP(void) f618c; char p6190[0x194];
    U8 thwark, bolas, claws, snowboard, barrel, kayak, dreamshaker, spineId, bigf, head, handright, footLeft, footRight;
    char p6331[3]; F32 f6334, f6338; S32 f633c, f6340, f6344; char p6348[0x18]; GP(Particles) f6360; S32 f6364, f6368;
    char p636c[0x19c]; S32 f6508, f650c, f6510; char p6514[0x230]; S32 f6744, f6748, f674c, f6750; F32 f6754;
    void Hook() asm("fn_80115010");
};
extern "C" {
extern WorldDef gLevels[];
extern F32 lbl_803D5280[];
extern char gEvents[];
extern Files gDataPath;
extern GP(Save) gGame;
extern GP(Globals) gWorld;
extern GP(void) gWorldFx40;
extern GP(void) gTracks;
extern GP(void) gSplashes;
extern const Flags lbl_80405BD0, lbl_80405BD4, lbl_80405BD8, lbl_80405BDC;
extern const U32 kLayerAll;
void ScriptThunk_ShowBoneWeapon(); void ScriptThunk_SetAnimationRate(); void ScriptThunk_ShowSnowboard(); void ScriptThunk_OffsetActor(); void ScriptThunk_SetCamTarget(); void ScriptThunk_AvatarTriggerEvent();
void ScriptThunk_ClearTripTriggerFlag(); void ScriptThunk_TempAvatarPlaySfx(); void ScriptThunk_AvatarSay(); void ScriptThunk_AvatarShowParticleEffect(); void ScriptThunk_AvatarStopLoopSfx(); void ScriptThunk_PlayIdleVoiceOver();
void ScriptThunk_PlaySplatVoiceOver(); void ScriptThunk_AvatarAdjustHealth(); void ScriptThunk_AvatarCheckCamNoY(); void ScriptThunk_AvatarOnSurface(); void ScriptThunk_DebugSignal();
char* strcpy(char*, const char*);
int fn_802503A4(Player*, void*);
int strcasecmp(const char*, const char*);      // strcmp
char* strcat(char*, const char*);          // strcat
char* strcpy(char*, const char*);          // strcpy, not inlined
int AvatarRegisterScriptFunction(Player*, void (*)(), const char*, Player*, int);
void fn_8011D9E4(char*, void*);
void fn_8011A05C(char*);
int ParticleEmitter_Create(const char*, Vec3f*, Vec3f*, int, int, int, int, int, int);
int fn_802F702C(void*, const char*);
Particles* fn_802F70E8(void*, int);
void fn_8025145C(Player*, int);
int fn_80251500(Player*, const char*);
void fn_80251C28(Player*);
int fn_80251C44(Player*, const char*, const Vec3f&);
int fn_80251DF4(Player*, const char*, const Vec3f&);
void fn_8010F520(Player*, int);
void fn_8011CACC(char*, char*, char*, Player*);
void fn_8023B708(Player*, char*, char*, int, char*, int);
void fn_8011D124(char*);
void fn_8010F268(Player*);
void AvatarSetScriptVarFloat(Player*, const char*, float, int);
void fn_8010FA04(Player*);
void fn_80115A54(Player*, float);
void fn_8023C384(Player*, int);
void* fn_8028AC10();
void CEventDispatcher_Register(char*, char*, unsigned);
void fn_802FC268(void*, F32*);
int CActor_GetBoneMatrix(Player*, const char*, U8*);
void fn_8023BD50(Player*, int, int);
Vec3f fn_8023BAB8(Player*, int);
int LoadContext__SetBasePath(Files*, const char*);
int GroundDecalMgr__LoadDecalModel(void*, Files*, const char*);
Trail* GroundDecalMgr__CreateSet(void*, int, int);
int fn_8023B9D0(Player*, int);
void* fn_80286054(const char*, Player*, int, float, float);
void fn_8028741C(void*, int);
void fn_8011A864(Powers*);
int CPersistentData_GetInt(char*, const char*);
void fn_80051CB0(int, int);
void fn_80052554(int, Player*);
void fn_8010C1D0(Player*, int, int);
}
inline void Files::GetPath(char* out) { strcpy(out, path); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline int Unlocked(const char* name) { int r = CPersistentData_GetInt(gGame->store, name); int has = 1; if (!r) has = 0; return has; }

// Player set-up after construction: flags and model name, base name ("dave", "snowdave" on the snowboard levels),
// the 17 script handlers, level-specific extras, the 12 states, identity transform, the bone ids read from the
// model, foot effects, and the unlockable features (hidden on some levels). Returns the base class's result.
extern "C" int fn_8010B368(Player* p, void* unused, char* prefix, void* id, int p5, void* buffer, int slot, void* control, void* camera)
{
    int ret = fn_802503A4(p, id);
    strcpy(p->model->name, "Avatar");
    p->flags |= lbl_80405BD0 | lbl_80405BDC | lbl_80405BD8;
    int none = 0;
    if (p5) p->flags |= lbl_80405BD4;
    p->f14 = kLayerAll;
    p->f330 = buffer;
    p->slot = slot;
    p->f5bcc = none;
    p->f5bc4 = camera;
    p->f5bdc = none;
    char name[0x100];
    if (gWorld->World() > 0x18 && gWorld->World() <= 0x1b) strcpy(name, "snowdave");
    else strcpy(name, "dave");
    char alt[0x100];
    if (strcasecmp(name, "dave") == 0) {
        strcpy(alt, "dave");
        strcat(alt, "2");
    } else {
        alt[0] = 0;
    }
    p->model->owner = p;
    AvatarRegisterScriptFunction(p, ScriptThunk_ShowBoneWeapon, "ShowBoneWeapon", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_SetAnimationRate, "SetAnimationRate", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_ShowSnowboard, "ShowSnowboard", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_OffsetActor, "OffsetActor", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_SetCamTarget, "SetCamTarget", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarTriggerEvent, "AvatarTriggerEvent", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_ClearTripTriggerFlag, "ClearTripTriggerFlag", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_TempAvatarPlaySfx, "TempAvatarPlaySfx", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarSay, "AvatarSay", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarShowParticleEffect, "AvatarShowParticleEffect", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarStopLoopSfx, "AvatarStopLoopSfx", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_PlayIdleVoiceOver, "PlayIdleVoiceOver", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_PlaySplatVoiceOver, "PlaySplatVoiceOver", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarAdjustHealth, "AvatarAdjustHealth", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarCheckCamNoY, "AvatarCheckCamNoY", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_AvatarOnSurface, "AvatarOnSurface", p, 0);
    AvatarRegisterScriptFunction(p, ScriptThunk_DebugSignal, "DebugSignal", p, 0);
    fn_8011D9E4(p->m5bfc, control);
    fn_8011A05C(p->m5fe0);
    Zero(p->f1d0);
    p->f1e4 = 0.0f;
    p->f6360 = 0;
    p->f6344 = 0;
    p->f633c = 0;
    p->f6340 = 0;
    switch (gWorld->World()) {
    case 0x19: case 0x1a: case 0x1b:
        p->f633c = ParticleEmitter_Create("SB_Snowboard_Spray", &p->pos, &p->vel, 0, 0, 0, 0, 0, -1);
        p->f6340 = ParticleEmitter_Create("TurboTrail", &p->pos, &p->vel, 0, 0, 0, 0, 0, -1);
        if (gTracks) {
            int i = fn_802F702C(gTracks, "miscobj\\snowtrak.dbl");
            if (i >= 0) {
                p->f6360 = fn_802F70E8(gTracks, i);
                if (p->f6360) p->f6360->SetRate(0.25f);
            }
        }
        break;
    case 0x15: case 8: case 0x27:
        fn_8025145C(p, 2);
        fn_80251500(p, "kayak");
        fn_80251500(p, "pelvis");
        fn_80251C28(p);
        p->Call37(1);
        fn_80251C44(p, "kayak", Vec3f(0.75f, 0.5f, 1.0f));
        fn_80251DF4(p, "kayak", Vec3f(0.0f, 0.125f, 0.0f));
        fn_80251C44(p, "pelvis", Vec3f(2.0f, 2.0f, 5.0f));
        fn_80251DF4(p, "pelvis", Vec3f(0.0f, 0.0f, 0.3f));
        break;
    case 0xf:
        p->f5ba4 = 0;
        p->f5ba0 = 1;
        break;
    }
    p->lazy.Set(p, &Player::Hook);
    p->f3e8 = &p->lazy;
    fn_8010F520(p, 0);
    p->f32c = 12;
    fn_8011CACC(p->m22c, name, prefix, p);
    fn_8023B708(p, name, name, 0xffff, alt, 0xffff);
    for (int i = 0; i < 12; i++) p->states[i]->Go();
    fn_8011D124(p->m22c);
    fn_8010F268(p);
    Zero(p->pos);
    p->rot.SetIdentity();
    Zero(p->vel);
    Zero(p->v70);
    p->spine.Set(0.0f, 0.0f, 0.0f);
    p->f218 = 0;
    p->f1dc = 0;
    p->f6368 = 0;
    p->f36c = 0.0f;
    AvatarSetScriptVarFloat(p, "currentTime", lbl_803D5280[0], 0);
    p->f364 = 1;
    p->link.Set(&p->rot, p->f340);
    fn_8010FA04(p);
    p->Call17();
    p->f224 = 0.0f;
    p->f220 = 1.0f;
    fn_80115A54(p, 1.0f);
    fn_8023C384(p, 1);
    p->fb4 = 0.3f;
    p->fd8 = fn_8028AC10();
    CEventDispatcher_Register(gEvents, p->events, 0x10000);
    p->f1b8 = 10;
    p->f1b0 = 0.25f;
    p->f1b4 = 2.0f;
    p->f1c4 = 4.0f;
    p->f1c0 = -0.75f;
    fn_802FC268(gSplashes, &p->f1b0);
    if (CActor_GetBoneMatrix(p, "thwark", &p->thwark)) fn_8023BD50(p, p->thwark, 1);
    if (CActor_GetBoneMatrix(p, "snowboard", &p->snowboard)) fn_8023BD50(p, p->snowboard, 0);
    if (CActor_GetBoneMatrix(p, "barrel", &p->barrel)) fn_8023BD50(p, p->barrel, 0);
    if (CActor_GetBoneMatrix(p, "kayak", &p->kayak)) fn_8023BD50(p, p->kayak, 0);
    if (CActor_GetBoneMatrix(p, "dreamshaker", &p->dreamshaker)) fn_8023BD50(p, p->dreamshaker, 0);
    if (CActor_GetBoneMatrix(p, "thwark", &p->thwark)) fn_8023BD50(p, p->thwark, 0);
    if (CActor_GetBoneMatrix(p, "bolas", &p->bolas)) fn_8023BD50(p, p->bolas, 0);
    if (CActor_GetBoneMatrix(p, "claws", &p->claws)) fn_8023BD50(p, p->claws, 0);
    CActor_GetBoneMatrix(p, "bigf!2", &p->bigf);
    p->f6334 = 1.0f;
    p->f6338 = 1.0f;
    if (CActor_GetBoneMatrix(p, "spine1", &p->spineId)) {
        p->spine = fn_8023BAB8(p, p->spineId);
        const Vec3f& s = p->spine;
        if (__builtin_fabsf(s.x) >= 0.1f || __builtin_fabsf(s.z) >= 0.1f || s.y > 0.8f || !(s.y >= 0.2f))
            p->spine.Set(0.0f, 0.39561f, -0.0186f);
    } else {
        p->spineId = 0xff;
        Zero(p->spine);
    }
    p->f6754 = 0.0f;
    p->f6744 = 0;
    p->f6748 = 0;
    p->f6750 = 0;
    CActor_GetBoneMatrix(p, "head", &p->head);
    CActor_GetBoneMatrix(p, "handright", &p->handright);
    CActor_GetBoneMatrix(p, "footLeft", &p->footLeft);
    CActor_GetBoneMatrix(p, "footRight", &p->footRight);
    if (p->model->node) p->model->node->s0a = -1;
    char path[0x78];
    Files* files = &gDataPath;
    files->GetPath(path);
    LoadContext__SetBasePath(files, "miscobj\\");
    p->f204 = GroundDecalMgr__LoadDecalModel(gWorldFx40, files, "lfoot");
    p->f208 = GroundDecalMgr__LoadDecalModel(gWorldFx40, files, "rfoot");
    p->f200 = GroundDecalMgr__CreateSet(gWorldFx40, 0, 0);
    p->f200->s28 = 10;
    p->f200->f2c = 1;
    p->f200->SetSize(5.0f, 1.0f);
    LoadContext__SetBasePath(files, path);
    int bone = fn_8023B9D0(p, p->footLeft);
    if (bone) {
        p->f6188 = fn_80286054("hotfoot", p, bone, 0.0f, 0.0f);
        if (p->f6188) fn_8028741C(p->f6188, 0);
    }
    bone = fn_8023B9D0(p, p->footRight);
    if (bone) {
        p->f618c = fn_80286054("hotfoot", p, bone, 0.0f, 0.0f);
        if (p->f618c) fn_8028741C(p->f618c, 0);
    }
    p->f28 = 0;
    p->model->s9a = 15;
    p->model->fa4 = 1.0f;
    p->model->uaa |= 1;
    fn_8011A864(p->powers);
    p->f6508 = Unlocked("UnlockableFeatherColor");
    p->f650c = Unlocked("UnlockableStrongerMagnet");
    p->f6510 = Unlocked("UnlockableParticle");
    int show = 1;
    int world = gWorld->World();
    if ((gLevels[world].flags & 0x80) || world == 0x34 || world == 0x2a || world == 2 || world == 8) show = 0;
    if (gWorld->World() == 0x25 || gWorld->World() == 0x28 || gWorld->World() == 0x1e ||
        gWorld->World() == 0x20 || gWorld->World() == 0x1f || gWorld->World() == 0x1d ||
        gWorld->World() == 0x23 || gWorld->World() == 0x24)
        show = 1;
    fn_80051CB0(p->slot, show);
    if (gGame->busy) fn_80052554(show, p);
    p->powers->show = show;
    fn_8010C1D0(p, 1, show);
    p->f108 |= 0x20000000;
    return ret;
}
