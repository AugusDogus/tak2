// Leaves on the ground: groups that are laid out again wherever the player looks, clusters that lie in a circle, and the
// actors (movers) that blow them about.
#include "game/functions.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "math/color.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/lodbounds.h"
#include "game/path.h"
#include "game/query.h"
#include "game/water.h"
#include "game/inline/placement_new.h"

enum { kNoGroundColor = 0xFFFF };

extern "C" {
extern Vec3f kUpVector;              // up
}

static inline float Height(const Leaf& leaf) { return leaf.type->height; }
static inline void SetPathPos(Leaf& leaf, float pathPos) { leaf.pathPos = pathPos; }
static inline const Vec3f& Pos(const Leaf& leaf) { return leaf.motion.pos; }
static inline const Mtx33& Rot(const Leaf& leaf) { return leaf.motion.rot; }
static inline void SetPush(Leaf* leaf, const Vec3f& push) { leaf->push = push; }
static inline LeafInstance* Leaves(LeafCluster* cluster) { return cluster->leaves; }

LeafSystem* gLeafSystem = 0;

extern "C" LeafSystem* LeafSystem__Construct(LeafSystem* self)
{
    new (&self->unk_00) List<LeafSystemEntry>(0);
    for (int i = 0; i < 8; i++) new (&self->movers[i]) LeafMover;
    new (&self->groups) List<LeafGroup>(0);
    new (&self->clusters) List<LeafCluster>(0);
    self->unk_10 = 0;
    self->moverCount = 0;
    LeafSystem__SetFade(self, 15.0f, 10.0f, 2.0f);
    return self;
}

// Destructor; bit 0 of flags also frees the memory.
extern "C" void LeafSystem__Destroy(LeafSystem* self, int flags)
{
    LeafSystem__Clear(self);
    self->clusters.~List<LeafCluster>();
    self->groups.~List<LeafGroup>();
    self->unk_00.~List<LeafSystemEntry>();
    if (flags & 1) ::operator delete(self);
}

// Called after the constructor, does nothing.
extern "C" int LeafSystem__Init(LeafSystem* self) { return 1; }

// Removes all clusters, groups and movers.
extern "C" void LeafSystem__Clear(LeafSystem* self)
{
    LeafCluster* cluster;
    while ((cluster = self->clusters.head) != 0) LeafSystem__DestroyCluster(self, cluster);
    LeafGroup* group;
    while ((group = self->groups.head) != 0) LeafSystem__DestroyGroup(self, group);
    LeafSystemEntry* entry = self->unk_00.head;
    self->moverCount = 0;
    while (entry) {
        self->unk_00.Remove(entry);
        delete entry;
        entry = self->unk_00.head;
    }
    self->unk_10 = 0;
}

// Moves all leaves. view1 and view2 are the view matrices of the players, view2 is 0 with one player.
extern "C" void LeafSystem__Update(LeafSystem* self, Mtx44* view1, Mtx44* view2)
{
    LeafSystem__UpdateMovers(self);
    Vec3f eyes[2];
    Vec3f directions[2];
    int views = 1;
    Vec3f offset;
    offset = view1->Pos();
    eyes[0] = view1->Unrotate(offset);
    Negate(eyes[0]);
    directions[0] = view1->Col2();
    Negate(directions[0]);
    if (view2) {
        views = 2;
        offset = view2->Pos();
        eyes[1] = view2->Unrotate(offset);
        Negate(eyes[1]);
        directions[1] = view2->Col2();
        Negate(directions[1]);
    }
    for (LeafGroup* group = self->groups.head; group; group = group->next) LeafSystem__UpdateGroup(self, group, eyes, directions, views);
    for (LeafCluster* cluster = self->clusters.head; cluster;) {
        LeafCluster* next = cluster->next;
        if (cluster->active || LeafSystem__TryActivateCluster(self, cluster)) {
            LeafSystem__UpdateCluster(self, cluster);
            LeafSystem__TryDeactivateCluster(self, cluster);
        }
        cluster = next;
    }
}

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
// Switches a mover off.
extern "C" void LeafSystem__Dropped1(LeafSystem* self, int mover) { self->movers[mover].strength = 0.0f; }

