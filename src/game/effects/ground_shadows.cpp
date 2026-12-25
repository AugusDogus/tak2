// The projected ground shadows (gShadows): models that lie on the ground below an actor, turned to the slope, and fade with the
// height of the actor and the distance of the camera.
#include "game/functions.h"
#include "game/effect.h"
#include "game/lodbounds.h"
#include "game/query.h"

GroundShadowMgr* gShadows = 0;

GroundShadowMgr::GroundShadowMgr() : models(0), shadows(0) {}

GroundShadowMgr::~GroundShadowMgr() { GroundShadowMgr__DestroyAll(this); }

extern "C" {
int GroundShadowMgr__Init(GroundShadowMgr* self) { return 1; }

void GroundShadowMgr__DestroyAll(GroundShadowMgr* self)
{
    GroundShadow* shadow;
    while ((shadow = self->shadows.head) != 0) GroundShadowMgr__DestroyShadow(self, shadow);
    GroundShadowModel* model = self->models.head;
    while (model) {
        self->models.Remove(model);
        MemFree(model);
        model = self->models.head;
    }
}

// Places the shadows that are in reach of the camera and hides the others.
void GroundShadowMgr__Update(GroundShadowMgr* self, const Mtx44* view)
{
    GroundShadow* shadow = self->shadows.head;
    while (shadow) {
        float distSq;
        int hide = 0;
        if (GroundShadowMgr__IsShadowHidden(self, shadow) || !GroundShadowMgr__IsShadowInView(self, view, shadow, &distSq)) hide = 1;
        if (hide) {
            GroundShadow__SetHiddenFlag(shadow);
        } else {
            GroundShadow__ClearHiddenFlag(shadow);
            shadow->update(shadow, distSq);
        }
        shadow = shadow->next;
    }
}

// Loads a shadow model. Shadows that are made without a model use the last one loaded.
GroundShadowModel* GroundShadowMgr__LoadModel(GroundShadowMgr* self, LoadContext* files, const char* name)
{
    ModelRef* file = LoadContext__LoadModel(files, name, 0, 0);
    if (!file) return 0;
    GroundShadowModel* model = (GroundShadowModel*)MemAlloc(sizeof(GroundShadowModel), 8);
    if (!model) return 0;
    *(ModelRef*)model = *file;
    self->models.AddTail(model);
    return model;
}

// Makes a shadow of the same width and length that does not turn with its owner. It fades out between two heights above the
// ground; viewDistance is the distance from the camera at which it disappears.
GroundShadow* GroundShadowMgr__CreateFixedShadow(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot,
    const F32* ownerAlpha, int onActors, IgnoreList* ignored, float size, float fadeStart, float fadeEnd, float viewDistance,
    float rayHeight, float lift)
{
    GroundShadow* shadow = GroundShadowMgr__AllocShadow(self, model, pos, rot, fadeStart, ownerAlpha, fadeEnd, onActors, viewDistance, ignored,
        rayHeight, lift);
    shadow->scale.Set(size, size, size);
    shadow->update = GroundShadow__UpdateFixed;
    GroundShadow__UpdateFixed(shadow, 0.0f);
    return shadow;
}

// The same for a shadow that turns with its owner.
GroundShadow* GroundShadowMgr__CreateTurningShadow(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot,
    float width, float length, const F32* ownerAlpha, int onActors, IgnoreList* ignored, float fadeStart, float fadeEnd,
    float viewDistance, float rayHeight, float lift)
{
    GroundShadow* shadow = GroundShadowMgr__AllocShadow(self, model, pos, rot, fadeStart, ownerAlpha, fadeEnd, onActors, viewDistance, ignored,
        rayHeight, lift);
    shadow->scale.Set(width, 0.0f, length);
    shadow->update = GroundShadow__UpdateTurning;
    GroundShadow__UpdateTurning(shadow, 0.0f);
    return shadow;
}

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
// Makes a shadow that is placed once and then stays.
GroundShadow* GroundShadowMgr__Dropped1(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot, const F32* ownerAlpha,
    IgnoreList* ignored, float size, float fadeStart, float fadeEnd, float viewDistance, float rayHeight, float lift)
{
    GroundShadow* shadow = GroundShadowMgr__AllocShadow(self, model, pos, rot, fadeStart, ownerAlpha, fadeEnd, 0, viewDistance, ignored,
        rayHeight, lift);
    shadow->scale.Set(size, size, size);
    shadow->mode = kShadowPlaceOnce;
    shadow->update = GroundShadow__UpdateFixed;
    GroundShadow__UpdateFixed(shadow, 0.0f);
    return shadow;
}

// Moves the shadow away from its owner; offset turns with the owner.
void GroundShadowMgr__Dropped2(GroundShadowMgr* self, GroundShadow* shadow, const Vec3f* offset)
{
    shadow->hasOffset = 1;
    shadow->offset = *offset;
    shadow->update(shadow, 0.0f);
}

// Deletes a shadow and clears the pointer to it.
int GroundShadowMgr__DeleteShadow(GroundShadowMgr* self, GP(GroundShadow)* shadow)
{
    GroundShadow* old = *shadow;
    if (old) {
        GroundShadowMgr__DestroyShadow(self, old);
        *shadow = 0;
    }
    return 1;
}

int GroundShadowMgr__HideShadow(GroundShadowMgr* self, GroundShadow* shadow)
{
    if (!shadow) return 0;
    shadow->hidden = 1;
    return 1;
}

int GroundShadowMgr__ShowShadow(GroundShadowMgr* self, GroundShadow* shadow)
{
    if (!shadow) return 0;
    shadow->hidden = 0;
    return 1;
}

int GroundShadowMgr__IsShadowHidden(GroundShadowMgr* self, GroundShadow* shadow)
{
    int hidden = 1;
    if (!shadow) return hidden;
    return shadow->hidden;
}

int GroundShadowMgr__SetShadowStrength(GroundShadowMgr* self, GroundShadow* shadow, float strength)
{
    if (!shadow) return 0;
    shadow->strength = strength;
    return 1;
}

// Fades to a strength of 0 to 1.
int GroundShadowMgr__FadeShadow(GroundShadowMgr* self, GroundShadow* shadow, float target, float seconds)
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
int GroundShadowMgr__SetShadowFadeStart(GroundShadowMgr* self, GroundShadow* shadow, float part)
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

// Stops a fade.
void GroundShadowMgr__Dropped3(GroundShadowMgr* self, GroundShadow* shadow) { shadow->fadeRate = 0.0f; }

GroundShadow* GroundShadowMgr__AllocShadow(GroundShadowMgr* self, GroundShadowModel* model, const Vec3f* pos, const Mtx33* rot, float fadeStart,
    const F32* ownerAlpha, float fadeEnd, int onActors, float viewDistance, IgnoreList* ignored, float rayHeight, float lift)
{
    GroundShadowModel* source;
    if (model) source = model;
    else source = self->models.tail;
    if (!source) return 0;
    GroundShadow* shadow = (GroundShadow*)MemAlloc(sizeof(GroundShadow), 8);
    if (!shadow) return 0;
    Instance__InitFromModel(source, shadow, &shadow->ownInfo, 1);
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
    shadow->mtx.m[3][1] = kFloatMin;
    self->shadows.AddTail(shadow);
    SceneMgr__AttachInstance(shadow, 0, 0);
    return shadow;
}

// Deletes a shadow and its list of ignored actors.
void GroundShadowMgr__DestroyShadow(GroundShadowMgr* self, GroundShadow* shadow)
{
    self->shadows.Remove(shadow);
    SceneMgr__DetachInstance(shadow, 0);
    Instance__Release(shadow);
    IgnoreList* ignored = shadow->ignored;
    if (ignored) PoolDelete(ignored);
    MemFree(shadow);
}

void GroundShadow__SetHiddenFlag(GroundShadow* shadow) { shadow->flags |= kInstanceHidden; }
void GroundShadow__ClearHiddenFlag(GroundShadow* shadow) { shadow->flags &= ~kInstanceHidden; }

// The squared distance of the owner from the camera; 0 if it is out of reach.
int GroundShadowMgr__IsShadowInView(GroundShadowMgr* self, const Mtx44* view, GroundShadow* shadow, F32* distSq)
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
void GroundShadow__UpdateFixed(GroundShadow* self, float distSq)
{
    if (self->mode == kShadowPlaced) {
        GroundShadow__UpdatePlacedAlpha(self, distSq);
        return;
    }
    Mtx44& m = self->mtx;
    GroundShadow__GetGroundXZ(self, &m.m[3][0], &m.m[3][2]);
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
            GroundShadow__SetHiddenFlag(self);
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
    GroundShadow__UpdateAlpha(self, m.m[3][1], distSq);
    self->UpdateBounds(Max(self->scale.x, 1.0f, Z(self->scale)));
    if (self->mode == kShadowPlaceOnce) self->mode = kShadowPlaced;
}

// The same for a shadow that turns with its owner.
void GroundShadow__UpdateTurning(GroundShadow* self, float distSq)
{
    if (self->mode == kShadowPlaced) {
        GroundShadow__UpdatePlacedAlpha(self, distSq);
        return;
    }
    Mtx44& m = self->mtx;
    GroundShadow__GetGroundXZ(self, &m.m[3][0], &m.m[3][2]);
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
            GroundShadow__SetHiddenFlag(self);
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
    GroundShadow__UpdateAlpha(self, m.m[3][1], distSq);
    self->UpdateBounds(Max(X(self->scale), 1.0f, Z(self->scale)));
    if (self->mode == kShadowPlaceOnce) self->mode = kShadowPlaced;
}

// Puts a shadow at the height of the ground below its owner.
void GroundShadow__Dropped1(GroundShadow* self)
{
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.Set(self->pos->x, self->pos->y + self->rayHeight, self->pos->z);
    if (gCollision->Find(&query)) self->mtx.m[3][1] = query.end.y + self->lift;
}
}
