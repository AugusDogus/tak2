// WaterPoolSurface: the quadtree that gives finer cells around the floaters, the update for one frame and the height of
// the lasting swells.
#include "game/functions.h"
#include "game/water.h"
#include "game/water_waves.h"

// Results of WaterPoolSurface__GetOrCreateChildNode and WaterPoolSurface__RefineRect that are not the index of a node. The larger one wins.
enum {
    kNode_None = 0xFF,
    kNode_LastIndex = 0x100,        // larger results are failures
    kNode_PoolFull = 0x101,
    kNode_TooDeep = 0x102
};

// WaterPoolNode::quad: bit 0 east (high x), bit 1 south (high z)
enum { kQuad_NorthWest, kQuad_NorthEast, kQuad_SouthWest, kQuad_SouthEast };

// WaterPoolSwell::kind
enum { kSwell_Segment = 0, kSwell_Arc = 1 };

extern "C" {
// Constant here, a variable in math/geom.h: the code of this file needs it so.
}

extern "C" {
// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
// Prints a node and its children.
void WaterPoolSurface__Dropped1(WaterPoolSurface* self, int node, char* indent, const char* name)
{
    DebugPrintf("%s%s\n", indent, name);
    WaterPoolNode* n = &self->nodes[node];
    *--indent = ' ';
    if (n->kids[kQuad_NorthWest] != kNode_None) WaterPoolSurface__Dropped1(self, n->kids[kQuad_NorthWest], indent, "CellUL");
    if (n->kids[kQuad_NorthEast] != kNode_None) WaterPoolSurface__Dropped1(self, n->kids[kQuad_NorthEast], indent, "CellUR");
    if (n->kids[kQuad_SouthWest] != kNode_None) WaterPoolSurface__Dropped1(self, n->kids[kQuad_SouthWest], indent, "CellLL");
    if (n->kids[kQuad_SouthEast] != kNode_None) WaterPoolSurface__Dropped1(self, n->kids[kQuad_SouthEast], indent, "CellLR");
}

// Child `quad` of a node, created if it is missing. The two outer neighbours of a new child are children of the node's
// neighbours; they are created too, and if one of them fails the new child is given back.
int WaterPoolSurface__GetOrCreateChildNode(WaterPoolSurface* self, int node, int quad)
{
    if (node == kNode_None) return kNode_None;
    WaterPoolNode* n = &self->nodes[node];
    if (n->kids[quad] != kNode_None) return n->kids[quad];
    if (self->nodeCount == self->nodeCapacity) return kNode_PoolFull;
    if (n->depth + 1 > self->maxDepth) return kNode_TooDeep;
    U8 index = self->nodeCount++;
    WaterPoolNode* child = self->nextNode++;
    n->kids[quad] = index;
    child->parent = node;
    child->quad = quad;
    child->kids[0] = kNode_None;
    child->kids[1] = kNode_None;
    child->kids[2] = kNode_None;
    child->kids[3] = kNode_None;
    child->depth = n->depth + 1;
    int nodeQuad = n->quad;
    int south = node, west = node, east = node, north = node;
    switch (quad) {
    case kQuad_NorthEast:
        north = WaterPoolSurface__GetOrCreateChildNode(self, n->north, nodeQuad ^ 2);
        east = WaterPoolSurface__GetOrCreateChildNode(self, n->east, nodeQuad ^ 1);
        break;
    case kQuad_SouthEast:
        south = WaterPoolSurface__GetOrCreateChildNode(self, n->south, nodeQuad ^ 2);
        east = WaterPoolSurface__GetOrCreateChildNode(self, n->east, nodeQuad ^ 1);
        break;
    case kQuad_NorthWest:
        north = WaterPoolSurface__GetOrCreateChildNode(self, n->north, nodeQuad ^ 2);
        west = WaterPoolSurface__GetOrCreateChildNode(self, n->west, nodeQuad ^ 1);
        break;
    case kQuad_SouthWest:
        south = WaterPoolSurface__GetOrCreateChildNode(self, n->south, nodeQuad ^ 2);
        west = WaterPoolSurface__GetOrCreateChildNode(self, n->west, nodeQuad ^ 1);
        break;
    }
    if (north > kNode_LastIndex || east > kNode_LastIndex || west > kNode_LastIndex || south > kNode_LastIndex) {
        self->nextNode--;
        self->nodeCount--;
        n->kids[quad] = kNode_None;
        return Max(Max(north, south), Max(west, east));
    }
    child->north = north;
    child->east = east;
    child->south = south;
    child->west = west;
    return index;
}

// Creates all nodes below `node` down to depth + 1.
void WaterPoolSurface__BuildSubtree(WaterPoolSurface* self, int depth, int node)
{
    WaterPoolNode* n = self->nodes + node;
    if (n->depth > depth) return;
    int child = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_NorthWest);
    if (child != kNode_None) WaterPoolSurface__BuildSubtree(self, depth, child);
    child = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_NorthEast);
    if (child != kNode_None) WaterPoolSurface__BuildSubtree(self, depth, child);
    child = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_SouthWest);
    if (child != kNode_None) WaterPoolSurface__BuildSubtree(self, depth, child);
    child = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_SouthEast);
    if (child != kNode_None) WaterPoolSurface__BuildSubtree(self, depth, child);
}

