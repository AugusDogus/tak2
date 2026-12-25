// The projected ground shadows (gShadows): models that lie on the ground below an actor, turned to the slope, and fade with the
// height of the actor and the distance of the camera.
#define OWNS_802E4EA4
#include "game/functions.h"
#include "game/lodbounds.h"
#include "game/query.h"

// Model of a shadow, "miscobj\shadow" or "miscobj\sqarshad".
struct GroundShadowModel : ModelRef {
    GP(GroundShadowModel) prev;     // 0x08
    GP(GroundShadowModel) next;
};
SIZE_CHECK(GroundShadowModel, 0x10);

// GroundShadow::mode
enum {
    kShadowFollows = 0,
    kShadowPlaceOnce = 1,           // stays where the next update puts it
    kShadowPlaced = 2
};

struct GroundShadow : Instance {
    typedef void (*UpdateFunc)(GroundShadow* self, float distSq);

    InstanceInfo ownInfo;           // 0xB0
    GP(GroundShadowModel) source;   // 0xF0
    S32 hidden;                     // 0xF4
    F32 lift;                       // 0xF8, above the ground
    Vec3f scale;                    // 0xFC
    const Vec3f* pos;               // 0x108, of the owner
    const Mtx33* rot;               // 0x10C
    S32 hasOffset;                  // 0x110
    Vec3f offset;                   // 0x114, in the space of the owner
    F32 strength;                   // 0x120
    F32 heightFade;                 // 0x124, the last value is kept for a placed shadow
    const F32* ownerAlpha;          // 0x128, may be 0
    F32 fade, fadeRate, fadeTarget; // 0x12C
    S32 mode;                       // 0x138
    Vec3f up;                       // 0x13C, normal of the ground
    S32 framesLeft;                 // 0x148, without ground until it is hidden
    F32 viewDistSq;                 // 0x14C, 0 for any distance
    F32 heightFadeStart;            // 0x150
    F32 heightFadeScale;            // 0x154, 1 / length of the fade
    F32 distFadeStart;              // 0x158
    F32 distFadeScale;              // 0x15C
    F32 rayHeight;                  // 0x160, the ground is searched from this height above the owner
    S32 onActors;                   // 0x164, falls on actors too
    IgnoreList* ignored;            // 0x168
    UpdateFunc update;              // 0x16C
    GP(GroundShadow) prev;          // 0x170
    GP(GroundShadow) next;
};
SIZE_CHECK(GroundShadow, 0x178);
OFFSET_CHECK(GroundShadow, scale, 0xFC);
OFFSET_CHECK(GroundShadow, ownerAlpha, 0x128);
OFFSET_CHECK(GroundShadow, up, 0x13C);
OFFSET_CHECK(GroundShadow, rayHeight, 0x160);

struct GroundShadowMgr {
    List<GroundShadowModel> models;
    List<GroundShadow> shadows;     // 0x10

    GroundShadowMgr();
    ~GroundShadowMgr();
};
SIZE_CHECK(GroundShadowMgr, 0x20);

extern "C" {
extern const F32 kLowest asm("kFloatMin");      // the code needs it const, math/geom.h has it as a variable
void Render__DestroyAllObjects(GroundShadowMgr* self);
int fn_802E83E8(GroundShadowMgr* self, GroundShadow* shadow);
GroundShadow* fn_802E84CC(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot, float fadeStart,
    const F32* ownerAlpha, float fadeEnd, int onActors, float viewDistance, IgnoreList* ignored, float rayHeight, float lift);
void fn_802E8700(GroundShadowMgr* self, GroundShadow* shadow);
void fn_802E8870(GroundShadow* shadow);
void fn_802E8880(GroundShadow* shadow);
int fn_802E8890(GroundShadowMgr* self, const Mtx44* view, GroundShadow* shadow, F32* distSq);
void fn_802E8984(GroundShadow* shadow, float distSq);
void fn_802E9798(GroundShadow* shadow, float distSq);

GroundShadowModel* LoadModel(LoadContext* files, const char* name, int, int) asm("fn_801CB364");
}

static inline float Max3(float a, float b, float c) { return Max(a, Max(b, c)); }

GroundShadowMgr::GroundShadowMgr() : models(0), shadows(0) {}

GroundShadowMgr::~GroundShadowMgr() { Render__DestroyAllObjects(this); }