// Adds a mover that has its full power from maxSpeed on.
extern "C" LeafMover* LeafSystem__Dropped2(LeafSystem* self, CActor* actor, int side, float radius, float strength, float maxSpeed)
{
    LeafMover* mover = &self->movers[self->moverCount++];
    mover->actor = actor;
    mover->side = side;
    mover->radius = radius;
    mover->strength = strength;
    mover->path = 0;
    mover->pathPos = 0.0f;
    mover->speedScale = 1.0f / (maxSpeed * maxSpeed);
    return mover;
}

// Adds a group for an actor.
extern "C" void LeafSystem__Dropped3(LeafSystem* self, LeafGroup* group, float width, float length, float maxSpeed)
{
    group->pathPos = 0.0f;
    group->speedScale = 1.0f / (maxSpeed * maxSpeed);
    group->halfWidth = width * 0.5f;
    group->nearRadius = length * 0.3f;
    group->length = length;
    self->groups.AddTail(group);
}

// Moves the leaves of a cluster to another place.
extern "C" void LeafSystem__Dropped4(LeafSystem* self, LeafCluster* cluster, const Vec3f* pos)
{
    for (int i = 0; i < cluster->count; i++) {
        cluster->leaves[i].instance.alpha = 1.0f;
        cluster->leaves[i].leaf.pathPos = 0.0f;
    }
    cluster->pos = *pos;
}

// Leaves of a group fade between the distances start and end, or by rate per second when they are out of view.
extern "C" void LeafSystem__SetFade(LeafSystem* self, float end, float start, float rate)
{
    float range = end - start;
    float one = 1.0f;
    float startSq = start * start;
    self->fadeRate = rate;
    float scale = one / range;
    self->fadeStartSq = startSq;
    self->fadeScale = scale * scale;
}

// Reads speed, axes and place on the path of the actor of a mover.
static inline void UpdateMover(LeafMover* mover)
{
    mover->speedSq = LenSq(mover->actor->vel);
    mover->along = mover->actor->rot.Fwd();
    mover->across = mover->actor->rot.Right();
    mover->power = Min(sqrtf(mover->speedSq * mover->speedScale), 1.0f);
    if (mover->path) mover->pathPos = Max(mover->path->GetNearestDistance(mover->actor->pos), 0.0f);
}

// Updates all movers.
extern "C" void LeafSystem__UpdateMovers(LeafSystem* self)
{
    for (int i = 0; i < self->moverCount; i++) UpdateMover(&self->movers[i]);
}

// Creates the leaves of a group or a cluster.
extern "C" LeafInstance* LeafSystem__Dropped5(LeafSystem* self, LoadContext* files, LeafType* type, int count)
{
    ModelRef* model = LoadContext__LoadModel(files, "jeff-leaf", 0, 0);
    if (!model) return 0;
    LeafInstance* leaves = (LeafInstance*)MemAlloc(count * sizeof(LeafInstance), 8);
    for (int i = 0; i < count; i++) {
        Instance__InitFromModel(model, &leaves[i].instance, &leaves[i].info, 1);
        leaves[i].instance.mtx.SetIdentity();
        leaves[i].leaf.matrix = &leaves[i].instance.mtx;
        leaves[i].leaf.type = type;
    }
    return leaves;
}

// Frees the array of a group or a cluster.
extern "C" void LeafSystem__FreeLeaves(LeafSystem* self, LeafInstance* leaves, int count)
{
    if (leaves) MemFree(leaves);
}

extern "C" void LeafSystem__SetInstancesVisible(LeafSystem* self, LeafInstance* leaves, int count, int visible)
{
    for (int i = 0; i < count; i++) {
        if (visible) leaves[i].instance.flags &= ~kInstanceHidden;
        else leaves[i].instance.flags |= kInstanceHidden;
    }
}