// Creates the children that a rectangle overlaps, `depth` more levels down. half is half the size of the node.
// Returns the first failure, else kNode_None.
int WaterPoolSurface__RefineRect(WaterPoolSurface* self, int node, float centerX, float centerZ, float half, int depth, float minX, float minZ,
                float maxX, float maxZ)
{
    float west = centerX - half, east = centerX + half;
    float north = centerZ - half, south = centerZ + half;
    bool inNorth = minZ < centerZ && maxZ > north;
    bool inSouth = minZ < south && maxZ > centerZ;
    bool inWest = minX < centerX && maxX > west;
    bool inEast = minX < east && maxX > centerX;
    float quarter = half * 0.5f;
    if (inNorth) {
        if (inWest) {
            int r = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_NorthWest);
            if (r <= kNode_None && depth > 0)
                r = WaterPoolSurface__RefineRect(self, r, centerX - quarter, centerZ - quarter, quarter, depth - 1, minX, minZ, maxX, maxZ);
            if (r > kNode_LastIndex) return r;
        }
        if (inEast) {
            int r = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_NorthEast);
            if (r <= kNode_None && depth > 0)
                r = WaterPoolSurface__RefineRect(self, r, centerX + quarter, centerZ - quarter, quarter, depth - 1, minX, minZ, maxX, maxZ);
            if (r > kNode_LastIndex) return r;
        }
    }
    if (inSouth) {
        if (inWest) {
            int r = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_SouthWest);
            if (r <= kNode_None && depth > 0)
                r = WaterPoolSurface__RefineRect(self, r, centerX - quarter, centerZ + quarter, quarter, depth - 1, minX, minZ, maxX, maxZ);
            if (r > kNode_LastIndex) return r;
        }
        if (inEast) {
            int r = WaterPoolSurface__GetOrCreateChildNode(self, node, kQuad_SouthEast);
            if (r <= kNode_None && depth > 0)
                r = WaterPoolSurface__RefineRect(self, r, centerX + quarter, centerZ + quarter, quarter, depth - 1, minX, minZ, maxX, maxZ);
            if (r > kNode_LastIndex) return r;
        }
    }
    return kNode_None;
}
}

// Creates the nodes in the square with half size `radius` around a point, `depth` levels below the first.
static inline int Refine(WaterPoolSurface* self, int depth, const Vec3f& pos, float radius)
{
    float halfX = radius * self->invSizeX;
    float halfZ = radius * self->invSizeZ;
    return WaterPoolSurface__RefineRect(self, 0, 0.5f, 0.5f, 0.5f, depth, pos.x - halfX, pos.z - halfZ, pos.x + halfX, pos.z + halfZ);
}

extern "C" {
// Refines the tree around the floaters of the pool, the last one first. The rings of a floater shrink from its maxRadius to
// its minRadius, each one a level deeper. Stops when there are no more nodes.
void WaterPoolSurface__RefineAroundFloaters(WaterPoolSurface* self)
{
    int count = self->pool->floaters.r->count;
    if (count == 0) return;
    for (int i = count - 1; i >= 0; i--) {
        WaterPoolFloater* floater = self->pool->floaters.At(i);
        if (floater->rings == 0) continue;
        float radius = floater->maxRadius;
        float step = 0.0f;
        if (floater->rings > 1) step = (radius - floater->minRadius) / (float)(floater->rings - 1);
        Vec3f pos = floater->GetPos();
        pos = self->toLocal.Transform(pos);
        for (int ring = 0; ring < floater->rings; ring++) {
            if (Refine(self, ring, pos, radius) > kNode_LastIndex) return;
            radius -= step;
        }
    }
}

// Starts the tree again: the root, the levels that are always there and the cells around the floaters.
void WaterPoolSurface__BuildTree(WaterPoolSurface* self)
{
    self->nodeCount = 1;
    self->nextNode = self->nodes + 1;
    self->nodes->kids[0] = kNode_None;
    self->nodes->kids[1] = kNode_None;
    self->nodes->kids[2] = kNode_None;
    self->nodes->kids[3] = kNode_None;
    self->nodes->parent = kNode_None;
    self->nodes->quad = 0;
    self->nodes->north = kNode_None;
    self->nodes->south = kNode_None;
    self->nodes->west = kNode_None;
    self->nodes->east = kNode_None;
    self->nodes->depth = 0;
    if (self->minDepth) WaterPoolSurface__BuildSubtree(self, self->minDepth, 0);
    WaterPoolSurface__RefineAroundFloaters(self);
}
}

