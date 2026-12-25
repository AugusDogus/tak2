// Cloth that hangs from an instance (SecondaryModel): its render meshes, the simulation with its levels of detail, the
// normals of its vertices, and the collision of its triangles, edges and vertices with oriented boxes.
#include "game/functions.h"
#include "game/chain.h"
#include "game/gfx.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/texture.h"

#include "game/inline/render_effect.h"

// Bits of SoftBodyParams::controlFlags: what is done for a cloth at a level of detail. The original keeps them in
// constants, which the code loads from memory. One of the first three moves the vertices, simulation before rest pose
// before relaxation (4); the simulation reads the bits of the other two as gravity and wind.
extern "C" {
extern const U8 kClothNothing, kClothMoveMask, kClothSimulate, kClothRestPose, kClothRelax, kClothGravity, kClothWind, kClothCollide;
extern const U8 kClothPushAlong, kClothNormals, kClothDuplicates;
}

// Vertex buffer of a mesh with its constructor and destructor.
struct ClothBuffer : VertexBufferRef {
    ClothBuffer();
    ~ClothBuffer();
};

// Number of floats in each set of texture coordinates.
struct TexCoordSizes {
    S32 size[8];
};

// Gives a vertex of the cloth: its place in the rest pose, or where it is now.
typedef Vec3f* (SecondaryModel::*VertexGetter)(int);

extern "C" {
// The results and arguments of 16 bits that these have in the original, which the shared declarations do not give.
unsigned short IsTextureReplaced() asm("TextureMgr__IsReplaceOn");
}

static inline const Mtx44& BoneMatrix(Bone* bone) { return *Bone__GetWorldMatrix(bone); }

// The constructor: makes a vertex buffer and a model of strips for each mesh, then for each vertex of the cloth the list of
// the render vertices made from it. Without a MeshLOD the common one picks the level of detail.
SecondaryModel::SecondaryModel(ClothDef* d, Instance* o, MeshLOD* detail, const char* section)
{
    owner = o;
    def = d;
    buffers = new ClothBuffer[def->meshCount];
    strips = new ProcModel[def->meshCount];
    int total = 0;
    unsigned i, j, k;
    for (i = 0; i < def->meshCount; i++) {
        unsigned count = def->meshes[i].vertexCount;
        unsigned layers = def->meshes[i].material->count;
        total += count;
        TexCoordSizes sizes;
        for (j = 0; j < 8; j++) {
            sizes.size[j] = j < layers ? 2 : 0;
        }
        VertexBufferRef__Create(&buffers[i], count, 3, (U32*)sizes.size);
        VertexBufferRef__BeginWrite(&buffers[i]);
        for (j = 0; j < count; j++) {
            buffers[i].Color(j) = 0xFFFFFFFF;
            for (k = 0; k < layers; k++) {
                buffers[i].TexCoord(j, k) = def->meshes[i].texCoords[j * layers + k];
            }
        }
        VertexBufferRef__Flush(&buffers[i]);
        ProcModel__AllocateGeometry(&strips[i], 0);
        strips[i].SetTextures(def->textures, def->unk_24);
        for (j = 0; j < layers; j++) {
            Material* material = def->meshes[i].material;
            MaterialStage* stage = &material->stages[j];
            short texture = stage->texture;
            if (IsTextureReplaced()) {
                if ((S16)stage->texture == TextureMgr__GetReplaceFrom()) texture = TextureMgr__GetReplaceTo();
            }
            ProcModel__SetLayer(&strips[i], j, texture, stage->tevMode, stage->wrapS, stage->wrapT, stage->filter,
                stage->blendMode);
        }
        ProcModel__SetVertices(&strips[i], &buffers[i]);
        int start = 0;
        for (j = 0; j < def->meshes[i].stripCount; j++) {
            int end = def->meshes[i].stripEnds[j];
            ProcModel__AddStrip(&strips[i], &def->meshes[i].indices[start], end - start);
            start = end;
        }
    }

    refs = (ClothVertexRef*)operator new[](total * sizeof(ClothVertexRef));
    verts = new ClothVertex[def->vertCount];
    int used = 0;
    for (i = 0; i < def->vertCount; i++) {
        verts[i].refs = &refs[used];
        used += def->verts[i].front + def->verts[i].back;
        if ((def->verts[i].flags & kClothVertexFixed) && def->verts[i].bone != kClothNoBone && owner->skeleton)
            verts[i].bone = Skeleton__GetBoneById(owner->skeleton, def->verts[i].bone);
        else
            verts[i].bone = 0;
    }
    // Fills the lists, with refs as the write position: first the render vertices of the front, then those of the back.
    for (i = 0; i < def->meshCount; i++) {
        for (j = 0; j < def->meshes[i].vertexCount; j++) {
            int v = def->meshes[i].vertices[j];
            if (!(v & kClothBackVertex)) {
                verts[v].refs->buffer = &buffers[i];
                verts[v].refs->index = j;
                verts[v].refs++;
            }
        }
    }
    for (i = 0; i < def->meshCount; i++) {
        for (j = 0; j < def->meshes[i].vertexCount; j++) {
            int v = def->meshes[i].vertices[j];
            if (v & kClothBackVertex) {
                v &= kClothIndexMask;
                verts[v].refs->buffer = &buffers[i];
                verts[v].refs->index = j;
                verts[v].refs++;
            }
        }
    }
    for (i = 0; i < def->vertCount; i++) verts[i].refs -= def->verts[i].front + def->verts[i].back;

    if (def->edgeCount) edgeLengthSq = new F32[def->edgeCount];
    else edgeLengthSq = 0;
    if (def->triCount) triRadius = new F32[def->triCount];
    else triRadius = 0;
    if (def->linkCount) linkRadius = new F32[def->linkCount];
    else linkRadius = 0;
    flags = kSecondaryModelReset | kSecondaryModelStale;
    params = SoftBodyParams__Acquire(this, def->name, section);
    SecondaryModel__AddToBounds(this, &def->verts[0].pos, 0);
    for (i = 0; i < def->vertCount; i++) SecondaryModel__AddToBounds(this, &def->verts[i].pos, 1);
    if (detail) lod = detail;
    else lod = &gMeshLod;
}