extern "C" void LeafSystem__AttachInstances(LeafSystem* self, LeafInstance* leaves, int count)
{
    for (int i = 0; i < count; i++) SceneMgr__AttachInstance(&leaves[i].instance, 0, 0);
}

extern "C" void LeafSystem__DetachInstances(LeafSystem* self, LeafInstance* leaves, int count)
{
    for (int i = 0; i < count; i++) SceneMgr__DetachInstance(&leaves[i].instance, 0);
}

static inline int ClampByte(int v)
{
    if (v < 0) return 0;
    if (v > 255) return 255;
    return v;
}

// Shades a leaf with the colour of the ground, 5 bits red (lowest), 6 green, 5 blue. A dark ground gives a darker base.
extern "C" void LeafSystem__SetLeafShade(LeafSystem* self, LeafInstance* leaf, unsigned color)
{
    struct Rgb {
        U8 r, g, b;
    };
    Rgb light = { 160, 160, 160 };
    Rgb dark = { 60, 60, 60 };
    int r = (color & 0x1F) << 3;
    int g = (color >> 3) & 0xFC;
    int b = (color >> 8) & 0xF8;
    Color shade;
    if (g > 127) {
        shade.r = ClampByte(light.r + r);
        shade.g = ClampByte(light.g + g);
        shade.b = ClampByte(light.b + b);
    } else {
        shade.r = ClampByte(dark.r + r);
        shade.g = ClampByte(dark.g + g);
        shade.b = ClampByte(dark.b + b);
    }
    shade.a = 255;
    leaf->shade[0] = shade;
    leaf->shade[1] = shade;
    leaf->shade[2] = shade;
    leaf->shade[3] = shade;
}

extern "C" void LeafSystem__DestroyGroup(LeafSystem* self, LeafGroup* group)
{
    LeafSystem__DetachInstances(self, group->leaves, group->count);
    LeafSystem__FreeLeaves(self, group->leaves, group->count);
    List<LeafGroup>* list = &self->groups;
    list->Remove(group);
    delete group;
}

// The view that shows the leaves of a mover: its own, or else the nearer one.
extern "C" int LeafSystem__SelectView(LeafSystem* self, LeafMover* mover, Vec3f* eyes, Vec3f* directions, int views)
{
    if (views == 1) return 0;
    if (mover->side >= 0) return mover->side;
    Vec3f pos = mover->actor->pos;
    float distSq0 = LenSq(eyes[0] - pos);
    float distSq1 = LenSq(eyes[1] - pos);
    return distSq0 >= distSq1;
}

// Is the actor of the group near enough to the eye?
extern "C" int LeafSystem__IsGroupVisible(LeafSystem* self, LeafGroup* group, Vec3f* eye, Vec3f* direction)
{
    Vec3f d = group->actor->pos - *eye;
    return LenSq(d) < group->viewDistSq;
}

// Sets d to the way from the eye to the leaf.
static inline int IsNearOnPath(LeafGroup* group, const LeafInstance& leaf, const Vec3f& eye, Vec3f& d)
{
    d = leaf.leaf.motion.pos - eye;
    return group->pathPos - leaf.leaf.pathPos < group->length * 0.4f;
}

static inline int IsInView(LeafGroup* group, const LeafInstance& leaf, const Vec3f& eye, const Vec3f& direction, Vec3f& d)
{
    d = leaf.leaf.motion.pos - eye;
    float nearSq = group->nearSq;
    if (Dot(d, direction) > 0.0f) return 1;
    return LenSq(d) < nearSq;
}

static inline void SetAlpha(LeafInstance& leaf, float alpha) { leaf.instance.alpha = Clamp(alpha, 0.0f, 1.0f); }

