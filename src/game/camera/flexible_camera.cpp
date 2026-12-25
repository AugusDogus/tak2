// FlexibleCamera, a camera made of weighted behaviours, and the behaviours: paths, springs and collision spheres.
#define OWNS_80106A6C
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/path.h"
#include "game/query.h"
#include "math/geom.h"

extern "C" {
int fn_80106BA0(FlexibleCamera* self, int stage, FCB_Behavior* behavior, float weight, float seconds);
void fn_80106D1C(FlexibleCamera* self, int stage, float seconds);
void fn_80106E28(FlexibleCamera* self, FCBEntry* entry, float weight, float seconds);
void fn_80106E6C(FlexibleCamera* self, int, float dt);
Vec3f fn_8010744C(FlexibleCamera* self, int stage, Vec3f rest, float dt, Array<Vec3f>* values);
void fn_80107734(FlexibleCamera* self);
void fn_8010779C(FlexibleCamera* self, float dt);
void fn_801078C8(FlexibleCamera* self, int index);
void fn_8010817C(FCB_CollisionSphere* self, PooledListChunk* contacts, int second);
Vec3f fn_80108248(FCB_CollisionSphere* self);
PooledListChunk* fn_801084D4(FCB_CollisionSphere* self, float radius);
void fn_80108950(FCB_CollisionSphere* self, Contact* contact, int second);
void fn_80108BC0(FCB_CollisionSphere* self, Contact* contact, int second);
int fn_80108C38(FCB_CollisionSphere* self, const Vec3f* normal, const Vec3f* a, const Vec3f* b, Vec3f* out);
void fn_80108EA0(FCB_CollisionSphere* self, Vec3f* point, int second);
void fn_80108ED0(FCB_CollisionSphere* self, Vec3f* point);
void fn_801090CC(FCB_CollisionSphere* self, Vec3f* point);

PathManager* GetPathManager() asm("GetPathMgr");
int FindGroupMask(PathManager* paths, const char* group) asm("fn_8026C1CC");
int GroupMaskOf(PathManager* paths, Path* path) asm("fn_8026C43C");
Path* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
Path* FindNearestPath(PathManager* paths, Vec3f pos, int groupMask) asm("PathManager__FindNearestPath");
void SetMeasureHeight(PathManager* paths, int on, int groupMask) asm("fn_8026C61C");
}

// Below this a time or a rate counts as zero.
#define kTiny 1e-07f
// Farther than any contact.
#define kFarAway 3.39e+38f

inline Camera::~Camera() {}

FlexibleCamera::FlexibleCamera() : anchors(8), behaviors(8)
{
    nextId = 0;
}

FlexibleCamera::~FlexibleCamera()
{
    fn_80106D1C(this, kFCBAll, 0.0f);
}

void FlexibleCamera::Camera_v02() { reset = 1; }

void FlexibleCamera::Camera_v03() { reset = 1; }

// Adds a behaviour to a stage (FCBStage); its weight grows from 0 in the given time. Returns the id of the entry.
extern "C" int fn_80106BA0(FlexibleCamera* self, int stage, FCB_Behavior* behavior, float weight, float seconds)
{
    FCBEntry e;
    e.removeWhenDone = 0;
    e.weight = 0.0f;
    e.stage = stage;
    e.behavior = behavior;
    e.id = self->nextId++;
    fn_80106E28(self, &e, weight, seconds);
    behavior->FCB_Behavior_v01();
    self->behaviors.Add(e);
    return e.id;
}

// Removes the behaviours of a stage or all of them (kFCBAll), at once or after a fade.
extern "C" void fn_80106D1C(FlexibleCamera* self, int stage, float seconds)
{
    int i = 0;
    if (seconds == 0.0f) {
        while (i < self->behaviors.Count()) {
            FCBEntry* e = &self->behaviors[i];
            if (stage == kFCBAll || e->stage == stage) fn_801078C8(self, i);
            else i++;
        }
    } else {
        for (int j = self->behaviors.count - 1; j >= 0; j--) {
            FCBEntry* e = &self->behaviors[j];
            if (stage == kFCBAll || e->stage == stage) {
                e->removeWhenDone = 1;
                fn_80106E28(self, e, 0.0f, seconds);
            }
        }
    }
}