SecondaryModel::~SecondaryModel()
{
    SoftBodyParams__Release(this);
    delete[] linkRadius;
    delete[] triRadius;
    delete[] edgeLengthSq;
    delete[] verts;
    delete[] refs;
    delete[] strips;
    delete[] (ClothBuffer*)buffers;
}

extern "C" {

// The next update shows the rest pose.
void SecondaryModel__Reset(SecondaryModel* self)
{
    self->flags |= kSecondaryModelReset;
}

// Update of a frame: moves the vertices as the level of detail says, then the normals and the duplicates. Returns whether
// it ran the full simulation with collisions.
int SecondaryModel__Update(SecondaryModel* self, float dt, int byDistance)
{
    unsigned i;
    for (i = 0; i < self->def->meshCount; i++) VertexBufferRef__BeginWrite(&self->buffers[i]);
    U8 control;
    if (self->flags & kSecondaryModelReset) {
        control = kClothRestPose | kClothNormals | kClothDuplicates;
    } else {
        control = self->params->controlFlags[MeshLOD__ComputeLevel(self->lod,
            &self->verts[self->def->lodVertex].refs->Pos(), byDistance)];
        if ((kClothMoveMask & control) && (self->flags & kSecondaryModelStale)) {
            control &= ~kClothSimulate;
            control |= kClothRestPose | kClothNormals;
        }
    }
    if (kClothMoveMask & control) {
        if (self->flags & kSecondaryModelStale) SecondaryModel__ComputeRestLengths(self);
        if (kClothSimulate & control) SecondaryModel__Simulate(self, dt, control);
        else if (kClothRestPose & control) SecondaryModel__SetRestPose(self);
        else SecondaryModel__Relax(self, dt);
        self->flags = 0;
    } else
        self->flags |= kSecondaryModelStale;
    if (kClothNormals & control) {
        for (i = 0; i < self->def->vertCount; i++) {
            SecondaryModel__ComputeVertexNormal(self, i, &self->verts[i].refs->Normal(), &SecondaryModel::CurPos);
        }
    }
    if (kClothDuplicates & control)
        for (i = 0; i < self->def->vertCount; i++) SecondaryModel__CopyToDuplicates(self, i);
    for (i = 0; i < self->def->meshCount; i++) VertexBufferRef__Flush(&self->buffers[i]);
    return (kClothSimulate & control) && (kClothCollide & control);
}

}

void SecondaryModel::Draw(Instance* inst, Mtx44* mtx, float distance)
{
    for (unsigned i = 0; i < def->meshCount; i++) strips[i].Draw(inst, mtx, &gViewMatrix, distance);
}