// Moves and fades the leaves of a group. Those that have faded out are laid out again near the actor while the group is
// spawning, or else hidden.
extern "C" void LeafSystem__UpdateGroup(LeafSystem* self, LeafGroup* group, Vec3f* eyes, Vec3f* directions, int views)
{
    UpdateMover(group);
    int view = LeafSystem__SelectView(self, group, eyes, directions, views);
    int visible = LeafSystem__IsGroupVisible(self, group, &eyes[view], &directions[view]);
    if (visible != group->visible) {
        if (!visible) LeafSystem__SetInstancesVisible(self, group->leaves, group->count, 0);
        else if (group->spawning) LeafSystem__SpawnGroupLeaves(self, group);
        group->visible = visible;
    }
    if (visible) {
        float dt = gTime.dt;
        for (int i = 0; i < group->count; i++) {
            LeafSystem__UpdateLeaf(self, group, dt, &group->leaves[i]);
            Vec3f d;
            int inView = group->stripPath ? IsNearOnPath(group, group->leaves[i], eyes[view], d)
                                       : IsInView(group, group->leaves[i], eyes[view], directions[view], d);
            if (inView) {
                SetAlpha(group->leaves[i], 1.0f - (LenSq(d) - self->fadeStartSq) * self->fadeScale);
            } else if (group->leaves[i].instance.alpha > 0.1f) {
                group->leaves[i].instance.alpha = Clamp(group->leaves[i].instance.alpha - dt * self->fadeRate, 0.0f, 1.0f);
            } else if (group->spawning) {
                LeafSystem__SpawnGroupLeaf(self, group, &group->leaves[i]);
            } else {
                group->leaves[i].instance.flags |= kInstanceHidden;
            }
        }
    }
}

// Lays out all leaves of a group.
extern "C" void LeafSystem__SpawnGroupLeaves(LeafSystem* self, LeafGroup* group)
{
    for (int i = 0; i < group->count; i++) LeafSystem__SpawnGroupLeaf(self, group, &group->leaves[i]);
}

// Horizontal unit vector in a random direction.
static inline Vec3f RandomHeading()
{
    Vec3f d;
    Self(d).Set(Random__FloatSigned(), 0.0f, Random__FloatSigned());
    NormFast(Self(d));
    return d;
}

// Lays a leaf on the ground at a random place ahead of the actor of the group, or of its place on the path.
extern "C" void LeafSystem__SpawnGroupLeaf(LeafSystem* self, LeafGroup* group, LeafInstance* leaf)
{
    leaf->instance.flags &= ~kInstanceHidden;
    Vec3f pos;
    if (group->stripPath) {
        float ahead = (Random__Float() + group->power) * 0.5f + 0.5f;
        ahead = ahead * group->length + group->pathPos;
        SetPathPos(leaf->leaf, ahead);
        pos = group->stripPath->EvaluateAtDistance(ahead);
        float offset = group->halfWidth * Random__FloatSigned();
        Vec3f across = Cross(group->stripPath->GetTangentAtDistance(ahead), kUpVector);
        pos += across * offset;
        leaf->instance.alpha = 0.0f;
    } else {
        pos = group->actor->pos;
        float ahead = (Random__Float() + group->power) * 0.5f + 0.5f;
        pos += group->along * (group->length * ahead);
        float halfWidth = ahead * group->halfWidth * 4.0f + group->halfWidth;
        pos += group->across * (Random__FloatSigned() * halfWidth);
    }
    Vec3f normal;
    U16 color;
    float ground = Leaf__FindGround(pos.x, Self(pos).z, 100000.0f, 0.5f, &normal, &color);
    Self(pos).y = ground + Height(leaf->leaf);
    LeafSystem__SetLeafShade(self, leaf, color);
    Leaf__AlignToGround(normal, RandomHeading(), leaf->instance.mtx);
    leaf->instance.mtx.SetPos(pos);
    Leaf__StopAtMatrix(&leaf->leaf, 1);
    leaf->instance.UpdateBounds();
}

