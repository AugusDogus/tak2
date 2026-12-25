#include "port/types.h"
struct Obj_802EE564 { char d[4]; void Destroy(int) asm("LeafSystem__Destroy"); };
struct Obj_802DC678 { char d[4]; void Destroy(int) asm("fn_802DC678"); };
struct Obj_8018151C { char d[4]; void Destroy(int) asm("fn_8018151C"); };
struct Obj_802F6CB0 { char d[4]; void Destroy(int) asm("fn_802F6CB0"); };
struct Obj_80253B48 { char d[4]; void Destroy(int) asm("Cast__Destroy"); };
struct Obj_801CD964 { char d[4]; void Destroy(int) asm("TuningTableList__Destroy"); };
struct Obj_802E7EFC { char d[4]; void Destroy(int) asm("Render__Destroy"); };
struct Obj_802EBF38 { char d[4]; void Destroy(int) asm("GroundDecalMgr__Destroy"); };
struct Obj_800879AC { char d[4]; void Destroy(int) asm("Environment__DestroyEntityList"); };
struct Obj_80088720 { char d[4]; void Destroy(int) asm("fn_80088720"); };
extern "C" {
extern char lbl_8036E668[], lbl_8036E688[], lbl_80373600[], lbl_80381108[], lbl_80373740[], lbl_80345390[], lbl_8037F5E8[];   // vtables
extern char lbl_803D5328[], lbl_803D3C58[], lbl_803E0300[], lbl_803D61C4[], gDataPath[], lbl_803D617C[];
struct Engine { char pad[0x54a0]; S32 heapA; S32 heapB; };
extern GP(Engine) gGame;
extern GP(char) gWorld;
extern S32 lbl_80405684;
extern GP(Obj_802EE564) gWorldFx612;
extern GP(Obj_802DC678) gWater;
extern GP(Obj_8018151C) gSplashes;
extern GP(Obj_802F6CB0) gTracks;
extern GP(char) gConsole;
extern GP(Obj_80253B48) gActorMgr;
extern GP(Obj_801CD964) gTuning;
extern GP(Obj_802E7EFC) gShadows;
extern GP(Obj_802EBF38) gWorldFx40;
extern GP(char) gCameraMgr;
extern GP(char) gWorldObj3818;
extern GP(char) gSound;
extern GP(char) gWorldObj410;
extern GP(char) gCollision;
extern GP(char) gCollisionInner;
extern GP(char) gSurfaces;
void fn_80070E48(void*);
void Task__KillMatching(int, int);
void fn_803091D4(void);
void fn_802F8504(void);
void EventNameRegistry__Clear(char*);
void LeafSystem__Clear(void*);
int LevelObjectList__Remove(void*, void*);
void PathManager__DestroyInstance(void);
void fn_801B4EC4(char*);
void fn_802E7CD4(char*);
int fn_8003AC08(int, int);
void fn_802F7158(void*);
void fn_801C324C(char*);
void Cast__Clear(void*);
void Render__DestroyAllObjects(void*);
void fn_802EC018(void*);
int Audio__PopAllLevelScopes(char*);
void fn_802809A0(char*);
void fn_8006D4A8(void*);
void fn_8021CA04(char*);
void SurfaceType__Clear(char*);
int fn_801CB5D4(char*, char*);
int fn_801CADA8(char*);
void fn_802C7904(void);
void File__DestroyAll(int);
void fn_802752B8(int);
void LightMgr__Clear(char*);
void fn_80070F8C(int);
void fn_80057F1C(void*, int);
void LevelObjectList__Destroy(void*, int);
void fn_802EC438(void*, int);
void LensFlare__Destroy(void*, int);
void fn_80256818(void*, int);
void fn_80256DCC(void*, int);
void fn_8021B96C(void*, int);
void fn_80086624(void*, int);
void EventListener__Destroy(void*, int);
}
// Objects with a virtual destructor in the first slot; the vtable pointer follows the fields of the class.
struct Screen8 { char d[8]; virtual ~Screen8(); };
struct Obj18 { char d[0x18]; virtual ~Obj18(); };
struct Hud { char d[0x198]; virtual ~Hud(); };
struct MainHud : Hud { char e[0x6cf1c - 0x19c]; S32 f6cf1c; };
struct Shut { char d[0x10]; virtual void v0(); virtual void Shutdown(); };
extern "C" { extern GP(Shut) gSurfaceMaterials; }