// Mtx44::Transform into d. The copy that it returns is never used, but it is in the code.
static inline Vec3f TransformTo(Vec3f& d, const Vec3f& v, const Mtx44& mtx)
{
    d.Set(v.x * mtx.m[0][0] + v.y * mtx.m[1][0] + v.z * mtx.m[2][0] + mtx.m[3][0],
          v.x * mtx.m[0][1] + v.y * mtx.m[1][1] + v.z * mtx.m[2][1] + mtx.m[3][1],
          v.x * mtx.m[0][2] + v.y * mtx.m[1][2] + v.z * mtx.m[2][2] + mtx.m[3][2]);
    return d;
}

// Moves the surface by one frame, if the pools do not stand still: the place of the camera, the bounds (1 above and below
// the water level), the physics and the opacity of the layers. view is the view matrix.
extern "C" void WaterPoolSurface__Update(WaterPoolSurface* self, float dt, Mtx44* view)
{
    if (gSplashes->flags & 1) return;
    Vec3f viewPos;
    viewPos = view->Pos();
    Vec3f camera = view->Unrotate(viewPos);
    Negate(camera);
    Vec3f origin;       // not used
    origin = self->instance->mtx.Pos();
    TransformTo(self->eye, camera, self->toLocal);
    Vec3f& eye = self->eye;
    eye.x *= self->sizeX;
    eye.z *= self->sizeZ;
    self->time += dt;
    self->GetBox()->lo.y = self->pool->level - 1.0f;
    self->GetBox()->hi.y = self->pool->level + 1.0f;
    self->InitBounds(self->instance);
    if (self->usePhysics) WaterPoolSurface__StepPhysics(self, dt);
    WaterPoolLayer* layer = self->layers;
    for (int i = 0; i < self->layerCount; i++, layer++) layer->Step(dt);
}

static inline Vec3f Assign(Vec3f& d, const Vec3f& v) { d.Set(v.x, v.y, v.z); return d; }
static inline Vec3f Copy(const Vec3f& v) { return Vec3f(v.x, v.y, v.z); }

extern "C" {
// Horizontal distance of (x, 0, z) from the segment of a swell. The nearest point is searched in three dimensions.
float WaterPoolSurface__DistToSwellSegment(WaterPoolSurface* self, WaterPoolSwell* swell, float x, float z)
{
    Vec3f p(x, 0.0f, z);
    Vec3f toPoint, dir, a, b, nearest;
    Assign(a, swell->a);
    Assign(b, *(Vec3f*)swell->b);
    dir = b - a;
    toPoint = p - a;
    float length = dir.Length();
    NormFast(dir);
    float t = Dot(dir, toPoint);
    if (t < 0.0f) nearest = a;
    else if (t > length) nearest = b;
    else nearest = a + dir * t;
    return LenXZ(p - nearest);
}

// Horizontal distance of (x, 0, z) from the arc of a swell, whose angles go from +x to +z. Beyond the ends of the arc it
// measures from (sin, 0, cos) of the nearer angle, without the centre and the radius.
float WaterPoolSurface__DistToSwellArc(WaterPoolSurface* self, WaterPoolSwell* swell, float x, float z)
{
    Vec3f nearest;
    Vec3f p(x, 0.0f, z);
    Vec3f dir = p - Copy(swell->a);
    NormFast(dir);
    nearest = Copy(swell->a) + dir * swell->b[0];
    Vec3f axisZ(0.0f, 0.0f, 1.0f);
    Vec3f axisX(1.0f, 0.0f, 0.0f);
    float angle = ACos(Dot(axisX, dir));
    if (Dot(axisZ, dir) < 0.0f) angle = kTwoPi - angle;
    if (angle < swell->b[1]) angle += kTwoPi;
    if (angle > swell->b[2]) {
        float pastEnd = angle - swell->b[2];
        float pastStart = angle - swell->b[1] - kTwoPi;
        angle = swell->b[1];
        if (pastEnd > pastStart) angle = swell->b[2];
        nearest.Set(sinf(angle), 0.0f, cosf(angle));
    }
    return LenXZ(p - nearest);
}

// Height that the swells add at (x, z): the mean of those in reach, each falls off as a sine. A swell of another kind would
// use the distance of the one before.
float WaterPoolSurface__GetSwellHeight(WaterPoolSurface* self, float x, float z)
{
    float sum = 0.0f;
    int hits = 0;
    float d;
    for (int i = 0; i < self->swells.Count(); i++) {
        WaterPoolSwell* swell = &self->swells[i];
        switch (swell->kind) {
        case kSwell_Segment: d = WaterPoolSurface__DistToSwellSegment(self, swell, x, z); break;
        case kSwell_Arc: d = WaterPoolSurface__DistToSwellArc(self, swell, x, z); break;
        }
        if (d < swell->radius) {
            hits++;
            d = (swell->radius - d) / swell->radius;
            d *= kHalfPi;
            sum += sinf(d) * swell->amp;
        }
    }
    if (!hits) return 0.0f;
    return sum / (float)hits;
}
}