// Lays a leaf on the ground behind the actor of a group.
extern "C" void LeafSystem__Dropped6(LeafSystem* self, LeafGroup* group, LeafInstance* leaf)
{
    Vec3f pos = group->actor->pos - group->along * (group->length * 1.5f);
    Vec3f normal;
    U16 color;
    float ground = Leaf__FindGround(pos.x, pos.z, 100000.0f, 0.5f, &normal, &color);
    pos.y = ground + Height(leaf->leaf);
    LeafSystem__SetLeafShade(self, leaf, color);
    Vec3f heading(0.0f, 0.0f, 1.0f);
    Leaf__AlignToGround(normal, heading, leaf->instance.mtx);
    leaf->instance.mtx.SetPos(pos);
}

// Shows a cluster if a mover is in view distance of it.
extern "C" int LeafSystem__TryActivateCluster(LeafSystem* self, LeafCluster* cluster)
{
    for (int i = 0; i < self->moverCount; i++) {
        Vec3f d = self->movers[i].actor->pos - cluster->pos;
        if (LenSq(d) < cluster->viewDistSq) {
            LeafSystem__ActivateCluster(self, cluster);
            return 1;
        }
    }
    return 0;
}

// Hides a cluster if no mover is in view distance of it, or destroys it if it is a temporary one.
extern "C" void LeafSystem__TryDeactivateCluster(LeafSystem* self, LeafCluster* cluster)
{
    for (int i = 0; i < self->moverCount; i++) {
        Vec3f d = self->movers[i].actor->pos - cluster->pos;
        if (LenSq(d) < cluster->viewDistSq) return;
    }
    if (cluster->temporary) {
        LeafSystem__DestroyCluster(self, cluster);
    } else {
        cluster->active = 0;
        LeafSystem__HideCluster(self, cluster);
    }
}

// Lays out the leaves of a cluster and shows them.
extern "C" void LeafSystem__ActivateCluster(LeafSystem* self, LeafCluster* cluster)
{
    cluster->active = 1;
    LeafSystem__PlaceClusterLeaves(self, cluster);
    LeafSystem__ShowCluster(self, cluster);
}

extern "C" void LeafSystem__DestroyCluster(LeafSystem* self, LeafCluster* cluster)
{
    if (cluster) {
        List<LeafCluster>* list = &self->clusters;
        list->Remove(cluster);
        if (cluster->visible) LeafSystem__DetachInstances(self, cluster->leaves, cluster->count);
        LeafSystem__FreeLeaves(self, cluster->leaves, cluster->count);
        delete cluster;
    }
}

// Moves the leaves of a cluster. Of the movers that touch its circle only the nearest one counts.
extern "C" void LeafSystem__UpdateCluster(LeafSystem* self, LeafCluster* cluster)
{
    LeafMover* nearest = 0;
    for (int i = 0; i < self->moverCount; i++) {
        LeafMover* mover = &self->movers[i];
        Vec3f d = cluster->pos - mover->actor->pos;
        float distSq = LenSq(d);
        mover->distSq = distSq;
        float reach = mover->radius + cluster->radius;
        reach = reach * reach;
        if (!(distSq >= reach)) {
            if (!nearest || distSq < nearest->distSq) nearest = mover;
        }
    }
    float dt = gTime.dt;
    for (int j = 0; j < cluster->count; j++) LeafSystem__UpdateLeaf(self, nearest, dt, &cluster->leaves[j]);
}

extern "C" void LeafSystem__ShowCluster(LeafSystem* self, LeafCluster* cluster)
{
    if (!cluster->visible) {
        LeafSystem__AttachInstances(self, cluster->leaves, cluster->count);
        cluster->visible = 1;
    }
}

extern "C" void LeafSystem__HideCluster(LeafSystem* self, LeafCluster* cluster)
{
    if (cluster->visible) {
        LeafSystem__DetachInstances(self, cluster->leaves, cluster->count);
        cluster->visible = 0;
    }
}

// Lays out the leaves of a cluster.
extern "C" void LeafSystem__PlaceClusterLeaves(LeafSystem* self, LeafCluster* cluster)
{
    for (int i = 0; i < cluster->count; i++) {
        U16 color;
        Leaf__PlaceInCircle(&cluster->pos, cluster->radius, Height(Leaves(cluster)[i].leaf), &cluster->leaves[i].instance.mtx, &color);
        Leaf__StopAtMatrix(&cluster->leaves[i].leaf, 1);
        LeafSystem__SetLeafShade(self, &cluster->leaves[i], color);
        cluster->leaves[i].instance.UpdateBounds();
    }
}