// Makes the weight of an entry go to a new value in the given time.
extern "C" void fn_80106E28(FlexibleCamera* self, FCBEntry* entry, float weight, float seconds)
{
    entry->wantedWeight = weight;
    if (__builtin_fabsf(seconds) < kTiny) {
        entry->weight = weight;
        entry->rate = 0.0f;
    } else {
        entry->rate = (weight - entry->weight) / seconds;
    }
}

// Evaluates the stages one after the other; the int is not used. The smoothing stages find their input in goal and the old
// value in pos.
extern "C" void fn_80106E6C(FlexibleCamera* self, int, float dt)
{
    self->anchor = fn_8010744C(self, kFCBAnchor, Vec3f(0.0f, 0.0f, 0.0f), dt, &self->anchors);
    self->pos = self->look;
    self->nextLook = fn_8010744C(self, kFCBLook, self->anchor, dt, 0);
    self->pos = self->eye;
    self->nextEye = fn_8010744C(self, kFCBEye, self->anchor - Vec3f(0.0f, 0.0f, 1.0f), dt, 0);
    self->pos = self->nextEye;
    self->nextEye = fn_8010744C(self, kFCBEyeCollide, self->nextEye, dt, 0);
    self->pos = self->up;
    self->nextUp = fn_8010744C(self, kFCBUp, Vec3f(0.0f, 1.0f, 0.0f), dt, 0);
    if (self->reset) {
        self->look = self->nextLook;
        self->eye = self->nextEye;
        self->up = self->nextUp;
        self->reset = 0;
    } else {
        self->pos = self->look;
        self->goal = self->nextLook;
        self->look = fn_8010744C(self, kFCBLookSmooth, self->nextLook, dt, 0);
        self->pos = self->eye;
        self->goal = self->nextEye;
        self->eye = fn_8010744C(self, kFCBEyeSmooth, self->nextEye, dt, 0);
        self->pos = self->up;
        self->goal = self->nextUp;
        self->up = fn_8010744C(self, kFCBUpSmooth, self->nextUp, dt, 0);
    }
    self->pos = self->eye;
    self->eye = fn_8010744C(self, kFCBEyeFinal8, self->eye, dt, 0);
    self->pos = self->eye;
    self->eye = fn_8010744C(self, kFCBEyeFinal9, self->eye, dt, 0);
    self->pos = self->eye;
    self->eye = fn_8010744C(self, kFCBEyeFinal10, self->eye, dt, 0);
}

void FlexibleCamera::ComputeMatrix(Mtx44* out)
{
    float dt = gTime.dt;
    fn_8010779C(this, dt);
    if (reset) fn_80107734(this);
    fn_80106E6C(this, 0, dt);
    fn_8021428C(&eye, &look, &up, out);
}

// Weighted sum of the behaviours of a stage. If the weights do not reach 1, rest gets what is missing, otherwise the sum
// is divided by them. The single values are put into the array values if there is one.
extern "C" Vec3f fn_8010744C(FlexibleCamera* self, int stage, Vec3f rest, float dt, Array<Vec3f>* values)
{
    float weight = 0.0f;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    if (values) values->Clear();
    for (int i = self->behaviors.count - 1; i >= 0; i--) {
        FCBEntry* e = &self->behaviors[i];
        if (e->stage == stage) {
            Vec3f v = e->behavior->FCB_Behavior_v00(self, dt);
            weight += e->weight;
            sum += v * e->weight;
            if (values) values->Add(v);
        }
    }
    if (weight < 1.0f) return sum + rest * (1.0f - weight);
    return sum * (1.0f / weight);
}