extern "C" {

// Puts every vertex at its rest place: through its bone if it has one, else through the matrix of the owner.
void SecondaryModel__SetRestPose(SecondaryModel* self)
{
    for (unsigned i = 0; i < self->def->vertCount; i++) {
        Vec3f& pos = self->verts[i].refs->Pos();
        if (self->verts[i].bone) {
            pos = self->def->Pos(i) * BoneMatrix(self->verts[i].bone) * self->owner->mtx;
        } else {
            pos = self->def->Pos(i) * self->owner->mtx;
            Vec3f& vel = self->verts[i].vel;
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = 0.0f;
        }
        SecondaryModel__AddToBounds(self, &pos, i ? 1 : 0);
    }
}

// Moves the vertices without a simulation step: those on bones and the fixed ones go to their rest place, the others are
// pulled towards it.
void SecondaryModel__Relax(SecondaryModel* self, float dt)
{
    float speed, scale;
    bool moves = !IsZero(dt, 1.0f);
    if (moves) {
        speed = self->params->globalDamping / dt;
        scale = 1.0f / (dt + self->params->decayTimeConstant);
    }
    for (unsigned i = 0; i < self->def->vertCount; i++) {
        Vec3f& pos = self->verts[i].refs->Pos();
        if (self->verts[i].bone) {
            pos = self->def->Pos(i) * BoneMatrix(self->verts[i].bone) * self->owner->mtx;
        } else if (self->def->verts[i].flags & kClothVertexFixed) {
            pos = self->def->Pos(i) * self->owner->mtx;
        } else if (moves) {
            self->verts[i].next = (pos * self->params->decayTimeConstant + self->def->Pos(i) * self->owner->mtx * dt) * scale;
            self->Vel(i) = (self->Next(i) - pos) * speed;
            pos = self->Next(i);
        }
        SecondaryModel__AddToBounds(self, &pos, i ? 1 : 0);
    }
}

// One step of the simulation: wind and gravity move the vertices, then the edges are brought back to their length and the
// vertices out of the colliders, several times over; the way of each vertex gives its new speed.
void SecondaryModel__Simulate(SecondaryModel* self, float dt, unsigned control)
{
    Vec3f wind;
    wind.Set(0.0f, 0.0f, 0.0f);
    float drag = 0.0f;
    float rate;
    unsigned i;
    bool moves = !IsZero(dt, 1.0f);
    if (moves) {
        rate = 1.0f / dt;
        if (kClothWind & control) {
            Vec3f p = self->verts[self->def->windVertex].refs->Pos();
            WindMgr__ApplyForces(&p, &wind, 0x20);
            self->verts[self->def->windVertex].refs->Pos() = p;
            wind *= rate;
            drag = self->params->dragCoefficient * (wind - self->Vel(self->def->windVertex)).Length();
        }
    }
    for (i = 0; i < self->def->vertCount; i++) {
        if (self->verts[i].bone) {
            self->verts[i].refs->Pos() = self->def->Pos(i) * BoneMatrix(self->verts[i].bone) * self->owner->mtx;
        } else if (self->def->verts[i].flags & kClothVertexFixed) {
            self->verts[i].refs->Pos() = self->def->Pos(i) * self->owner->mtx;
        } else {
            // `next` holds the acceleration, the new speed and the movement in turn.
            self->verts[i].next.Set(0.0f, 0.0f, 0.0f);
            if (kClothWind & control) self->Next(i) = (wind - self->verts[i].vel) * drag;
            if (kClothGravity & control) self->Next(i) += self->params->gravity;
            self->Next(i) = self->verts[i].vel + self->verts[i].next * dt;
            self->Next(i) *= dt;
            self->Next(i) += self->verts[i].refs->Pos();
        }
    }

    float lenSq;
    int steps = (int)(self->params->iterationRate * dt) + 1;
    Vec3f d;
    for (int step = 0; step < steps; step++) {
        for (i = 0; i < self->def->edgeCount; i++) {
            int a = self->def->edges[i].a;
            int b = self->def->edges[i].b;
            if (self->def->verts[a].flags & kClothVertexFixed) {
                d = self->Next(b) - self->verts[a].refs->Pos();
                lenSq = LenSq(d);
                d *= (lenSq - self->edgeLengthSq[i]) / (lenSq + self->edgeLengthSq[i]);
                self->Next(b) -= d;
            } else if (self->def->verts[b].flags & kClothVertexFixed) {
                d = self->verts[b].refs->Pos() - self->Next(a);
                lenSq = LenSq(d);
                d *= (lenSq - self->edgeLengthSq[i]) / (lenSq + self->edgeLengthSq[i]);
                self->Next(a) += d;
            } else {
                d = self->Next(b) - self->Next(a);
                lenSq = LenSq(d);
                d *= (lenSq - self->edgeLengthSq[i]) * 0.5f / (lenSq + self->edgeLengthSq[i]);
                self->Next(a) += d;
                self->Next(b) -= d;
            }
        }
        if (kClothCollide & control) {
            int alongDir = (kClothPushAlong & control) ? 1 : 0;
            if (self->colliders) {
                for (ObbShape* box = (ObbShape*)self->colliders->First(); box; box = (ObbShape*)self->colliders->Next()) {
                    for (i = 0; i < self->def->triCount; i++) SecondaryModel__CollideTriangle(self, box, i, alongDir);
                    for (i = 0; i < self->def->linkCount; i++) SecondaryModel__CollideEdge(self, box, i, alongDir);
                    for (i = 0; i < self->def->pointCount; i++) SecondaryModel__CollideVertex(self, box, i, alongDir);
                }
            }
        }
    }

    if (moves) {
        float speed = rate * self->params->globalDamping;
        for (i = 0; i < self->def->vertCount; i++) {
            Vec3f& pos = self->verts[i].refs->Pos();
            if (!(self->def->verts[i].flags & kClothVertexFixed)) {
                self->verts[i].vel = (self->verts[i].next - pos) * speed;
                pos = self->Next(i);
            }
            SecondaryModel__AddToBounds(self, &pos, i ? 1 : 0);
        }
    } else {
        SecondaryModel__AddToBounds(self, &self->verts[0].refs->Pos(), 0);
        for (i = 1; i < self->def->vertCount; i++) SecondaryModel__AddToBounds(self, &self->verts[i].refs->Pos(), 1);
    }
}

// Grows the bounds of the cloth by a point, or starts them at that point.
void SecondaryModel__AddToBounds(SecondaryModel* self, const Vec3f* p, int grow)
{
    if (grow) {
        self->box.lo = Min(self->box.lo, *p);
        self->box.hi = Max(self->box.hi, *p);
    } else {
        self->box.lo = *p;
        self->box.hi = *p;
    }
}

// Grows a box by the bounds of the cloth, or sets it to them.
void SecondaryModel__GetBounds(SecondaryModel* self, Vec3f* lo, Vec3f* hi, int grow)
{
    if (grow) {
        *lo = Min(*lo, self->box.lo);
        *hi = Max(*hi, self->box.hi);
    } else {
        *lo = self->box.lo;
        *hi = self->box.hi;
    }
}

}

void SecondaryModel::GetName(Instance* inst)
{
    strncpy(inst->info->name, def->name, sizeof(inst->info->name));
}

// Sets the box of the instance, and the sphere around it.
void SecondaryModel::UpdateBounds(Instance* inst)
{
    inst->center = (box.lo + box.hi) * 0.5f;
    inst->radius = (box.hi - inst->center).Length();
    inst->box = box;
}

void SecondaryModel::UpdateBoundsScaled(Instance* inst, float) { UpdateBounds(inst); }

void SecondaryModel::InitBounds(Instance* inst) { UpdateBounds(inst); }

