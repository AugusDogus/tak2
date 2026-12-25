// Small members of many classes (states, shapes, queries, the save game) that the game's source had inline in its headers.
#include "game/functions.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/menu.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/save.h"
#include "game/text.h"
#include "game/unit.h"
#include "game/water.h"
#include "game/world.h"
#include "game/inline/helpers.h"
#include "game/inline/query_volume.h"

extern "C" {
extern char PooledObject__vtable[];         // vtable of PooledObject
extern S32 gGameAppValue;            // value of CGameMgr::GameApp_v03, 1 at the start
}

#ifndef WHOLE_UNIT
// ---- UnusedStatusScreen ----

// Destructor of UnusedStatusScreen.
extern "C" void UnusedStatusScreen__dtor(UnusedStatusScreen* self, int flags)
{
    Destroy(self->text10);
    Destroy(self->text9);
    Destroy(self->text8);
    Destroy(self->text7);
    Destroy(self->text6);
    Destroy(self->text5);
    Destroy(self->text4);
    Destroy(self->text3);
    Destroy(self->text2);
    Destroy(self->text1);
    Destroy(self->text0);
    Destroy(self->sprite15);
    Destroy(self->sprite14);
    Destroy(self->sprite13);
    Destroy(self->sprite12);
    Destroy(self->sprite11);
    Destroy(self->sprite10);
    Destroy(self->sprite9);
    Destroy(self->sprite8);
    Destroy(self->sprite7);
    Destroy(self->sprite6);
    Destroy(self->sprite5);
    Destroy(self->sprite4);
    Destroy(self->sprite3);
    Destroy(self->sprite2);
    Destroy(self->barRight);
    Destroy(self->barLeft);
    self->frame.WindowFrame::~WindowFrame();
    self->hints.ButtonHintBar::~ButtonHintBar();
    CMenuItem__dtor(self, flags);
}
#endif

// ---- States and texts ----

#ifndef WHOLE_UNIT       // there it is in game/inline/near_zero.h
// Whether v is within tolerance of 0.
extern "C" int IsNearZero(float v, float tolerance) { return Abs(v) < tolerance; }
#endif

#ifndef WHOLE_UNIT
extern "C" void AppState__dtor(AppState* self, int flags)
{
    self->AppState::~AppState();
    if (flags & 1) operator delete(self);
}
#endif

#ifndef WHOLE_UNIT       // there the compiler makes it
// Copies the pointers to the quads and glyphs too, not what they point to.
TextItem& TextItem::operator=(const TextItem& o)
{
    MenuItem::operator=(o);
    font = o.font;
    text = o.text;
    style = o.style;
    subdivision = o.subdivision;
    effectEnabled = o.effectEnabled;
    glyphs = o.glyphs;
    shadows = o.shadows;
    effect = o.effect;
    return *this;
}
#endif

// ---- Pooled objects and collision interfaces ----

// Constructor of PooledObject. Not a member, because game/pool.h has it inline.
extern "C" UNIT_INLINE PooledObject* PooledObject__ctor(PooledObject* self, MarkPool* pool)
{
    OFF(void*, self, 0x10) = PooledObject__vtable;
    self->pool = pool;
    return self;
}

// Destructor of ObbObbPair.
extern "C" UNIT_INLINE void ObbObbPair__dtor(ObbObbPair* self, int flags)
{
    OFF(void*, self, 0x10) = PooledObject__vtable;
    if (flags & 1) Heap_Delete(self);
}

#ifndef WHOLE_UNIT
// The members of ActorInterface, which the class has inline.
extern "C" {
extern char ActorInterface__vtable[];

void ActorInterface__dtor(ActorInterface* self, int flags)
{
    OFF(void*, self, 0) = ActorInterface__vtable;
    if (flags & 1) Heap_Delete(self);
}
CActor* ActorInterface__GetActor(ActorInterface* self) { return 0; }
int ActorInterface__GetNewestPart(ActorInterface* self) { return -1; }
void ActorInterface__SetCurrentPart(ActorInterface* self, int value) {}
void* fn_801814C4(ActorInterface* self) { return 0; }
int fn_801814CC(ActorInterface* self) { return 0; }
CollisionVolumeSet* ActorInterface__GetVolumes(ActorInterface* self) { return 0; }
void ActorInterface__SetUseVolumes(ActorInterface* self, int use) {}
ActorInterface* ActorInterface__GetIgnoredInterface(ActorInterface* self) { return 0; }
void* ActorInterface__GetShape(ActorInterface* self) { return self->GetBox(); }
}
#endif

// ---- Water pools ----

#ifndef WHOLE_UNIT       // there the compiler makes it
// Destructor of CSplashMgr: deletes the effect settings, then the pools.
extern "C" void CSplashMgr__dtor(CSplashMgr* self, int flags)
{
    RingRef<SpriteEffect>& effects = self->effects;
    if (effects.owns) {
        U32 n = effects.r->count;
        for (U32 i = 0; i < n; i++) {
            SpriteEffect* e = effects.r->Get(i);
            if (e) SpriteEffect__dtor((SpriteEffect*)(void*)e, 3);
        }
    }
    effects.r->Clear();
    delete effects.r;

    RingRef<WaterPool>& pools = self->pools;
    if (pools.owns) {
        U32 n = pools.r->count;
        for (U32 i = 0; i < n; i++) {
            WaterPool* pool = pools.r->Get(i);
            if (pool) WaterPool__Destroy(pool, 3);
        }
    }
    pools.r->Clear();
    delete pools.r;
    if (flags & 1) Heap_Delete(self);
}
#endif

// ---- Collision queries ----

#ifndef WHOLE_UNIT       // there they are in game/query.h
CQueryObb::~CQueryObb() {}
CQuerySphere::~CQuerySphere() {}

extern "C" {
// As members they would put the vtables into the part.
int CQueryObb__GetBounds(CQueryObb* self, StageVolume* out) { return SetRect(out, self->box); }
const char* CQueryObb__GetTypeName(CQueryObb* self) { return "Obb"; }
int CQuerySphere__GetBounds(CQuerySphere* self, StageVolume* out) { return SetBox(out, self->sphere); }
const char* CQuerySphere__GetTypeName(CQuerySphere* self) { return "Sphere"; }
}

// ---- Save game ----

void SaveGame::MarkSlotInvalid(int slot) { SetSlotError(slot, 1); }
void SaveGame::SetAnyValid(int valid) { anyValid = valid; }
void SaveGame::SetSlotError(int slot, int error) { slotErrors[slot] = error; }
#endif

// ---- CGameMgr ----

#ifndef WHOLE_UNIT
int CGameMgr::GameApp_v02() { return gGameAppValue; }

void CGameMgr::GameApp_v03(int value) { gGameAppValue = value; }
#endif