// Tells all behaviours that the camera starts.
extern "C" void fn_80107734(FlexibleCamera* self)
{
    for (int i = self->behaviors.count - 1; i >= 0; i--) self->behaviors[i].behavior->FCB_Behavior_v01();
}

// Moves the weights. A behaviour with a time starts to fade out when its fade in is done, and is removed after that.
extern "C" void fn_8010779C(FlexibleCamera* self, float dt)
{
    for (int i = self->behaviors.count - 1; i >= 0; i--) {
        FCBEntry* e = &self->behaviors[i];
        int done = 0;
        float rate = e->rate;
        if (__builtin_fabsf(rate) >= kTiny) {
            float weight = rate * dt + e->weight;
            e->weight = weight;
            if ((rate > 0.0f && weight > e->wantedWeight) || (rate < 0.0f && weight < e->wantedWeight)) {
                e->weight = e->wantedWeight;
                done = 1;
            }
        } else if (e->behavior->time > 0.0f) {
            fn_80106E28(self, e, 0.0f, e->behavior->time);
            e->removeWhenDone = 1;
        } else {
            done = 1;
        }
        if (done && e->removeWhenDone) fn_801078C8(self, i);
    }
}

// Deletes a behaviour and its entry.
extern "C" void fn_801078C8(FlexibleCamera* self, int index)
{
    Array<FCBEntry>& list = self->behaviors;
    delete list[index].behavior;
    list.RemoveAt(index);
}

// Looks in the groups "name" and "Aname" for the path nearest to the anchor. A path of the group "Aname" is replaced by
// its partner in "Bname", whose name differs in the first letter. Without a path the anchor itself is the value.
extern "C" Vec3f fn_80107980(FCB_SplineBased* self, FlexibleCamera* camera, float dt)
{
    char buffer[0x68];
    PathManager* paths = GetPathManager();
    Path* partner = 0;
    strcpy(buffer + 1, self->name);
    buffer[0] = 'A';
    int groupA = FindGroupMask(paths, buffer);
    buffer[0] = 'B';
    int groupB = FindGroupMask(paths, buffer);
    int group = FindGroupMask(paths, self->name);
    Vec3f anchor = camera->Anchor();
    Path* path = FindNearestPath(paths, anchor, groupA | group);
    if (path == 0) return anchor;
    if (GroupMaskOf(paths, path) == groupA) {
        strcpy(buffer, path->name);
        buffer[0] = 'B';
        partner = FindPath(paths, buffer, groupB);
    }
    if (partner == 0) partner = path;
    float distance = partner->GetNearestDistance(anchor);
    return partner->EvaluateAtDistance(distance + self->lead);
}

// Makes the paths of the three groups measure distances with the height (Path::measureHeight).
void FCB_SplineBased::FCB_Behavior_v01()
{
    char buffer[0x68];
    PathManager* paths = GetPathManager();
    strcpy(buffer + 1, name);
    buffer[0] = 'A';
    int groupA = FindGroupMask(paths, buffer);
    buffer[0] = 'B';
    int groupB = FindGroupMask(paths, buffer);
    int group = FindGroupMask(paths, name);
    SetMeasureHeight(paths, 1, groupA | groupB | group);
}

static inline float Sign(float v)
{
    if (fn_8018123C(v, kTiny)) return 0.0f;
    if (v > 0.0f) return 1.0f;
    return -1.0f;
}

// The force on each axis is the distance to the goal raised to a power. The velocity is damped per frame, not per second,
// and set to zero when it and its change are both below 0.1.
extern "C" Vec3f fn_80107BA0(FCB_MassMovement* self, FlexibleCamera* camera, float dt)
{
    Vec3f p = camera->Pos();
    Vec3f goal = camera->Goal();
    Vec3f d = goal - p;
    Vec3f a = Abs(d);
    d.Set(powf(a.x, self->power) * Sign(d.x), powf(a.y, self->power) * Sign(d.y), powf(a.z, self->power) * Sign(d.z));
    Vec3f acceleration = d * (1.0f / self->mass);
    Vec3f change = acceleration * dt;
    if (LenSq(self->vel) < 0.01f && LenSq(change) < 0.01f)
        ZeroVec(self->vel);
    else
        self->vel = self->vel * self->damping + change;
    return p + self->vel * dt;
}