extern "C" {

// Computes the lengths of the edges and the radii for the collision in the rest pose, in the scale of the owner.
void SecondaryModel__ComputeRestLengths(SecondaryModel* self)
{
    Mat33 mtx;
    mtx.Set(self->owner->mtx);
    unsigned i;
    for (i = 0; i < self->def->edgeCount; i++) {
        const ClothVertexDef& a = self->def->verts[self->def->edges[i].a];
        const ClothVertexDef& b = self->def->verts[self->def->edges[i].b];
        Vec3f d = (a.pos - b.pos) * mtx;
        self->edgeLengthSq[i] = LenSq(d);
    }
    for (i = 0; i < self->def->vertCount; i++) {
        if (self->def->verts[i].flags & kClothVertexRadius) {
            Vec3f n;
            if (SecondaryModel__ComputeVertexNormal(self, i, &n, &SecondaryModel::RestPos))
                self->verts[i].radius = (n * self->def->verts[i].radius * mtx).Length();
            else
                self->verts[i].radius = self->def->verts[i].radius;
        } else {
            self->verts[i].radius = 0.005f;
        }
    }
    for (i = 0; i < self->def->triCount; i++) {
        self->triRadius[i] = (self->verts[self->def->tris[i].a].radius + self->verts[self->def->tris[i].b].radius +
                              self->verts[self->def->tris[i].c].radius) * 0.33333334f;
    }
    for (i = 0; i < self->def->linkCount; i++) {
        self->linkRadius[i] = (self->verts[self->def->links[i].a].radius + self->verts[self->def->links[i].b].radius) * 0.5f;
    }
}

// The normal of a vertex, from the corners around it; 0 if it is on no triangle. Two triangles in a row are taken as one
// four-sided face, whose normal is the product of its diagonals.
int SecondaryModel__ComputeVertexNormal(SecondaryModel* self, int vertex, Vec3f* out, VertexGetter get)
{
    Vec3f* center = (self->*get)(vertex);
    int found = 0;
    Vec3f sum;
    ZeroVec(sum);
    unsigned start = vertex ? self->def->verts[vertex - 1].cornerEnd : 0;
    unsigned i;
    int waiting = 0;                    // corners that are not part of a face yet
    Vec3f* last[3];
    Vec3f a, b;
    for (i = start; i < self->def->verts[vertex].cornerEnd; i++) {
        last[i % 3] = (self->*get)(self->def->corners[i] & kClothIndexMask);
        if (waiting == 2) {
            a = *last[(i - 2) % 3] - *last[i % 3];
            b = *last[(i - 1) % 3] - *center;
            sum += Cross(a, b);
            found = 1;
            waiting = (self->def->corners[i] & kClothRunEnd) ? 0 : 1;
        } else if (self->def->corners[i] & kClothRunEnd) {
            if (i != start) {
                a = *last[(i - 1) % 3] - *center;
                b = *last[i % 3] - *center;
                sum += Cross(a, b);
                found = 1;
            }
            waiting = 0;
        } else
            waiting++;
    }
    // Without an end mark the corners go all the way round, back to the first one.
    switch (waiting) {
    case 1: {
        a = *last[(i - 1) % 3] - *center;
        b = *(self->*get)(self->def->corners[start] & kClothIndexMask) - *center;
        sum += Cross(a, b);
        found = 1;
        break;
    }
    case 2: {
        a = *last[(i - 2) % 3] - *(self->*get)(self->def->corners[start] & kClothIndexMask);
        b = *last[(i - 1) % 3] - *center;
        sum += Cross(a, b);
        found = 1;
    }
    }
    if (found) {
        *out = Unit(sum);
        return 1;
    }
    return 0;
}

// Copies the place and normal of a vertex to its other render vertices. Those of the back get the opposite normal and
// are set off by the radius of the vertex, which gives the cloth its thickness.
void SecondaryModel__CopyToDuplicates(SecondaryModel* self, int vertex)
{
    ClothVertexRef* first = self->verts[vertex].refs;
    Vec3f* pos = &first->Pos();
    Vec3f* normal = &first->Normal();
    ClothVertexRef* ref = first + 1;
    unsigned j;
    for (j = 1; j < self->def->verts[vertex].front; j++) {
        ref->Pos() = *pos;
        ref->Normal() = *normal;
        ref++;
    }
    if (self->def->verts[vertex].back) {
        float x = -normal->x, y = -normal->y, z = -normal->z;
        Vec3f n;
        n.x = x;
        n.y = y;
        n.z = z;
        Vec3f p = *pos;
        if (self->def->verts[vertex].flags & kClothVertexRadius) p += n * self->verts[vertex].radius;
        for (j = 0; j < self->def->verts[vertex].back; j++) {
            ref->Pos() = p;
            ref->Normal() = n;
            ref++;
        }
    }
}

}

// ---- Collision with an oriented box ----

static inline Vec3f Grow(Vec3f& v, float s) { v = v + s; return v; }
static inline void ToLocal(Vec3f& r, const ObbShape* box, const Vec3f& p) { r = *box->rot * (p - *box->pos); }
static inline void ToWorld(Vec3f& r, const ObbShape* box, const Vec3f& p) { r = p * *box->rot + *box->pos; }
// The corner of the box with these half extents that lies furthest along dir, in world space.
static inline void FarCorner(Vec3f& corner, const ObbShape* box, const Vec3f& half, const Vec3f& dir)
{
    Vec3f d = *box->rot * dir;
    corner = half;
    if (d.x < 0.0f) corner.x = -corner.x;
    if (d.y < 0.0f) corner.y = -corner.y;
    if (d.z < 0.0f) corner.z = -corner.z;
    ToWorld(corner, box, corner);
}

static inline void StoreCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    Vec3f t;
    SetCross(Self(t), a, b);
    r = t;
}
// How far the lowest of three coordinates is inside of the face at +half; 1 if all are outside.
static inline int DepthBelow(float a, float b, float c, float half, F32& depth)
{
    if (b < a) {
        if (c < b) { if (c >= half) return 1; depth = half - c; return 0; }
        if (b >= half) return 1;
        depth = half - b;
        return 0;
    }
    if (c < a) { if (c >= half) return 1; depth = half - c; return 0; }
    if (a >= half) return 1;
    depth = half - a;
    return 0;
}
// The same for the highest one and the face at -half.
static inline int DepthAbove(float a, float b, float c, float half, F32& depth)
{
    if (b > a) {
        if (c > b) { if (c <= -half) return 1; depth = half + c; return 0; }
        if (b <= -half) return 1;
        depth = half + b;
        return 0;
    }
    if (c > a) { if (c <= -half) return 1; depth = half + c; return 0; }
    if (a <= -half) return 1;
    depth = half + a;
    return 0;
}
// Overlap of the range a..b with -reach..reach from both sides; 1 if there is none.
static inline int DepthEdge(float b, float reach, float a, F32& high, F32& low)
{
    if (b < a) {
        high = reach - b;
        if (high <= 0.0f) return 1;
        low = a + reach;
        if (low <= 0.0f) return 1;
    } else {
        high = reach - a;
        if (high <= 0.0f) return 1;
        low = b + reach;
        if (low <= 0.0f) return 1;
    }
    return 0;
}
// Moves a vertex along constraintDir until it is level with the corner.
static inline void LiftTo(Vec3f& p, const Vec3f& corner, SecondaryModel* self)
{
    float d = Dot(self->params->constraintDir, (corner - p).Ref());
    if (d > 0.0f) p += self->params->constraintDir * d;
}
// Moves an edge (b, c) and the corner opposite (a) apart in the plane of two axes, each until it clears the box.
static inline void PushEdge(float& a1, float& a2, float& b1, float& b2, float& c1, float& c2,
                            float atEdge, float atCorner, float reach, float scale, float e1, float e2)
{
    if (atEdge < reach) {
        float t = (reach - atEdge) * scale;
        float u = t * e2;
        b1 -= u; c1 -= u;
        u = t * e1;
        b2 += u; c2 += u;
    }
    if (atCorner < reach) {
        float t = (reach - atCorner) * scale;
        float u = t * e2;
        a1 -= u;
        a2 += t * e1;
    }
}