extern "C" {
int fn_802E8038(GroundShadowMgr* self) { return 1; }

void Render__DestroyAllObjects(GroundShadowMgr* self)
{
    GroundShadow* shadow;
    while ((shadow = self->shadows.head) != 0) fn_802E8700(self, shadow);
    GroundShadowModel* model = self->models.head;
    while (model) {
        self->models.Remove(model);
        MemFree(model);
        model = self->models.head;
    }
}

// Places the shadows that are in reach of the camera and hides the others.
void Render__UpdateObjects(GroundShadowMgr* self, const Mtx44* view)
{
    GroundShadow* shadow = self->shadows.head;
    while (shadow) {
        float distSq;
        int hide = 0;
        if (fn_802E83E8(self, shadow) || !fn_802E8890(self, view, shadow, &distSq)) hide = 1;
        if (hide) {
            fn_802E8870(shadow);
        } else {
            fn_802E8880(shadow);
            shadow->update(shadow, distSq);
        }
        shadow = shadow->next;
    }
}

// Loads a shadow model. Shadows that are made without a model use the last one loaded.
GroundShadowModel* Render__CreateObjectFromDbl(GroundShadowMgr* self, LoadContext* files, const char* name)
{
    ModelRef* file = LoadModel(files, name, 0, 0);
    if (!file) return 0;
    GroundShadowModel* model = (GroundShadowModel*)MemAlloc(sizeof(GroundShadowModel), 8);
    if (!model) return 0;
    *(ModelRef*)model = *file;
    self->models.AddTail(model);
    return model;
}

// Makes a shadow of the same width and length that does not turn with its owner. It fades out between two heights above the
// ground; viewDistance is the distance from the camera at which it disappears.
GroundShadow* fn_802E8268(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot,
    const F32* ownerAlpha, int onActors, IgnoreList* ignored, float size, float fadeStart, float fadeEnd, float viewDistance,
    float rayHeight, float lift)
{
    GroundShadow* shadow = fn_802E84CC(self, model, pos, rot, fadeStart, ownerAlpha, fadeEnd, onActors, viewDistance, ignored,
        rayHeight, lift);
    shadow->scale.Set(size, size, size);
    shadow->update = fn_802E8984;
    fn_802E8984(shadow, 0.0f);
    return shadow;
}

// The same for a shadow that turns with its owner.
GroundShadow* Render__CreateProjectedObject(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot,
    float width, float length, const F32* ownerAlpha, int onActors, IgnoreList* ignored, float fadeStart, float fadeEnd,
    float viewDistance, float rayHeight, float lift)
{
    GroundShadow* shadow = fn_802E84CC(self, model, pos, rot, fadeStart, ownerAlpha, fadeEnd, onActors, viewDistance, ignored,
        rayHeight, lift);
    shadow->scale.Set(width, 0.0f, length);
    shadow->update = fn_802E9798;
    fn_802E9798(shadow, 0.0f);
    return shadow;
}

// Deletes a shadow and clears the pointer to it.
int fn_802E8364(GroundShadowMgr* self, GP(GroundShadow)* shadow)
{
    GroundShadow* old = *shadow;
    if (old) {
        fn_802E8700(self, old);
        *shadow = 0;
    }
    return 1;
}

int fn_802E83A8(GroundShadowMgr* self, GroundShadow* shadow)
{
    if (!shadow) return 0;
    shadow->hidden = 1;
    return 1;
}

int fn_802E83C8(GroundShadowMgr* self, GroundShadow* shadow)
{
    if (!shadow) return 0;
    shadow->hidden = 0;
    return 1;
}

int fn_802E83E8(GroundShadowMgr* self, GroundShadow* shadow)
{
    int hidden = 1;
    if (!shadow) return hidden;
    return shadow->hidden;
}

int fn_802E83FC(GroundShadowMgr* self, GroundShadow* shadow, float strength)
{
    if (!shadow) return 0;
    shadow->strength = strength;
    return 1;
}

// Fades to a strength of 0 to 1.
int fn_802E8418(GroundShadowMgr* self, GroundShadow* shadow, float target, float seconds)
{
    if (!shadow) return 0;
    float fade = shadow->fade;
    if (fade == target) return 1;
    float change = target - fade;
    shadow->fadeTarget = target;
    shadow->fadeRate = change / seconds;
    return 1;
}

// Lets the shadow fade out from this part of its view distance on.
int fn_802E8454(GroundShadowMgr* self, GroundShadow* shadow, float part)
{
    if (shadow && shadow->viewDistSq != 0.0f) {
        float viewDistance = sqrtf(shadow->viewDistSq);
        float start = part * viewDistance;
        shadow->distFadeStart = start;
        shadow->distFadeScale = 1.0f / (viewDistance - start);
        return 1;
    }
    return 0;
}

GroundShadow* fn_802E84CC(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot, float fadeStart,
    const F32* ownerAlpha, float fadeEnd, int onActors, float viewDistance, IgnoreList* ignored, float rayHeight, float lift)
{
    GroundShadowModel* source;
    if (model) source = model;
    else source = self->models.tail;
    if (!source) return 0;
    GroundShadow* shadow = (GroundShadow*)MemAlloc(sizeof(GroundShadow), 8);
    if (!shadow) return 0;
    fn_801BD5C4(source, shadow, &shadow->ownInfo, 1);
    shadow->source = source;
    shadow->hidden = 0;
    shadow->lift = lift;
    shadow->pos = pos;
    shadow->rot = rot;
    shadow->mode = kShadowFollows;
    shadow->framesLeft = 0;
    shadow->up.Set(0.0f, 1.0f, 0.0f);
    shadow->ownerAlpha = ownerAlpha;
    shadow->hasOffset = 0;
    shadow->viewDistSq = viewDistance * viewDistance;
    shadow->strength = 1.0f;
    shadow->fade = 1.0f;
    shadow->fadeRate = 0.0f;
    shadow->fadeTarget = 1.0f;
    shadow->heightFade = 1.0f;
    if (fadeEnd > fadeStart) {
        shadow->heightFadeStart = fadeStart;
        shadow->heightFadeScale = 1.0f / (fadeEnd - fadeStart);
    } else {
        shadow->heightFadeStart = 0.0f;
        shadow->heightFadeScale = 0.0f;
    }
    shadow->rayHeight = rayHeight;
    shadow->onActors = onActors;
    shadow->ignored = ignored;
    shadow->flags |= 0x1480;
    shadow->state |= 0x80 | kInstanceNoZWrite;
    shadow->distFadeStart = 0.0f;
    shadow->distFadeScale = 0.0f;
    shadow->mtx.SetIdentity();
    shadow->mtx.m[3][1] = kLowest;
    self->shadows.AddTail(shadow);
    fn_8029AEA0(shadow, 0, 0);
    return shadow;
}

// Deletes a shadow and its list of ignored actors.
void fn_802E8700(GroundShadowMgr* self, GroundShadow* shadow)
{
    self->shadows.Remove(shadow);
    SceneMgr__DetachInstance(shadow, 0);
    fn_801BDA3C(shadow);
    IgnoreList* ignored = shadow->ignored;
    if (ignored) PoolDelete(ignored);
    MemFree(shadow);
}

void fn_802E8870(GroundShadow* shadow) { shadow->flags |= kInstanceHidden; }
void fn_802E8880(GroundShadow* shadow) { shadow->flags &= ~kInstanceHidden; }

// The squared distance of the owner from the camera; 0 if it is out of reach.
int fn_802E8890(GroundShadowMgr* self, const Mtx44* view, GroundShadow* shadow, F32* distSq)
{
    if (shadow->viewDistSq == 0.0f) {
        *distSq = 0.0f;
        return 1;
    }
    Vec3f p = *shadow->pos * *view;
    *distSq = LenSq(p);
    return *distSq < shadow->viewDistSq;
}

// Puts a shadow that does not turn on the ground below its owner. Without ground it stays for two more frames.
void fn_802E8984(GroundShadow* self, float distSq)
{
    if (self->mode == kShadowPlaced) {
        fn_80308860(self, distSq);
        return;
    }
    Mtx44& m = self->mtx;
    Render__GetProjectedObjectGroundXZ(self, &m.m[3][0], &m.m[3][2]);
    gCollision->pool.Rewind();
    CQueryXZ query;
    const RayShape& ray = query.ray;
    query.SetIgnored(self->ignored, 0);
    if (!self->onActors) query.excludeMask = kLayer1FBFFFFF;
    query.Set(m.m[3][0], self->pos->y + self->rayHeight, m.m[3][2]);
    if (gCollision->Find(&query)) {
        m.m[3][1] = query.end.y + self->lift;
        GetHitNormal(ray, self->up);
        self->framesLeft = 2;
    } else {
        if (self->framesLeft <= 0) {
            fn_802E8870(self);
            return;
        }
        self->framesLeft = self->framesLeft - 1;
    }
    const Vec3f& up = self->up;
    Vec3f fwd(0.0f, 0.0f, 1.0f);
    Vec3f side = Cross(fwd, up);
    NormFast(side);
    fwd = Cross(up, side);
    fwd *= Z(self->scale);
    side *= self->scale.x;
    m.SetRows(-side, up, fwd);
    fn_8030869C(self, m.m[3][1], distSq);
    self->UpdateBounds(Max3(self->scale.x, 1.0f, Z(self->scale)));
    if (self->mode == kShadowPlaceOnce) self->mode = kShadowPlaced;
}

// The same for a shadow that turns with its owner.
void fn_802E9798(GroundShadow* self, float distSq)
{
    if (self->mode == kShadowPlaced) {
        fn_80308860(self, distSq);
        return;
    }
    Mtx44& m = self->mtx;
    Render__GetProjectedObjectGroundXZ(self, &m.m[3][0], &m.m[3][2]);
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.SetIgnored(self->ignored, 0);
    if (!self->onActors) query.excludeMask = kLayer1FBFFFFF;
    query.Set(m.m[3][0], self->pos->y + self->rayHeight, m.m[3][2]);
    if (gCollision->Find(&query)) {
        m.m[3][1] = query.end.y + self->lift;
        GetHitNormal(query.GetRay(), self->up);
        self->framesLeft = 2;
    } else {
        if (self->framesLeft <= 0) {
            fn_802E8870(self);
            return;
        }
        self->framesLeft--;
    }
    const Vec3f& up = self->up;
    Vec3f fwd;
    fwd = self->rot->Row(2);
    Vec3f side = Cross(fwd, up);
    side.Normalize();
    fwd = Cross(up, side);
    fwd *= Z(self->scale);
    side *= X(self->scale);
    m.SetRight(-side);
    m.SetUp(up);
    m.SetFwd(fwd);
    fn_8030869C(self, m.m[3][1], distSq);
    self->UpdateBounds(Max3(X(self->scale), 1.0f, Z(self->scale)));
    if (self->mode == kShadowPlaceOnce) self->mode = kShadowPlaced;
}
}