// Per player state: two of each. The element destructors are virtual.
struct Part { char d[0xc]; virtual ~Part(); };
template <int N> struct Sized : Part { char e[N - 0x10]; };

struct Node { GP(Node) prev; GP(Node) next; virtual ~Node(); };
struct List {
    GP(Node) head; GP(Node) tail; S32 owns; S32 count;
    void RemoveHead()
    {
        Node* n = head;
        head = n->next;
        if (tail == n) tail = n->prev; else n->next->prev = n->prev;
        if (owns) { if (n) delete n; }
        else { n->prev = 0; n->next = 0; }
        count--;
    }
    ~List() { if (owns) while (head) RemoveHead(); }
};
struct Slot228 { char d[0x228]; ~Slot228() {} };
struct Camera { char d[0x7c]; GP(char) vt; ~Camera() { vt = lbl_80345390; } };
struct PlayerCamera : Camera { char e[0xe0 - 0x80]; ~PlayerCamera() { vt = lbl_8037F5E8; } };
struct M1bf0 { char d[0x20]; ~M1bf0() { fn_80057F1C(this, 2); } };
struct M1bac { char d[0x44]; ~M1bac() { LevelObjectList__Destroy(this, 2); } };
struct M1b58 { char d[0x54]; ~M1b58() { fn_802EC438(this, 2); } };
struct M1ae0 { char d[0x78]; ~M1ae0() { LensFlare__Destroy(this, 2); } };
struct M164c { char d[0x28]; ~M164c() { fn_80256818(this, 2); } };
struct M1638 { char d[0x14]; ~M1638() { fn_80256DCC(this, 2); } };
struct M534 { char d[0x1104]; ~M534() { fn_8021B96C(this, 2); } };
struct TableBase { GP(char) vt; ~TableBase() { vt = lbl_80373600; } };
struct Table : TableBase { char d[0x120]; ~Table() { vt = lbl_80381108; } };
struct M20 { char d[8]; ~M20() { fn_80086624(this, 2); } };

struct WorldBase { GP(char) vt; ~WorldBase() { vt = lbl_80373740; } };
struct Listener { char d[0x18]; GP(char) vt; ~Listener() { EventListener__Destroy(this, 0); } };
struct World : WorldBase, Listener {
    M20 f20;
    char pad28[4];
    GP(Obj18) f2c;
    char pad30[0x3f0 - 0x30];
    GP(char) names[2];
    U32 nameCount;
    char pad3fc[0x410 - 0x3fc];
    Table f410;
    M534 f534;
    M1638 f1638;
    M164c f164c;
    List list;
    Slot228 slots[2];
    char pad1ad4[0x1ae0 - 0x1ad4];
    M1ae0 f1ae0;
    M1b58 f1b58;
    M1bac f1bac;
    M1bf0 f1bf0;
    PlayerCamera cams[2];
    Sized<0x410> a1dd0[2];
    Sized<0x5c> a25f0[2];
    Sized<0x38> a26a8[2];
    Sized<0x198> a2718[2];
    Sized<0x3c> a2a48[2];
    Sized<0x24> a2ac0[2];
    Sized<0x44> a2b08[2];
    Sized<0x60> a2b90[2];
    Sized<0x44> a2c50[2];
    Sized<0x20> a2cd8[2];
    Sized<0x260> a2d18[2];
    Sized<0x44> a31d8[2];
    Sized<0x38> a3260[2];
    Sized<0x12c> a32d0[2];
    Sized<0x6c> a3528[2];
    Sized<0xb4> a3600[2];
    Sized<0x58> a3768[2];
    char pad3818[0x3878 - 0x3818];
    GP(Screen8) f3878;
    GP(Hud) f387c;
    GP(Hud) f3880;
    char pad3884[8];
    GP(MainHud) hud;
    char pad3890[0x38f4 - 0x3890];
    GP(Obj18) f38f4;
    GP(Obj_800879AC) f38f8;
    GP(Obj_80088720) f38fc;
    S32 f3900;
    ~World();
};