// These work on the locals of SecondaryModel__CollideTriangle: `v0` to `v2` in one axis go to the outside of a face; edge `k`
// goes to the outside of an edge of the box that is parallel to `axis`.
#define PUSH_ABOVE(axis, face) { \
    p0 = v0.axis(); p1 = v1.axis(); p2 = v2.axis(); \
    float limit = face; \
    if (p0 < limit) p0 = limit; \
    if (p1 < limit) p1 = limit; \
    if (p2 < limit) p2 = limit; \
    v0.Set##axis(p0); v1.Set##axis(p1); v2.Set##axis(p2); }
#define PUSH_BELOW(axis, face) { \
    p0 = v0.axis(); p1 = v1.axis(); p2 = v2.axis(); \
    float limit = face; \
    if (p0 > limit) p0 = limit; \
    if (p1 > limit) p1 = limit; \
    if (p2 > limit) p2 = limit; \
    v0.Set##axis(p0); v1.Set##axis(p1); v2.Set##axis(p2); }
#define PUSH_EDGE(m1, m2, axis, sign) { \
    p0 = v[k]->m1(); p1 = v[k]->m2(); p2 = v[k + 1]->m1(); p3 = v[k + 1]->m2(); p4 = v[k + 2]->m1(); p5 = v[k + 2]->m2(); \
    PushEdge(p0, p1, p2, p3, p4, p5, sign atEdge[k].axis(), sign atCorner[k].axis(), reach[k].axis(), scale[k].axis(), \
             sign edge[k].m1(), sign edge[k].m2()); \
    v[k]->Set##m1(p0); v[k]->Set##m2(p1); v[k + 1]->Set##m1(p2); v[k + 1]->Set##m2(p3); v[k + 2]->Set##m1(p4); v[k + 2]->Set##m2(p5); }
#define TAKE_LEAST(factor) \
    k++; \
    t = depth[k] * depth[k] * factor; \
    if (t < least) { least = t; best = k; }