// Random place for a leaf on the ground of a circle. The leaves form a heap that is a tenth of the radius high in the middle.
// height is the distance of a leaf from the ground; color gets the colour of the ground.
extern "C" void Leaf__PlaceInCircle(const Vec3f* center, float radius, float height, Mtx44* matrix, U16* color)
{
    Vec2f u;
    do {
        float x = Random__FloatSigned(), y = Random__FloatSigned();
        u.x = x;
        u.y = y;
    } while (u.x * u.x + u.y * u.y > 1.0f);
    Vec3f place;
    Vec3f& pos = place;
    Vec3f normal;
    pos.x = u.x * radius + center->x;
    pos.z = u.y * radius + center->z;
    float ground = Leaf__FindGround(pos.x, pos.z, center->y, 0.5f, &normal, color);
    float heap = radius * 0.1f;
    pos.y = (1.0f - (u.x * u.x + u.y * u.y)) * heap + (ground + height);
    Vec3f heading = RandomHeading();
    Leaf__AlignToGround(normal, heading, *matrix);
    matrix->SetPos(place);
}

static inline const TriangleHit* BestHit(const RayMeshPair* pair)
{
    if (!pair->best.triangle) return 0;
    return &pair->best;
}

// Point and normal of the hit that a ray kept, 0 if there is none.
static inline int GetHit(const RayShape& ray, Vec3f& pos, Vec3f& normal)
{
    if (!ray.KeepsHit()) return 0;
    const CollisionPair* pair = ray.hit;
    switch (pair->kind) {
    case kPairRayMesh:
        pos = BestHit((const RayMeshPair*)pair)->pos;
        normal = BestHit((const RayMeshPair*)pair)->triangle->Normal();
        break;
    case kPairRayObb:
        pos = ((const RayObbPair*)pair)->pos;
        normal = ((const RayObbPair*)pair)->normal;
        break;
    case kPairRayAabb:
        pos = ((const RayAabbPair*)pair)->pos;
        normal = ((const RayAabbPair*)pair)->normal;
        break;
    default:
        return 0;
    }
    return 1;
}

static inline float NotPositive(float v) { if (v > 0.0f) v = -v; return v; }

