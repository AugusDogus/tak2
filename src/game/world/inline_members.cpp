// Small members of many classes (states, shapes, queries, the save game) that the game's source had inline in its headers.
#define OWNS_8017FF88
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
#include "game/water.h"
#include "game/world.h"

extern "C" {
extern char lbl_80344EA0[];         // vtable of PooledObject
extern S32 lbl_80404EE0;            // value of CGameMgr::GameApp_v03, 1 at the start
extern const F32 lbl_80406F90;      // square root of 2

void SaveGame_SetSlotError(SaveGame* self, int slot, int error) asm("SaveGame__SetSlotError");
}

// Destroys a member without a virtual call.
static inline void Destroy(MenuItem& item) { item.MenuItem::~MenuItem(); }
static inline void Destroy(TextItem& item) { item.TextItem::~TextItem(); }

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

// ---- States and texts ----

// Whether v is within tolerance of 0.
extern "C" int IsNearZero(float v, float tolerance) { return Abs(v) < tolerance; }

AppState::~AppState() {}

// The numbers of a TextItem from lineHeight to indent, and an array with its size; both are copied as a whole.
struct TextStyle {
    F32 v[9];
};
struct GlyphArray {
    void* data;
    S32 count;
};

// Copies the pointers to the quads and glyphs too, not what they point to.
TextItem& TextItem::operator=(const TextItem& o)
{
    MenuItem::operator=(o);
    font = o.font;
    text = o.text;
    *(TextStyle*)&lineHeight = *(const TextStyle*)&o.lineHeight;
    subdivision = o.subdivision;
    effectEnabled = o.effectEnabled;
    *(GlyphArray*)&glyphs = *(const GlyphArray*)&o.glyphs;
    *(GlyphArray*)&glyphShadows = *(const GlyphArray*)&o.glyphShadows;
    effect = o.effect;
    return *this;
}

// ---- Pooled objects and collision interfaces ----

PooledObject::PooledObject(MarkPool* p) { pool = p; }

// Destructor of ObbObbPair.
extern "C" void ObbObbPair__dtor(ObbObbPair* self, int flags)
{
    OFF(void*, self, 0x10) = lbl_80344EA0;
    if (flags & 1) Heap_Delete(self);
}

ActorInterface::~ActorInterface() {}

CActor* ActorInterface::ActorInterface_v05() { return 0; }

int ActorInterface::ActorInterface_v12() { return -1; }

void ActorInterface::ActorInterface_v13(int value) {}

void* ActorInterface::ActorInterface_v14() { return 0; }

int ActorInterface::ActorInterface_v15() { return 0; }

CollisionVolumeSet* ActorInterface::ActorInterface_v16() { return 0; }

void ActorInterface::ActorInterface_v17(int use) {}

ActorInterface* ActorInterface::ActorInterface_v18() { return 0; }

void* ActorInterface::CollisionInterface_v00() { return ActorInterface_v14(); }

// ---- Water pools ----

// Destructor of CSplashMgr: deletes the effect settings, then the pools.
extern "C" void CSplashMgr__dtor(CSplashMgr* self, int flags)
{
    RingRef<SpriteEffectVars>& effects = self->effects;
    if (effects.owns) {
        U32 n = effects.r->count;
        for (U32 i = 0; i < n; i++) {
            SpriteEffectVars* e = effects.r->Get(i);
            if (e) SpriteEffect__dtor(e, 3);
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

CQueryObb::~CQueryObb() {}

// Matrix that scales by a vector.
struct ScaleMatrix : Mtx33 {
    ScaleMatrix(const Vec3f& s) { SetDiag(s.x, s.y, s.z); }
};

// The members x0 to z1 of a StageVolume.
struct GroundRect {
    F32 x0, z0, x1, z1;
};

// The rectangle around a box; it reaches as far along an axis as the lengths of its three half axes along it.
static inline int SetRect(StageVolume* out, const ObbShape& box)
{
    out->kind = 0;
    GroundRect& rect = *(GroundRect*)&out->x0;
    float reach = (Abs(box.rot->Col(0)) * ScaleMatrix(Vec3f(box.Half()))).Ref().Sum();
    rect.x0 = box.pos->x - reach;
    rect.x1 = box.pos->x + reach;
    reach = (Abs(box.rot->Col(2)) * ScaleMatrix(Vec3f(box.Half()))).Ref().Sum();
    rect.z0 = box.pos->z - reach;
    rect.z1 = box.pos->z + reach;
    return 1;
}

// CQueryObb::StageEntity_v00.
extern "C" int CQueryObb__GetBounds(CQueryObb* self, StageVolume* out) { return SetRect(out, self->box); }

const char* CQueryObb::GetTypeName() { return "Obb"; }

CQuerySphere::~CQuerySphere() {}

static inline void SetCube(StageVolume* out, const Vec3f& center, float half)
{
    out->lo = center - half;
    out->hi = center + half;
}

// CQuerySphere::StageEntity_v00: a box around the sphere, larger than needed by the square root of 2.
extern "C" int CQuerySphere__GetBounds(CQuerySphere* self, StageVolume* out)
{
    out->kind = 2;
    SetCube(out, self->sphere.center, self->sphere.radius * lbl_80406F90);
    return 1;
}

const char* CQuerySphere::GetTypeName() { return "Sphere"; }

// ---- Save game ----

// Marks a save slot as not valid.
extern "C" void SaveGame__MarkSlotInvalid(SaveGame* self, int slot) { SaveGame_SetSlotError(self, slot, 1); }

extern "C" void SaveGame__SetAnyValid(SaveGame* self, int anyValid) { self->anyValid = anyValid; }

extern "C" void SaveGame__SetSlotError(SaveGame* self, int slot, int error) { self->slotErrors[slot] = error; }

// ---- CGameMgr ----

int CGameMgr::GameApp_v02() { return lbl_80404EE0; }

void CGameMgr::GameApp_v03(int value) { lbl_80404EE0 = value; }