// Pushes a triangle of the cloth out of a box that is widened by the radius of the triangle. It overlaps the box if it
// does so along all 13 axes: the 3 of the box, the normal of the triangle and the products of its edges with the box
// axes. It goes out along constraintDir or along the axis of least depth.
extern "C" void SecondaryModel__CollideTriangle(SecondaryModel* self, ObbShape* box, int index, int alongDir)
{
    int i0 = self->def->tris[index].a, i1 = self->def->tris[index].b, i2 = self->def->tris[index].c;
    Vec3f v0, v1, v2;
    ToLocal(v0, box, self->Next(i0));
    ToLocal(v1, box, self->Next(i1));
    ToLocal(v2, box, self->Next(i2));
    Vec3f half = box->box.hi;
    Grow(half, self->triRadius[index]);
    F32 depth[25];                      // 0: two for each box axis, 6: the normal, 7: six for each edge
    if (DepthBelow(v0.X(), v1.X(), v2.X(), half.X(), depth[0])) return;
    if (DepthAbove(v0.X(), v1.X(), v2.X(), half.X(), depth[1])) return;
    if (DepthBelow(v0.Y(), v1.Y(), v2.Y(), half.Y(), depth[2])) return;
    if (DepthAbove(v0.Y(), v1.Y(), v2.Y(), half.Y(), depth[3])) return;
    if (DepthBelow(v0.Z(), v1.Z(), v2.Z(), half.Z(), depth[4])) return;
    if (DepthAbove(v0.Z(), v1.Z(), v2.Z(), half.Z(), depth[5])) return;
    Vec3f edge[3];
    edge[0] = v2 - v1;
    edge[1] = v0 - v2;
    Vec3f n;
    StoreCross(n, edge[0], edge[1]);
    float dist = Dot(v0, n);
    if (dist < 0.0f) { Negate(n); dist = -dist; }
    Vec3f absN = Abs(n);
    depth[6] = (half * absN).Sum() - dist;
    if (depth[6] <= 0.0f) return;
    Vec3f* v[5] = { &v0, &v1, &v2, &v0, &v1 };
    edge[2] = v1 - v0;
    Vec3f absEdge[3];
    int i;
    for (i = 0; i < 3; i++) absEdge[i] = Abs(edge[i]);
    Vec3f reach[3], atEdge[3], atCorner[3];
    int k = 7;
    for (i = 0; i < 3; i++) {
        reach[i].SetX(absEdge[i].Y() * half.Z() + absEdge[i].Z() * half.Y());
        atEdge[i].SetX(edge[i].Y() * v[i + 1]->Z() - edge[i].Z() * v[i + 1]->Y());
        atCorner[i].SetX(edge[i].Y() * v[i]->Z() - edge[i].Z() * v[i]->Y());
        if (DepthEdge(atCorner[i].X(), reach[i].X(), atEdge[i].X(), depth[k], depth[k + 1])) return;
        k += 2;
        reach[i].SetY(absEdge[i].Z() * half.X() + absEdge[i].X() * half.Z());
        atEdge[i].SetY(edge[i].Z() * v[i + 1]->X() - edge[i].X() * v[i + 1]->Z());
        atCorner[i].SetY(edge[i].Z() * v[i]->X() - edge[i].X() * v[i]->Z());
        if (DepthEdge(atCorner[i].Y(), reach[i].Y(), atEdge[i].Y(), depth[k], depth[k + 1])) return;
        k += 2;
        reach[i].SetZ(absEdge[i].X() * half.Y() + absEdge[i].Y() * half.X());
        atEdge[i].SetZ(edge[i].X() * v[i + 1]->Y() - edge[i].Y() * v[i + 1]->X());
        atCorner[i].SetZ(edge[i].X() * v[i]->Y() - edge[i].Y() * v[i]->X());
        if (DepthEdge(atCorner[i].Z(), reach[i].Z(), atEdge[i].Z(), depth[k], depth[k + 1])) return;
        k += 2;
    }

    if (alongDir) {
        Vec3f corner;
        FarCorner(corner, box, half, self->params->constraintDir);
        LiftTo(self->Next(i0), corner, self);
        LiftTo(self->Next(i1), corner, self);
        LiftTo(self->Next(i2), corner, self);
        return;
    }

    Vec3f sq;
    int best = 0;
    for (i = 1; i < 6; i++)
        if (depth[i] < depth[best]) best = i;
    float least = depth[best] * depth[best];
    float along = depth[6];
    depth[6] = along / Dot(n, n);
    along *= depth[6];
    if (along < least) { least = along; best = 6; }
    Vec3f scale[3];
    k = 6;
    for (i = 0; i < 3; i++) {
        sq = edge[i] * edge[i];
        scale[i].Set(1.0f / (sq.y + sq.z), 1.0f / (sq.x + sq.z), 1.0f / (sq.x + sq.y));
        float t;
        TAKE_LEAST(scale[i].X())
        TAKE_LEAST(scale[i].X())
        TAKE_LEAST(scale[i].Y())
        TAKE_LEAST(scale[i].Y())
        TAKE_LEAST(scale[i].Z())
        TAKE_LEAST(scale[i].Z())
    }
    float p0, p1, p2, p3, p4, p5;
    switch (best) {
    case 0: PUSH_ABOVE(X, half.X()) break;
    case 1: PUSH_BELOW(X, -half.X()) break;
    case 2: PUSH_ABOVE(Y, half.Y()) break;
    case 3: PUSH_BELOW(Y, -half.Y()) break;
    case 4: PUSH_ABOVE(Z, half.Z()) break;
    case 5: PUSH_BELOW(Z, -half.Z()) break;
    case 6:
        n *= depth[6];
        v0 += n;
        v1 += n;
        v2 += n;
        break;
    default:
        i = best - 7;
        k = i / 6;
        switch (i % 6) {
        case 0: PUSH_EDGE(Y, Z, X, ) break;
        case 1: PUSH_EDGE(Y, Z, X, -) break;
        case 2: PUSH_EDGE(Z, X, Y, ) break;
        case 3: PUSH_EDGE(Z, X, Y, -) break;
        case 4: PUSH_EDGE(X, Y, Z, ) break;
        default: PUSH_EDGE(X, Y, Z, -) break;
        }
    }
    ToWorld(self->Next(i0), box, v0);
    ToWorld(self->Next(i1), box, v1);
    ToWorld(self->Next(i2), box, v2);
}

// Moves both ends out through the face on the side of the middle of the edge.
static inline void PushThroughFace(float& a, float& b, float limit, float side)
{
    if (side >= 0.0f) {
        if (a < limit) a = limit;
        if (b < limit) b = limit;
    } else {
        limit = -limit;
        if (a > limit) a = limit;
        if (b > limit) b = limit;
    }
}
// Moves both ends across the edge (e1, e2) in the plane of two axes, away from the middle of the box.
static inline void PushAcross(float& a1, float& a2, float& b1, float& b2, float push, float e1, float e2, float side)
{
    float d1, d2;
    if (side >= 0.0f) {
        d1 = -push * e2;
        d2 = push * e1;
    } else {
        d2 = -push * e1;
        d1 = push * e2;
    }
    a1 += d1;
    b1 += d1;
    a2 += d2;
    b2 += d2;
}