// Moves one leaf: a mover in reach (0 if there is none) blows it up with a random spin, then it falls until it hits the ground.
extern "C" void LeafSystem__UpdateLeaf(LeafSystem* self, LeafMover* mover, float dt, LeafInstance* instance)
{
    Leaf* leaf = &instance->leaf;
    ZeroVec(leaf->push);
    ZeroVec(leaf->twist);
    float k;        // one variable for two things: nearness to the mover, then speed against the face of the leaf
    if (mover) {
        Vec3f d = Pos(*leaf) - mover->actor->pos;
        float distSq = LenSq(d);        // not used, but it changes the code
        float dist = d.Length();
        k = 1.0f - dist / mover->radius;
        float power = k * mover->power;
        Vec3f dir = d * (1.0f / dist);
        float ahead = Dot(mover->along, dir);
        if (k > 0.0f && power > 0.1f) {
            Vec3f v;
            if (leaf->motion.resting) {
                float x = Random__FloatSigned(), y = Random__FloatSigned(), z = Random__FloatSigned();
                v.Set(x, y, z);
                v *= leaf->type->mass * (mover->power * 0.4f + 0.6f);
                Leaf__AddSpin(leaf, &v);
            }
            float force = power * mover->strength;
            if (ahead > 0.0f) {
                // In front of the mover: away from it, and up the more it is straight ahead.
                SetY(dir, 0.0f);
                v = dir * ((1.0f - ahead) * 0.5f);
                v.y += ahead;
                SetPush(leaf, v * force);
                leaf->motion.resting = 0;
            } else if (dist < mover->nearRadius) {
                // Close behind it: towards it and up.
                v.x = -dir.x;
                v.y = -ahead;
                v.z = -dir.z;
                SetPush(leaf, v * force);
                leaf->motion.resting = 0;
            }
        }
    }
    if (!leaf->motion.resting) {
        CQueryLine query;
        Vec3f up;
        query.includeMask = kLayerWorld;
        query.GetRay().SetMode(kRayNearest);
        query.GetRay().start = leaf->motion.pos;
        up = Rot(*leaf).Up();
        const Vec3f& velocity = leaf->motion.velocity;
        k = NotPositive(Dot(velocity, up));
        Vec3f drag;
        drag = velocity * k * 0.33f;
        leaf->push += drag;
        leaf->motion.resting = 0;
        Leaf__Move(leaf, dt);
        query.GetRay().Dir() = leaf->motion.pos - query.GetRay().Start();
        gCollision->pool.Rewind();
        if (gCollision->Find(&query)) {
            Vec3f pos, normal;
            if (GetHit(query.GetRay(), pos, normal)) {
                Mtx44& matrix = instance->instance.mtx;
                Vec3f direction;
                direction = matrix.Fwd();
                Leaf__AlignToGround(normal, direction, matrix);
                float x = pos.x;
                float y = pos.y + leaf->type->height;
                float z = pos.z;
                matrix.m[3][0] = x;
                matrix.m[3][2] = z;
                matrix.m[3][1] = y;
                pos.y = y;
                Leaf__StopAtMatrix(leaf, 1);
            }
        }
    }
    instance->instance.UpdateBounds();
}

// Sets the axes of a matrix: y is up, z is the direction made square to it. The translation stays.
extern "C" void Leaf__AlignToGround(const Vec3f& up, const Vec3f& direction, Mtx44& matrix)
{
    Vec3f right = Cross(up, direction);
    NormFast(right);
    Vec3f forward = Cross(right, up);
    matrix.SetRows(right, up, forward);
}

// The colour of the ground is the material number of what the ray hit.
static inline U16 GetGroundColor(const RayShape* ray, const PooledListChunk* list)
{
    if (list && ray->KeepsHit()) {
        const CollisionPair* pair = ray->hit;
        switch (pair->kind) {
        case kPairRayMesh:
            return ((const RayMeshPair*)pair)->Best()->triangle->material;
        case kPairRayObb:
            if (IsType(RayHit::FindContact(list, *ray)->b, kClass_Static))
                return ((StaticBox*)(ObbShape*)((const RayObbPair*)pair)->box)->material;
            break;
        }
    }
    return kNoGroundColor;
}

// CQueryXZ whose destructor is called by hand: the two exits of Leaf__FindGround pass its address in different ways.
struct GroundQuery {
    U32 storage[sizeof(CQueryXZ) / sizeof(U32)];

    GroundQuery() { new ((void*)this) CQueryXZ; }
    CQueryXZ& Query() { return *(CQueryXZ*)(void*)this; }
    void Destroy(int flags) asm("CQueryXZ__dtor");
    GroundQuery* Self() { return this; }
};

// Height of the ground at (x, z), searched from y + above downwards, with its normal and its colour. Without ground it is y.
extern "C" float Leaf__FindGround(float x, float z, float y, float above, Vec3f* normal, U16* color)
{
    gCollision->pool.Rewind();
    GroundQuery query;
    query.Query().includeMask = kLayerTerrain;
    query.Query().Set(x, y + above, z);
    const RayShape* ray = &query.Query().ray;
    // Two variables: with one, both null tests share a compare.
    const PooledListChunk* found = gCollision->Find(&query.Query());
    const PooledListChunk* list = found;
    if (!found) {
        *normal = kUpVector;
        *color = kNoGroundColor;
        query.Destroy(2);
        return y;
    }
    GetHitNormal(*ray, *normal);
    *color = GetGroundColor(ray, list);
    float height = query.Query().end.Ref().y;
    query.Self()->Destroy(2);
    return height;
}