// Position of the actor.
extern "C" Vec3f fn_80107F4C(FCB_Behavior_36E7E8* self, FlexibleCamera* camera, float dt) { return self->actor->pos; }

// Point behind the anchor, on the line from the look point, raised by the height.
extern "C" Vec3f fn_80107F74(FCB_LineOfSite* self, FlexibleCamera* camera, float dt)
{
    Vec3f p = camera->Anchor();
    Vec3f d = p - camera->NextLook();
    d.Normalize();
    d *= self->distance;
    Vec3f r = p + d;
    r.y += self->height;
    return r;
}

// Goes through the contacts of the sphere query: the first pass finds the nearest point, the second one a point on the
// other side of the centre.
extern "C" void fn_8010817C(FCB_CollisionSphere* self, PooledListChunk* contacts, int second)
{
    if (second) {
        self->secondDist = kFarAway;
    } else {
        self->hasSecond = second;
        self->nearestDist = kFarAway;
    }
    for (Contact* c = Contact::First(contacts); c; c = c->next) {
        U32 type = c->b->type.value;
        if (kClass_Terrain[0].Is(type)) fn_80108950(self, c, second);
        else if (kClass_40000000[0].Is(type)) fn_80108BC0(self, c, second);
    }
}

// Movement that takes the nearest point out of the sphere. Between two contacts the part along the line through them
// is left out.
extern "C" Vec3f fn_80108248(FCB_CollisionSphere* self)
{
    Vec3f r(0.0f, 0.0f, 0.0f);
    if (self->nearestDist >= self->radius * self->radius) return r;
    float d = sqrtf(self->nearestDist);
    if (IsZero(d, self->radius)) return r;
    r = self->delta * (self->radius / d - 1.0f);
    if (self->hasSecond) {
        Vec3f along, toCentre;
        toCentre = self->pos - self->nearest;       // not used
        float k = Dot(r, self->second) / self->second.Length();
        along = self->second * k;
        r = r - along;
    }
    return r;
}

// Contacts of a sphere around pos with the terrain and the static boxes, 0 without any.
extern "C" PooledListChunk* fn_801084D4(FCB_CollisionSphere* self, float radius)
{
    CQuerySphere q;
    SphereShape& s = q.sphere;
    s.Set(self->pos, radius);
    q.includeMask = kLayerC0000000;
    return CastQuery(&q);
}

// Position of the camera, pushed out of the scene.
extern "C" Vec3f fn_80108824(FCB_CollisionSphere* self, FlexibleCamera* camera, float dt)
{
    if (__builtin_fabsf(dt) < kTiny) return camera->pos;
    self->pos = camera->Pos();
    PooledListChunk* contacts = fn_801084D4(self, self->radius);
    if (contacts) {
        fn_8010817C(self, contacts, 0);
        fn_8010817C(self, contacts, 1);
        Vec3f d = fn_80108248(self);
        return self->pos + d;
    }
    return self->pos;
}

// Reports the nearest point of each terrain triangle that the centre is in front of.
extern "C" void fn_80108950(FCB_CollisionSphere* self, Contact* contact, int second)
{
    for (Touch* t = contact->touches; t; t = t->next) {
        MeshFaces& faces = ((SphereMeshPair*)(CollisionPair*)t->pair)->touching;
        int n = faces.Count();
        for (int i = 0; i < n; i++) {
            TerrainTriangle* triangle = (*faces.faces)[i].triangle;
            if (triangle->surface == self->noCollide) continue;
            Vec3f normal(triangle->Normal());
            const Vec3f& a = triangle->P0();
            const Vec3f& b = triangle->P1();
            const Vec3f& c = triangle->P2();
            Vec3f p(self->pos - a);
            float d = Dot(normal, p);
            if (d <= 0.0f) continue;
            if (!fn_80108C38(self, &normal, &a, &b, &p) && !fn_80108C38(self, &normal, &b, &c, &p) &&
                !fn_80108C38(self, &normal, &c, &a, &p))
                p = self->pos - normal * d;
            fn_80108EA0(self, &p, second);
        }
    }
}