// Pushes an edge of the cloth out of a box that is widened by the radius of the edge: along constraintDir, or along the
// axis of least depth of the 3 box axes and the products of the edge with them.
extern "C" void SecondaryModel__CollideEdge(SecondaryModel* self, ObbShape* box, int index, int alongDir)
{
    int i0 = self->def->links[index].a;
    int i1 = self->def->links[index].b;
    Vec3f p0, p1;
    ToLocal(p0, box, self->Next(i0));
    ToLocal(p1, box, self->Next(i1));
    Vec3f mid((p0.x + p1.x) * 0.5f, (Y(p0) + p1.y) * 0.5f, (Z(p0) + p1.z) * 0.5f);
    Vec3f e = p1 - mid;
    Vec3f half = box->box.hi;
    Grow(half, self->linkRadius[index]);
    F32 depth[6];
    Vec3f absE = Abs(e);
    Vec3f absMid = Abs(mid);
    Vec3f n;
    depth[0] = half.x + absE.x - absMid.x;
    if (depth[0] < 0.0f) return;
    depth[1] = half.y + absE.y - absMid.y;
    if (depth[1] < 0.0f) return;
    depth[2] = half.z + absE.z - absMid.z;
    if (depth[2] < 0.0f) return;
    n.x = mid.z * e.y - mid.y * e.z;
    float absX = Abs(n.x);
    depth[3] = half.y * absE.z + half.z * absE.y - absX;
    if (depth[3] < 0.0f) return;
    n.y = mid.x * e.z - mid.z * e.x;
    depth[4] = half.x * absE.z + half.z * absE.x - Abs(n.y);
    if (depth[4] < 0.0f) return;
    n.z = mid.y * e.x - mid.x * e.y;
    depth[5] = half.x * absE.y + half.y * absE.x - Abs(n.z);
    if (depth[5] < 0.0f) return;
    if (alongDir) {
        Vec3f corner;
        FarCorner(corner, box, half, self->params->constraintDir);
        LiftTo(self->Next(i0), corner, self);
        LiftTo(self->Next(i1), corner, self);
    } else {
        F32 push[3];
        int best;
        if (depth[0] < depth[1])
            best = depth[0] < depth[2] ? 0 : 2;
        else
            best = depth[1] < depth[2] ? 1 : 2;
        float least = depth[best] * depth[best];
        push[0] = depth[3] / (e.y * e.y + e.z * e.z);
        float t = depth[3] * push[0];
        if (t < least) { least = t; best = 3; }
        push[1] = depth[4] / (e.x * e.x + e.z * e.z);
        t = depth[4] * push[1];
        if (t < least) { least = t; best = 4; }
        push[2] = depth[5] / (e.x * e.x + e.y * e.y);
        t = depth[5] * push[2];
        if (t < least) { least = t; best = 5; }
        float a0, b0, a1, b1;
        switch (best) {
        case 0:
            a0 = p0.x; b0 = p1.x;
            PushThroughFace(a0, b0, half.x, mid.x);
            p0.x = a0; p1.x = b0;
            break;
        case 1:
            a0 = Y(p0); b0 = p1.y;
            PushThroughFace(a0, b0, half.y, mid.y);
            SetY(p0, a0); p1.y = b0;
            break;
        case 2:
            a0 = Z(p0); b0 = p1.z;
            PushThroughFace(a0, b0, half.z, mid.z);
            SetZ(p0, a0); p1.z = b0;
            break;
        case 3: {
            a0 = Y(p0); b0 = Z(p0); a1 = p1.y; b1 = p1.z;
            float q = push[0], e1 = e.y, e2 = e.z;
            PushAcross(a0, b0, a1, b1, q, e1, e2, n.x);
            SetY(p0, a0); SetZ(p0, b0); p1.y = a1; p1.z = b1;
            break;
        }
        case 4: {
            a0 = Z(p0); b0 = p0.x; a1 = p1.z; b1 = p1.x;
            float q = push[1], e1 = e.z, e2 = e.x;
            PushAcross(a0, b0, a1, b1, q, e1, e2, n.y);
            SetZ(p0, a0); p0.x = b0; p1.z = a1; p1.x = b1;
            break;
        }
        default: {
            a0 = p0.x; b0 = Y(p0); a1 = p1.x; b1 = p1.y;
            float q = push[2], e1 = e.x, e2 = e.y;
            PushAcross(a0, b0, a1, b1, q, e1, e2, n.z);
            p0.x = a0; SetY(p0, b0); p1.x = a1; p1.y = b1;
            break;
        }
        }
        ToWorld(self->Next(i0), box, p0);
        ToWorld(self->Next(i1), box, p1);
    }
}

extern "C" {

// Pushes a vertex of the cloth out of a box that is widened by the radius of the vertex: along constraintDir, or through
// the nearest face.
void SecondaryModel__CollideVertex(SecondaryModel* self, ObbShape* box, int index, int alongDir)
{
    int vertex = self->def->points[index];
    Vec3f p;
    ToLocal(p, box, self->Next(vertex));
    Vec3f half = box->box.hi;
    Grow(half, self->verts[vertex].radius);
    if (p.x <= -half.x || p.x >= half.x || Z(p) <= -half.z || Z(p) >= half.z || Y(p) <= -half.y || Y(p) >= half.y) return;
    if (alongDir) {
        Vec3f corner;
        FarCorner(corner, box, half, self->params->constraintDir);
        LiftTo(self->Next(vertex), corner, self);
    } else {
        F32 depth[6];
        depth[0] = p.x + half.x;
        depth[1] = Y(p) + half.y;
        depth[2] = Z(p) + half.z;
        depth[3] = half.x - p.x;
        depth[4] = half.y - Y(p);
        depth[5] = half.z - Z(p);
        int best = 0;
        for (int i = 1; i < 6; i++)
            if (depth[i] < depth[best]) best = i;
        switch (best) {
        case 0: p.x = -half.x; break;
        case 1: SetY(p, -half.y); break;
        case 2: SetZ(p, -half.z); break;
        case 3: p.x = half.x; break;
        case 4: SetY(p, half.y); break;
        default: SetZ(p, half.z); break;
        }
        ToWorld(self->Next(vertex), box, p);
    }
}

// Gives all render vertices this colour.
void SecondaryModel__SetColor(SecondaryModel* self, U32 color)
{
    for (unsigned i = 0; i < self->def->meshCount; i++) {
        unsigned count = self->def->meshes[i].vertexCount;
        VertexBufferRef__BeginWrite(&self->buffers[i]);
        for (unsigned j = 0; j < count; j++) self->buffers[i].Color(j) = color;
        VertexBufferRef__Flush(&self->buffers[i]);
    }
}

// Debug drawing: vertices on bones in magenta, other fixed ones in red, and what collides: triangles in white, edges in
// green, vertices in blue.
void SecondaryModel__DebugDraw(SecondaryModel* self)
{
    unsigned i;
    for (i = 0; i < self->def->vertCount; i++) {
        if (self->verts[i].bone) {
            DebugDraw__Sphere_801BDB9C(self->verts[i].refs->Pos(), 4, 0.025f);
        } else if (self->def->verts[i].flags & kClothVertexFixed) {
            DebugDraw__Sphere_801BDB9C(self->verts[i].refs->Pos(), 0, 0.025f);
        }
    }
    for (i = 0; i < self->def->triCount; i++) {
        DebugDraw__Triangle(self->verts[self->def->tris[i].a].next, self->verts[self->def->tris[i].b].next,
                    self->verts[self->def->tris[i].c].next, 6, 0.025f, 0.5f);
    }
    for (i = 0; i < self->def->linkCount; i++) {
        DebugDraw__Line_801BDA74(self->verts[self->def->links[i].a].next, self->verts[self->def->links[i].b].next, 1);
    }
    for (i = 0; i < self->def->pointCount; i++) {
        DebugDraw__Sphere_801BDB9C(self->verts[self->def->points[i]].next, 2, 0.025f);
    }
}

}