// World destructor (counterpart of CWorld_ctor): shut down and free the subsystems and their
// global shortcuts, the per-checkpoint buffers, HUD and menus, then destroy the member arrays
// back to front and the owned list, restore the base vtables, and free the object when asked.
inline World::~World()
{
    Listener::vt = lbl_8036E668;
    WorldBase::vt = lbl_8036E688;
    fn_80070E48(this);
    hud->f6cf1c = 0;
    Task__KillMatching(0, 0);
    fn_803091D4();
    fn_802F8504();
    EventNameRegistry__Clear(lbl_803D5328);
    LeafSystem__Clear(gWorldFx612);
    if (gWorldFx612) gWorldFx612->Destroy(3);
    gWorldFx612 = 0;
    LevelObjectList__Remove(&f1bac, &f1b58);
    LevelObjectList__Remove(&f1bac, &f1ae0);
    PathManager__DestroyInstance();
    fn_801B4EC4(lbl_803D3C58);
    fn_802E7CD4(lbl_803E0300);
    fn_8003AC08(gGame->heapA, 0);
    if (gWater) gWater->Destroy(3);
    gWater = 0;
    if (gSplashes) gSplashes->Destroy(3);
    gSplashes = 0;
    if (gTracks) {
        fn_802F7158(gTracks);
        if (gTracks) gTracks->Destroy(3);
    }
    gTracks = 0;
    if (f38f4) delete f38f4;
    fn_801C324C(gConsole);
    Cast__Clear(gActorMgr);
    if (gActorMgr) gActorMgr->Destroy(3);
    gActorMgr = 0;
    if (f38f8) {
        if (f38f8) f38f8->Destroy(3);
        f38f8 = 0;
    }
    if (f38fc) {
        if (f38fc) f38fc->Destroy(3);
        f38fc = 0;
    }
    f3900 = 0;
    if (f2c) {
        delete f2c;
        f2c = 0;
    }
    if (gTuning) gTuning->Destroy(3);
    gTuning = 0;
    Render__DestroyAllObjects(gShadows);
    if (gShadows) gShadows->Destroy(3);
    gShadows = 0;
    fn_802EC018(gWorldFx40);
    if (gWorldFx40) gWorldFx40->Destroy(3);
    gWorldFx40 = 0;
    gCameraMgr = 0;
    gWorldObj3818 = 0;
    Audio__PopAllLevelScopes(gSound);
    fn_802809A0(lbl_803D61C4);
    fn_8006D4A8(this);
    gWorldObj410 = 0;
    fn_8021CA04(gCollision);
    SurfaceType__Clear(gSurfaces);
    gSurfaceMaterials->Shutdown();
    gCollision = 0;
    gCollisionInner = 0;
    gSurfaces = 0;
    gSurfaceMaterials = 0;
    for (unsigned i = 0; i < nameCount; i++) {
        if (names[i]) {
            fn_801CB5D4(gDataPath, names[i]);
            ::operator delete(names[i]);
            names[i] = 0;
        }
    }
    fn_801CADA8(gDataPath);
    fn_802C7904();
    File__DestroyAll(0);
    if (hud) delete hud;
    if (f3878) delete f3878;
    if (f387c) delete f387c;
    if (f3880) delete f3880;
    fn_802752B8(1);
    lbl_80405684 = 1;
    gWorld = 0;
    LightMgr__Clear(lbl_803D617C);
    fn_80070F8C(gGame->heapB);
}
extern "C" void CWorld_dtor(World* o, const int flags)
{
    o->~World();
    if (flags & 1) ::operator delete(o);
}