// Reports the nearest point of each static box.
extern "C" void fn_80108BC0(FCB_CollisionSphere* self, Contact* contact, int second)
{
    for (Touch* t = contact->touches; t; t = t->next) {
        SphereObbPair* pair = (SphereObbPair*)(CollisionPair*)t->pair;
        if (pair->kind == kPairSphereObb && ((StaticBox*)(ObbShape*)pair->box)->surface != self->noCollide)
            fn_80108EA0(self, &pair->point, second);
    }
}

// If pos is outside of the edge from a to b of a triangle, puts the nearest point of the edge into out. Else returns 0.
extern "C" int fn_80108C38(FCB_CollisionSphere* self, const Vec3f* normal, const Vec3f* a, const Vec3f* b, Vec3f* out)
{
    Vec3f edge = *b - *a;
    Vec3f side = Cross(edge, *normal);
    Vec3f d = self->pos - *a;
    if (Dot(d, side) < 0.0f) return 0;
    float fromA = Dot(d, edge);
    if (fromA <= 0.0f) {
        *out = *a;
    } else {
        d = *b - self->pos;
        float toB = Dot(d, edge);
        if (toB <= 0.0f) *out = *b;
        else *out = *a + edge * (fromA / (fromA + toB));
    }
    return 1;
}

// Takes a contact point in the first or the second pass.
extern "C" void fn_80108EA0(FCB_CollisionSphere* self, Vec3f* point, int second)
{
    if (second) fn_80108ED0(self, point);
    else fn_801090CC(self, point);
}

static inline bool Same(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// Second pass: of the points on the other side of the centre keeps the one closest to the nearest point.
extern "C" void fn_80108ED0(FCB_CollisionSphere* self, Vec3f* point)
{
    if (Same(*point, self->nearest)) return;
    Vec3f a, b;
    a = self->nearest - self->pos;
    b = *point - self->pos;
    if (Dot(a, b) > 0.0f) return;
    float dist = LenSq(a - b);
    self->hasSecond = 1;
    if (dist >= self->secondDist) return;
    self->secondDist = dist;
    self->second = *point - self->nearest;
}

// First pass: keeps the point nearest to the centre.
extern "C" void fn_801090CC(FCB_CollisionSphere* self, Vec3f* point)
{
    Vec3f d = self->pos - *point;
    float dist = LenSq(d);
    if (dist < self->nearestDist) {
        self->delta = d;
        self->nearestDist = dist;
        self->nearest = *point;
    }
}

// First the inner sphere, then the outer one with its share of the push. The push is still measured against the inner radius,
// so a contact between the two radii does nothing.
extern "C" Vec3f fn_80109190(FCB_DoubleCollisionSphere* self, FlexibleCamera* camera, float dt)
{
    if (__builtin_fabsf(dt) < kTiny) return camera->pos;
    self->pos = fn_80108824(self, camera, dt);
    PooledListChunk* contacts = fn_801084D4(self, self->outerRadius);
    if (contacts) {
        fn_8010817C(self, contacts, 0);
        fn_8010817C(self, contacts, 1);
        Vec3f d = fn_80108248(self) * self->outerPush;
        return self->pos + d;
    }
    return self->pos;
}

// Position of the camera, moved by the offset.
extern "C" Vec3f fn_801092D4(FCB_Behavior_36E748* self, FlexibleCamera* camera, float dt)
{
    if (__builtin_fabsf(dt) < kTiny) return camera->pos;
    return camera->Pos() + self->offset;
}