// Writes a cloth to a file. The linker of the original dropped the function but kept its strings; the code is a guess.
extern "C" {
void* fopen(const char* name, const char* mode);
int fprintf(void* file, const char* format, ...);

void SecondaryModel__Dropped1(SecondaryModel* self)
{
    void* file = fopen("mesh.dat", "w");
    if (!file) return;
    const ClothDef* def = self->def;
    int i, j, k;
    fprintf(file, "%s: %d nodes in %d sub-meshes.\n", def->name, def->vertCount, def->meshCount);
    fprintf(file, "   Position Node: %d, Drag Node: %d\n", def->lodVertex, def->windVertex);
    fprintf(file, "\nNodes (%d)\n", def->vertCount);
    const U16* corner = def->corners;
    for (i = 0; i < def->vertCount; i++) {
        const ClothVertexDef& vert = def->verts[i];
        fprintf(file, "   Node: %d\n", i);
        if (vert.flags & kClothVertexFixed) {
            if (vert.bone == kClothNoBone) fprintf(file, "      Attached to Model\n");
            else fprintf(file, "      Attached to Bone (%d)\n", vert.bone);
        } else {
            fprintf(file, "      Not Attached\n");
        }
        fprintf(file, "      Loc: [%f, %f, %f]\n", vert.pos.x, vert.pos.y, vert.pos.z);
        fprintf(file, "      Front Side Vertices: %d, Back Side Vertices: %d\n", vert.front, vert.back);
        fprintf(file, "      Thickness %s (%f)\n", vert.radius != vert.pos.x ? "ON" : "OFF", vert.radius);
        fprintf(file, "      Neighbors (%d)\n", vert.cornerEnd);
        for (j = 0; corner < def->corners + vert.cornerEnd; j++, corner++) {
            fprintf(file, "         Neighbor %d: Node %d%s\n", j, *corner & kClothIndexMask, *corner & kClothRunEnd ? "(End Neighbor)" : "");
        }
    }
    for (i = 0; i < def->meshCount; i++) {
        const ClothMesh& mesh = def->meshes[i];
        int layers = 0;
        fprintf(file, "\nSub-Mesh: %d\n", i);
        if (mesh.material) {
            layers = mesh.material->count;
            fprintf(file, "   Texture Context layers (%d)\n", layers);
            for (j = 0; j < layers; j++) fprintf(file, "      Layer %d: %s\n", j, def->name);
        } else {
            fprintf(file, "   NULL Texture Context\n");
        }
        fprintf(file, "   Vertices (%d)\n", mesh.vertexCount);
        for (j = 0; j < mesh.vertexCount; j++) {
            int vertex = mesh.vertices[j];
            fprintf(file, "      Vertex %d: Node %d (%s)\n", j, vertex & kClothIndexMask, vertex & kClothBackVertex ? "back" : "front");
            for (k = 0; k < layers; k++) {
                const Vec2f& coord = mesh.texCoords[j * layers + k];
                fprintf(file, "         Layer %d Texture Coordinate: [%f %f]\n", k, coord.x, coord.y);
            }
        }
        fprintf(file, "   Tri-Strips (%d)\n", mesh.stripCount);
        int index = 0;
        for (j = 0; j < mesh.stripCount; j++) {
            int end = mesh.stripEnds[j];
            fprintf(file, "      Tri-Strip %d: %d Points\n", j, end - index);
            for (k = 0; index < end; k++, index++) fprintf(file, "         Point %d: Vertex %d\n", k, mesh.indices[index]);
        }
    }
    fprintf(file, "\nConstraints (%d)\n", def->edgeCount);
    for (i = 0; i < def->edgeCount; i++) fprintf(file, "   Constraint %d: [%d %d]\n", i, def->edges[i].a, def->edges[i].b);
    fprintf(file, "\nCollision Faces (%d)\n", def->triCount);
    for (i = 0; i < def->triCount; i++) fprintf(file, "   Face %d: [%d %d %d]\n", i, def->tris[i].a, def->tris[i].b, def->tris[i].c);
    fprintf(file, "\nCollision Edges (%d)\n", def->linkCount);
    for (i = 0; i < def->linkCount; i++) fprintf(file, "   Edge %d: [%d %d]\n", i, def->links[i].a, def->links[i].b);
    fprintf(file, "\nCollision Points (%d)\n", def->pointCount);
    for (i = 0; i < def->pointCount; i++) fprintf(file, "   Point %d: %d\n", i, def->points[i]);
    fclose(file);
}
}

// Defined behind the functions, which read them from memory.
const U8 kClothNothing = 0;
const U8 kClothMoveMask = 0x07;
const U8 kClothSimulate = 0x01;
const U8 kClothRestPose = 0x02;
const U8 kClothRelax = 0x04;
const U8 kClothGravity = 0x02;
const U8 kClothWind = 0x04;
const U8 kClothCollide = 0x08;
const U8 kClothPushAlong = 0x10;    // out of a box along SoftBodyParams::constraintDir, else the shortest way
const U8 kClothNormals = 0x20;      // computes the normals
const U8 kClothDuplicates = 0x40;   // copies the vertices to the other render vertices at the same place

// No code uses it.
extern "C" { extern const S32 lbl_80407104; }
const S32 lbl_80407104 = -1;
