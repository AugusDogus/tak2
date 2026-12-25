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

extern "C" {
extern char PooledObject__vtable[];         // vtable of PooledObject
extern S32 lbl_80404EE0;            // value of CGameMgr::GameApp_v03, 1 at the start
}

#ifndef WHOLE_UNIT
// ---- UnusedStatusScreen ----

// Destructor of UnusedStatusScreen.
extern "C" void UnusedStatusScreen__dtor(UnusedStatusScreen* self, int flags)
{
    Destroy(self->texts[10]);
    Destroy(self->texts[9]);
    Destroy(self->texts[8]);
    Destroy(self->texts[7]);
    Destroy(self->texts[6]);
    Destroy(self->texts[5]);
    Destroy(self->texts[4]);
    Destroy(self->texts[3]);
    Destroy(self->texts[2]);
    Destroy(self->texts[1]);
    Destroy(self->texts[0]);
    Destroy(self->sprites[15]);
    Destroy(self->sprites[14]);
    Destroy(self->sprites[13]);
    Destroy(self->sprites[12]);
    Destroy(self->sprites[11]);
    Destroy(self->sprites[10]);
    Destroy(self->sprites[9]);
    Destroy(self->sprites[8]);
    Destroy(self->sprites[7]);
    Destroy(self->sprites[6]);
    Destroy(self->sprites[5]);
    Destroy(self->sprites[4]);
    Destroy(self->sprites[3]);
    Destroy(self->sprites[2]);
    Destroy(self->sprites[1]);
    Destroy(self->sprites[0]);
    self->frame.WindowFrame::~WindowFrame();
    self->hints.ButtonHintBar::~ButtonHintBar();
    CMenuItem__dtor(self, flags);
}
#endif

// ---- States and texts ----

// Whether v is within tolerance of 0.
extern "C" UNIT_INLINE int IsNearZero(float v, float tolerance) { return Abs(v) < tolerance; }

#ifndef WHOLE_UNIT
extern "C" void AppState__dtor(AppState* self, int flags)
{
    self->AppState::~AppState();
    if (flags & 1) operator delete(self);
}
#endif

// The numbers of a TextItem from lineHeight to indent, which are copied as a whole.
struct TextStyle {
    F32 v[9];
};

// Copies the pointers to the quads and glyphs too, not what they point to.
UNIT_INLINE TextItem& TextItem::operator=(const TextItem& o)
{
    MenuItem::operator=(o);
    font = o.font;
    text = o.text;
    *(TextStyle*)&lineHeight = *(const TextStyle*)&o.lineHeight;
    subdivision = o.subdivision;
    effectEnabled = o.effectEnabled;
    glyphs = o.glyphs;
    shadows = o.shadows;
    effect = o.effect;
    return *this;
}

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

// Destructor of CSplashMgr: deletes the effect settings, then the pools.
extern "C" UNIT_INLINE void CSplashMgr__dtor(CSplashMgr* self, int flags)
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

// ---- Collision queries ----

UNIT_INLINE CQueryObb::~CQueryObb() {}

// Matrix that scales by a vector.
struct ScaleMatrix_InlineMembers : Mtx33 {
    ScaleMatrix_InlineMembers(const Vec3f& s) { SetDiag(s.x, s.y, s.z); }
};

// The rectangle around a box; it reaches as far along an axis as the lengths of its three half axes along it.
static inline int SetRect(StageVolume* out, const ObbShape& box)
{
    out->kind = 0;
    RectXZ& rect = out->rect;
    float reach = (Abs(box.rot->Col(0)) * ScaleMatrix_InlineMembers(Vec3f(box.Half()))).Ref().Sum();
    rect.minX = box.pos->x - reach;
    rect.maxX = box.pos->x + reach;
    reach = (Abs(box.rot->Col(2)) * ScaleMatrix_InlineMembers(Vec3f(box.Half()))).Ref().Sum();
    rect.minZ = box.pos->z - reach;
    rect.maxZ = box.pos->z + reach;
    return 1;
}

// CQueryObb::GetStageVolume.
extern "C" UNIT_INLINE int CQueryObb__GetBounds(CQueryObb* self, StageVolume* out) { return SetRect(out, self->box); }

extern "C" UNIT_INLINE const char* CQueryObb__GetTypeName(CQueryObb* self) { return "Obb"; }

UNIT_INLINE CQuerySphere::~CQuerySphere() {}

static inline void SetCube(StageVolume* out, const Vec3f& center, float half)
{
    out->box.lo = center - half;
    out->box.hi = center + half;
}

// CQuerySphere::GetStageVolume: a box around the sphere, larger than needed by the square root of 2.
extern "C" UNIT_INLINE int CQuerySphere__GetBounds(CQuerySphere* self, StageVolume* out)
{
    out->kind = 2;
    SetCube(out, self->sphere.center, self->sphere.radius * kSqrt2);
    return 1;
}

extern "C" UNIT_INLINE const char* CQuerySphere__GetTypeName(CQuerySphere* self) { return "Sphere"; }

// ---- Save game ----

// Marks a save slot as not valid.
extern "C" UNIT_INLINE void SaveGame__MarkSlotInvalid(SaveGame* self, int slot) { SaveGame__SetSlotError(self, slot, 1); }

extern "C" UNIT_INLINE void SaveGame__SetAnyValid(SaveGame* self, int anyValid) { self->anyValid = anyValid; }

extern "C" UNIT_INLINE void SaveGame__SetSlotError(SaveGame* self, int slot, int error) { self->slotErrors[slot] = error; }

// ---- CGameMgr ----

#ifndef WHOLE_UNIT
int CGameMgr::GameApp_v02() { return lbl_80404EE0; }

void CGameMgr::GameApp_v03(int value) { lbl_80404EE0 = value; }
#endif
