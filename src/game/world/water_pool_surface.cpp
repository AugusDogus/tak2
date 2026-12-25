// Surface of a water pool: sampling of its quadtree of heights, normals, texture coordinates, triangle strips and drawing.
#include "game/functions.h"
#include "game/water.h"

// Directions in the plane: index of WaterPoolPatch::mid and midNormal and second index of WaterPoolNode::around. The opposite direction is
// direction ^ 1. The quarters of a node are numbered with bit 0 for east and bit 1 for south.
enum { kWest = 0, kEast = 1, kNorth = 2, kSouth = 3 };

enum { kNoNode = 0xFF };

// Bit of the quarter number that changes in each direction.
static const U8 kWaterQuarterFlip[4] = { 1, 1, 2, 2 };

// Triangle strips of a quarter by the number of split neighbours. The middle is vertex 2, the corners are 0, 1, 3 and 4.
static const struct QuarterStrips {
    U16 noneA[4], noneB[4];
    U16 oneA[5], oneB[4];
    U16 oppositeA[5], oppositeB[5];         // two on opposite edges
    U16 adjacentA[5], adjacentB[5];         // two on adjacent edges
    U16 threeA[5], threeB[4], threeC[4];
    U16 fourA[5], fourB[5], fourC[4];
} kStrips = {
    { 0, 2, 3, 4 }, { 0, 1, 2, 4 },
    { 1, 0, 2, 5, 3 }, { 1, 2, 4, 3 },
    { 4, 3, 2, 5, 0 }, { 0, 1, 2, 6, 4 },
    { 6, 0, 2, 5, 3 }, { 6, 1, 2, 4, 3 },
    { 1, 4, 2, 7, 3 }, { 1, 2, 6, 0 }, { 3, 2, 5, 0 },
    { 3, 8, 2, 4, 7 }, { 7, 1, 2, 6, 0 }, { 0, 2, 5, 3 }
};

static Mtx44 gWaterSurfaceToView;               // from the space of the surface that is drawn to the view

// Passed to TextureMgr__CaptureScreenTexture, which does not use it. Nothing uses the other three.
static F32 kWaterScreenScale = 0.5f;
static F32 kWaterScreenUnused1 = 0.0f;
static F32 kWaterScreenUnused2 = 0.0f;
static F32 kWaterScreenUnused3 = 0.0f;

static inline float ClampLoose(float v, float lo, float hi)
{
    float r;
    if (!(v >= lo)) r = lo;
    else if (!(v <= hi)) r = hi;
    else r = v;
    return r;
}
static inline Vec4f Project(const Vec3f& v, const Mtx44& mtx)
{
    Vec4f r;
    r.x = v.x * mtx.m[0][0] + v.y * mtx.m[1][0] + v.z * mtx.m[2][0] + mtx.m[3][0];
    r.y = v.x * mtx.m[0][1] + v.y * mtx.m[1][1] + v.z * mtx.m[2][1] + mtx.m[3][1];
    r.z = v.x * mtx.m[0][2] + v.y * mtx.m[1][2] + v.z * mtx.m[2][2] + mtx.m[3][2];
    r.w = v.x * mtx.m[0][3] + v.y * mtx.m[1][3] + v.z * mtx.m[2][3] + mtx.m[3][3];
    return r;
}
static inline Vec4f operator*(const Vec4f& v, const Mtx44& mtx)
{
    return Vec4f(v.x * mtx.m[0][0] + v.y * mtx.m[1][0] + v.z * mtx.m[2][0] + v.w * mtx.m[3][0],
                 v.x * mtx.m[0][1] + v.y * mtx.m[1][1] + v.z * mtx.m[2][1] + v.w * mtx.m[3][1],
                 v.x * mtx.m[0][2] + v.y * mtx.m[1][2] + v.z * mtx.m[2][2] + v.w * mtx.m[3][2],
                 v.x * mtx.m[0][3] + v.y * mtx.m[1][3] + v.z * mtx.m[2][3] + v.w * mtx.m[3][3]);
}
static inline int Pick(int c, int a, int b) { if (!c) return b; return a; }
static inline int HasLight(const WaterPoolSurface* self) { return self->lightTexture; }
static inline void SetTexCoordXZ(WaterVertices& vertices, int i, const Vec3f& v)
{
    float x = v.x, z = v.z;
    vertices.TexCoord(i).Set(x, z);
}
static inline WaterPoolNode& NodeOf(WaterPoolSurface* self, int index) { return self->nodes[index]; }
static inline int AroundOf(const WaterPoolNode* node, int quarter, int direction) { return node->around[quarter][direction]; }
static inline int KidOf(const WaterPoolNode* node, int quarter) { return node->kids[quarter]; }
static inline WaterPoolPatch* PatchOf(WaterPoolSurface* self, int index) { return &self->patches[index]; }
static inline int Opposite(int direction) { return direction ^ 1; }

extern "C" {
// Finds for `quarter` of a node the four nodes that split the quarters next to it. A neighbour of a node is the parent of the
// node of the same size on that side.
void WaterPoolSurface__LinkQuarter(WaterPoolSurface* self, U8 index, WaterPoolNode* node, U8 quarter)
{
    U8 i;
    U8 owner[4] = { kNoNode, kNoNode, kNoNode, kNoNode };   // the node that has the quarter in each direction
    U8 beyond[4] = { kNoNode, kNoNode, kNoNode, kNoNode };  // its parent, if it is another node
    switch (quarter) {
    case 0:
        owner[kWest] = kNoNode;
        owner[kNorth] = kNoNode;
        owner[kSouth] = owner[kEast] = index;
        beyond[kNorth] = node->north;
        beyond[kWest] = node->west;
        break;
    case 1:
        owner[kEast] = kNoNode;
        owner[kNorth] = kNoNode;
        owner[kSouth] = owner[kWest] = index;
        beyond[kNorth] = node->north;
        beyond[kEast] = node->east;
        break;
    case 2:
        owner[kWest] = kNoNode;
        owner[kSouth] = kNoNode;
        owner[kNorth] = owner[kEast] = index;
        beyond[kSouth] = node->south;
        beyond[kWest] = node->west;
        break;
    case 3:
        owner[kEast] = kNoNode;
        owner[kSouth] = kNoNode;
        owner[kNorth] = owner[kWest] = index;
        beyond[kSouth] = node->south;
        beyond[kEast] = node->east;
        break;
    }
    for (i = 0; i <= 3; i++) {
        if (beyond[i] != kNoNode) owner[i] = NodeOf(self, beyond[i]).kids[node->quad ^ kWaterQuarterFlip[i]];
    }
    node->aroundCount[quarter] = 0;
    for (i = 0; i <= 3; i++) {
        if (owner[i] != kNoNode) {
            node->around[quarter][i] = NodeOf(self, owner[i]).kids[kWaterQuarterFlip[i] ^ quarter];
            if (node->around[quarter][i] != kNoNode) node->aroundCount[quarter]++;
        } else {
            node->around[quarter][i] = kNoNode;
        }
    }
}

// Texture coordinate of the highlight of a layer: from the angle between the mirrored light and the direction to the camera.
void WaterPoolSurface__SetSpecularTexCoord(WaterPoolSurface* self, int layer, int vertex, Vec3f* pos, Vec3f* normal, Vec3f* toEye)
{
    Vec3f mirrored = *normal * (2.0f * Dot(*normal, self->layers[layer].light)) - self->layers[layer].light;
    float cosine = Dot(mirrored, *toEye);
    Vec3f across = Cross(mirrored, *toEye);
    float unused = Dot(across, *normal);    // computed, but not used
    float shine = 2.0f * (cosine * cosine - 0.75f);
    float u = Clamp(shine, 0.0f, 1.0f);
    self->layerVertices[layer].TexCoord(vertex).Set(u, u);
}

// Texture coordinate of an environment map: the mirrored direction to the camera.
void WaterPoolSurface__SetReflectionTexCoord(WaterPoolSurface* self, int layer, int vertex, Vec3f* normal, Vec3f* toEye)
{
    Vec3f mirrored = Reflect(*normal, *toEye);
    SetTexCoordXZ(self->layerVertices[layer], vertex, mirrored);
}

// Writes one vertex into the vertex buffers of all layers, of the ripples and of the light.
void WaterPoolSurface__SetVertex(WaterPoolSurface* self, int vertex, Vec3f* pos, Vec3f* normal)
{
    int rippleCount = self->pool->ripples.r->count;
    int i;
    for (i = 0; i < self->layerCount; i++) self->layerVertices[i].SetPos(vertex, *pos);
    for (i = 0; i < rippleCount; i++) {
        self->rippleVertices[i].SetPos(vertex, *pos);
        self->rippleVertices[i].TexCoord(vertex).Set(pos->x + self->cellX, pos->z + self->cellZ);
        self->rippleVertices[i].Color(vertex) = self->pool->ripples.At(i)->color;
    }
    Vec3f poolNormal = *normal;
    Vec3f& n = poolNormal;
    n.x *= self->invSizeX;
    n.z *= self->invSizeZ;
    NormFast(poolNormal);
    Vec3f poolPos = *pos;
    poolPos.x *= self->sizeX;
    poolPos.z *= self->sizeZ;
    PORT_TEMP(Vec3f, toEye)(self->eye - poolPos);
    NormFast(toEye);
    if (HasLight(self)) {
        self->lightVertices.SetPos(vertex, *pos);
        self->lightVertices.SetColor(vertex, 0xFFFFFFFF);
        self->lightVertices.TexCoord(vertex).Set(pos->z, pos->x);
    }
    for (int i = 0; i < self->layerCount; i++) {
        PORT_TEMP0(Vec3f, bent);
        PORT_TEMP0(Vec3f, point);   // kWaterPoolLayer_FadeHeight reads its y, which not every type of map sets
        bent = poolNormal * Mat33(self->layers[i].normalAdj);
        NormFast(bent);
        switch (self->layers[i].mapType) {
        case kPoolMap_Screen: {
            const Mtx44& view = gWaterSurfaceToView;
            const Mtx44& projection = *MatrixStack__GetTop(kMatrixStack_Projection);
            point = *pos;
            point.x += bent.x;
            point.z += bent.z;
            Vec4f uv;
            uv = Project(point, view);
            uv = uv * projection;
            uv.w = 1.0f / uv.w;
            uv *= uv.w;
            uv.x = uv.x * 0.5f + 0.5f;
            uv.y = uv.y * 0.5f + 0.5f;
            uv.x = ClampLoose(uv.x, 0.0f, 1.0f);
            uv.y = ClampLoose(uv.y, 0.0f, 1.0f);
            self->layerVertices[i].TexCoord(vertex).Set(uv.x, uv.y);
            break;
        }
        case kPoolMap_Planar:
            point = *pos * Mat33(self->layers[i].vertexAdj);
            self->layerVertices[i].TexCoord(vertex).Set(point.x + bent.x, point.z + bent.z);
            break;
        case kPoolMap_Specular:
            WaterPoolSurface__SetSpecularTexCoord(self, i, vertex, &point, &bent, &toEye);
            break;
        case kPoolMap_Reflection:
            WaterPoolSurface__SetReflectionTexCoord(self, i, vertex, &bent, &toEye);
            break;
        case kPoolMap_PlanarTurned:
            point = *pos * Mat33(self->layers[i].vertexAdj);
            self->layerVertices[i].TexCoord(vertex).Set(point.z + bent.z, point.x + bent.x);
            break;
        }
        unsigned flags = self->layers[i].flags;
        float alpha = 255.0f;
        if ((flags & kWaterPoolLayer_FadeHeight) == kWaterPoolLayer_FadeHeight)
            alpha *= point.y;
        else if (flags & kWaterPoolLayer_FadeMap)
            alpha = (unsigned)Bilinear__SampleByteGrid(&self->fadeMap, pos->x, pos->z);
        else if (flags & kWaterPoolLayer_FadeMapInverse)
            alpha -= Bilinear__SampleByteGrid(&self->fadeMap, pos->x, pos->z);
        alpha *= self->layers[i].opacity;
        alpha = ClampLoose(alpha, 0.0f, 255.0f);
        self->layerVertices[i].SetColor(vertex, ((int)alpha << 24) | 0xFFFFFF);
    }
}

// Writes the five vertices that every quarter has: its middle and its corners. `quad` is the place of the node in its parent.
void WaterPoolSurface__WriteQuarterCorners(WaterPoolSurface* self, int start, int base, int index, WaterPoolNode* node, int quarter, int quad)
{
    // Vertex numbers by the direction that the strips start with and the quarter
    static const S32 centerVertex[4][4] = { { 4, 3, 1, 0 }, { 1, 4, 0, 3 }, { 0, 1, 3, 4 }, { 3, 0, 4, 1 } };    // centre of the node
    static const S32 cornerVertex[4][4] = { { 0, 1, 3, 4 }, { 3, 0, 4, 1 }, { 4, 3, 1, 0 }, { 1, 4, 0, 3 } };    // corner of the node
    static const S32 midZVertex[4][4] = { { 1, 0, 4, 3 }, { 0, 3, 1, 4 }, { 3, 4, 0, 1 }, { 4, 1, 3, 0 } };      // middle of its north or south edge
    static const S32 midXVertex[4][4] = { { 3, 4, 0, 1 }, { 4, 1, 3, 0 }, { 1, 0, 4, 3 }, { 0, 3, 1, 4 } };      // middle of its west or east edge
    int sideX = Pick(quarter & 1, kEast, kWest);
    int sideZ = Pick(quarter & 2, kSouth, kNorth);
    WaterPoolSurface__SetVertex(self, base + 2, &self->patches[index].center[quarter], &self->patches[index].centerNormal[quarter]);
    WaterPoolSurface__SetVertex(self, base + midZVertex[start][quarter], &self->patches[index].mid[sideZ], &self->patches[index].midNormal[sideZ]);
    WaterPoolSurface__SetVertex(self, base + midXVertex[start][quarter], &self->patches[index].mid[sideX], &self->patches[index].midNormal[sideX]);

    // The corner of the node belongs to the first parent of which it is not the same corner.
    WaterPoolNode* n = node;
    while (n->quad == quarter && n->parent != kNoNode) n = &self->nodes[n->parent];
    Vec3f* pos;
    Vec3f* normal;
    if (n->parent == kNoNode) {
        pos = &self->corners[quarter];
        normal = &self->cornerNormals[quarter];
    } else if ((n->quad & 2) == (quarter & 2)) {
        pos = &self->patches[n->parent].mid[sideZ];
        normal = &self->patches[n->parent].midNormal[sideZ];
    } else if ((n->quad & 1) == (quarter & 1)) {
        pos = &self->patches[n->parent].mid[sideX];
        normal = &self->patches[n->parent].midNormal[sideX];
    } else {
        n = &self->nodes[n->parent];
        if (n->parent == kNoNode) {
            pos = &self->corners[4];
            normal = &self->cornerNormals[4];
        } else {
            pos = &self->patches[n->parent].center[n->quad];
            normal = &self->patches[n->parent].centerNormal[n->quad];
        }
    }
    WaterPoolSurface__SetVertex(self, base + cornerVertex[start][quarter], pos, normal);
    if (node->parent == kNoNode) {
        pos = &self->corners[4];
        normal = &self->cornerNormals[4];
    } else {
        pos = &self->patches[node->parent].center[quad];
        normal = &self->patches[node->parent].centerNormal[quad];
    }
    WaterPoolSurface__SetVertex(self, base + centerVertex[start][quarter], pos, normal);
}

// Vertices of a quarter that is not split: the five of WaterPoolSurface__WriteQuarterCorners, then one on each edge behind which the neighbour is split.
#define CORNERS(start) WaterPoolSurface__WriteQuarterCorners(self, start, base, index, node, quarter, node->quad)
#define EDGE(vertex, direction)                                                                         \
    WaterPoolSurface__SetVertex(self, base + (vertex), &self->patches[node->around[quarter][direction]].mid[(direction) ^ 1], \
                &self->patches[node->around[quarter][direction]].midNormal[(direction) ^ 1])

// Writes the vertices of a quarter from number `base` on and returns how many. *shape is the set of strips for WaterPoolSurface__AddQuarterStrips.
int WaterPoolSurface__WriteQuarter(WaterPoolSurface* self, int index, WaterPoolNode* node, int quarter, int base, U8* shape)
{
    int count = 5;
    switch (node->aroundCount[quarter]) {
    case 0:
        CORNERS(0);
        *shape = 0;
        break;
    case 1:
        *shape = 1;
        if (node->around[quarter][kNorth] != kNoNode) {
            CORNERS(1);
            count = 6;
            EDGE(5, kNorth);
        } else if (node->around[quarter][kSouth] != kNoNode) {
            CORNERS(3);
            count = 6;
            EDGE(5, kSouth);
        } else if (node->around[quarter][kEast] != kNoNode) {
            CORNERS(2);
            count = 6;
            EDGE(5, kEast);
        } else {
            CORNERS(0);
            count = 6;
            EDGE(5, kWest);
        }
        break;
    case 2:
        *shape = 3;
        if (node->around[quarter][kNorth] != kNoNode) {
            if (node->around[quarter][kSouth] != kNoNode) {
                *shape = 2;
                CORNERS(1);
                count = 7;
                EDGE(5, kNorth);
                EDGE(6, kSouth);
            } else if (node->around[quarter][kWest] != kNoNode) {
                CORNERS(0);
                count = 7;
                EDGE(5, kWest);
                EDGE(6, kNorth);
            } else {
                CORNERS(1);
                count = 7;
                EDGE(5, kNorth);
                EDGE(6, kEast);
            }
        } else if (node->around[quarter][kWest] != kNoNode) {
            if (node->around[quarter][kEast] != kNoNode) {
                *shape = 2;
                CORNERS(0);
                count = 7;
                EDGE(5, kWest);
                EDGE(6, kEast);
            } else {
                CORNERS(3);
                count = 7;
                EDGE(5, kSouth);
                EDGE(6, kWest);
            }
        } else {
            CORNERS(2);
            count = 7;
            EDGE(5, kEast);
            EDGE(6, kSouth);
        }
        break;
    case 3:
        if (node->around[quarter][kNorth] == kNoNode) {
            CORNERS(3);
            count = 8;
            EDGE(5, kSouth);
            EDGE(6, kWest);
            EDGE(7, kEast);
        } else if (node->around[quarter][kSouth] == kNoNode) {
            CORNERS(1);
            count = 8;
            EDGE(5, kNorth);
            EDGE(6, kEast);
            EDGE(7, kWest);
        } else if (node->around[quarter][kEast] == kNoNode) {
            CORNERS(0);
            count = 8;
            EDGE(5, kWest);
            EDGE(6, kNorth);
            EDGE(7, kSouth);
        } else {
            CORNERS(2);
            count = 8;
            EDGE(5, kEast);
            EDGE(6, kSouth);
            EDGE(7, kNorth);
        }
        *shape = 4;
        break;
    case 4:
        CORNERS(0);
        count = 9;
        EDGE(5, kWest);
        EDGE(6, kNorth);
        EDGE(7, kEast);
        EDGE(8, kSouth);
        *shape = 5;
        break;
    }
    return count;
}

// Adds the normals of the four triangles around the middle of a quarter to its middle and its corners. A triangle whose edge
// has a split neighbour behind it counts as two.
void WaterPoolSurface__AddQuarterNormals(WaterPoolSurface* self, U8 index, WaterPoolNode* node, U8 quarter)
{
    static const S32 edgeCorners[4][2] = { { 0, 2 }, { 3, 1 }, { 1, 0 }, { 2, 3 } };     // the two corners of a quarter at the edge in each direction
    int sideX = kEast;
    if ((quarter & 1) != 1) sideX = kWest;
    int sideZ = kSouth;
    if ((quarter & 2) != 2) sideZ = kNorth;

    // The corner and the centre of the node, as in WaterPoolSurface__WriteQuarterCorners
    WaterPoolNode* n = node;
    while (n->quad == quarter && n->parent != kNoNode) n = &self->nodes[n->parent];
    Vec3f* corner;
    Vec3f* cornerNormal;
    if (n->parent == kNoNode) {
        corner = &self->corners[quarter];
        cornerNormal = &self->cornerNormals[quarter];
    } else if ((n->quad & 2) == (quarter & 2)) {
        corner = &self->patches[n->parent].mid[sideZ];
        cornerNormal = &self->patches[n->parent].midNormal[sideZ];
    } else if ((n->quad & 1) == (quarter & 1)) {
        corner = &self->patches[n->parent].mid[sideX];
        cornerNormal = &self->patches[n->parent].midNormal[sideX];
    } else {
        WaterPoolNode* parent = &self->nodes[n->parent];
        if (parent->parent == kNoNode) {
            corner = &self->corners[4];
            cornerNormal = &self->cornerNormals[4];
        } else {
            corner = &self->patches[parent->parent].center[parent->quad];
            cornerNormal = &self->patches[parent->parent].centerNormal[parent->quad];
        }
    }
    Vec3f* center;
    Vec3f* centerNormal;
    if (node->parent == kNoNode) {
        center = &self->corners[4];
        centerNormal = &self->cornerNormals[4];
    } else {
        center = &self->patches[node->parent].center[node->quad];
        centerNormal = &self->patches[node->parent].centerNormal[node->quad];
    }

    WaterPoolPatch* patch = &self->patches[index];
    Vec3f toCorner[4];
    toCorner[(U8)(quarter ^ 1)] = patch->mid[sideZ] - patch->center[quarter];
    toCorner[(U8)(quarter ^ 2)] = patch->mid[sideX] - patch->center[quarter];
    toCorner[(U8)(quarter ^ 3)] = *center - patch->center[quarter];
    toCorner[quarter] = *corner - patch->center[quarter];
    NormFast(toCorner[0]);
    NormFast(toCorner[1]);
    NormFast(toCorner[2]);
    NormFast(toCorner[3]);
    Vec3f* normals[4];
    normals[(U8)(quarter ^ 1)] = &patch->midNormal[sideZ];
    normals[(U8)(quarter ^ 2)] = &patch->midNormal[sideX];
    normals[(U8)(quarter ^ 3)] = centerNormal;
    normals[quarter] = cornerNormal;
    for (int j = 0; j <= 3; j++) {
        Vec3f normal;
        if (node->around[quarter][j] != kNoNode) {
            for (int i = 0; i < 2; i++) {
                Vec3f toEdge = self->patches[node->around[quarter][j]].mid[j ^ 1] - patch->center[quarter];
                int k = edgeCorners[j][i];
                normal = Cross(toCorner[k], toEdge);
                normal *= 0.125f;
                *normals[k] += normal;
                patch->centerNormal[quarter] += normal;
            }
        } else {
            normal = Cross(toCorner[edgeCorners[j][0]], toCorner[edgeCorners[j][1]]);
            patch->centerNormal[quarter] += normal * 0.25f;
            normal *= 0.125f;
            *normals[edgeCorners[j][0]] += normal;
            *normals[edgeCorners[j][1]] += normal;
        }
    }
}

// Adds a triangle strip whose indices count from vertex `base`.
void WaterPoolSurface__AddStrip(WaterPoolSurface* self, ProcModel* model, const U16* strip, int n, int base)
{
    U16 indices[12];
    for (int i = 0; i < n; i++) indices[i] = *strip++ + base;
    ProcModel__AddStrip(model, indices, (U16)n);
}

// Adds the strips of a quarter; `shape` comes from WaterPoolSurface__WriteQuarter.
void WaterPoolSurface__AddQuarterStrips(WaterPoolSurface* self, int shape, ProcModel* model, int base)
{
    switch (shape) {
    case 0:
        WaterPoolSurface__AddStrip(self, model, kStrips.noneA, 4, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.noneB, 4, base);
        break;
    case 1:
        WaterPoolSurface__AddStrip(self, model, kStrips.oneA, 5, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.oneB, 4, base);
        break;
    case 2:
        WaterPoolSurface__AddStrip(self, model, kStrips.oppositeA, 5, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.oppositeB, 5, base);
        break;
    case 3:
        WaterPoolSurface__AddStrip(self, model, kStrips.adjacentA, 5, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.adjacentB, 5, base);
        break;
    case 4:
        WaterPoolSurface__AddStrip(self, model, kStrips.threeA, 5, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.threeB, 4, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.threeC, 4, base);
        break;
    case 5:
        WaterPoolSurface__AddStrip(self, model, kStrips.fourA, 5, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.fourB, 5, base);
        WaterPoolSurface__AddStrip(self, model, kStrips.fourC, 4, base);
        break;
    }
}

// Writes vertices and strips of a node and all nodes below it. `size` is only passed on, halved.
void WaterPoolSurface__BuildNode(WaterPoolSurface* self, float size, int index)
{
    static const F32 quarterX[4] = { -1.0f, 1.0f, -1.0f, 1.0f };      // not used here
    static const F32 quarterZ[4] = { -1.0f, -1.0f, 1.0f, 1.0f };
    static S32 vertexCount;             // vertices written so far
    int rippleCount = self->pool->ripples.r->count;
    float half = size * 0.5f;
    WaterPoolNode* node = &self->nodes[index];
    if (index == 0) vertexCount = 0;
    for (U8 i = 0; i <= 3; i++) {
        int kid = node->kids[i];
        if (kid != kNoNode) {
            WaterPoolSurface__BuildNode(self, half, kid);
        } else {
            U8 shape;
            int added = WaterPoolSurface__WriteQuarter(self, (U8)index, node, i, vertexCount, &shape);
            int j;
            for (j = 0; j < self->layerCount; j++) WaterPoolSurface__AddQuarterStrips(self, shape, &self->layerModels[j], vertexCount);
            for (j = 0; j < rippleCount; j++) WaterPoolSurface__AddQuarterStrips(self, shape, &self->rippleModels[j], vertexCount);
            if (HasLight(self)) WaterPoolSurface__AddQuarterStrips(self, shape, &self->lightModel, vertexCount);
            vertexCount += added;
        }
    }
}

// Samples the heights of a node with its centre at (x, z) and of all nodes below it, clears their normals and finds their neighbours.
void WaterPoolSurface__SampleNode(WaterPoolSurface* self, U8 index, float x, float z, float half)
{
    static const F32 quarterX[4] = { -1.0f, 1.0f, -1.0f, 1.0f };      // centre of each quarter, in halves of its size
    static const F32 quarterZ[4] = { -1.0f, -1.0f, 1.0f, 1.0f };
    WaterPoolPatch* patch = &self->patches[index];
    patch->mid[kNorth].Set(x, WaterPoolSurface__GetHeight(self, x, z - half), z - half);
    patch->mid[kSouth].Set(x, WaterPoolSurface__GetHeight(self, x, z + half), z + half);
    patch->mid[kWest].Set(x - half, WaterPoolSurface__GetHeight(self, x - half, z), z);
    patch->mid[kEast].Set(x + half, WaterPoolSurface__GetHeight(self, x + half, z), z);
    patch->midNormal[kNorth].Set(0.0f, 0.0f, 0.0f);
    patch->midNormal[kSouth].Set(0.0f, 0.0f, 0.0f);
    patch->midNormal[kWest].Set(0.0f, 0.0f, 0.0f);
    patch->midNormal[kEast].Set(0.0f, 0.0f, 0.0f);
    half *= 0.5f;
    WaterPoolNode* node = &self->nodes[index];
    for (int i = 0; i <= 3; i++) {
        float centerX = half * quarterX[i] + x;
        float centerZ = half * quarterZ[i] + z;
        patch->center[i].Set(centerX, WaterPoolSurface__GetHeight(self, centerX, centerZ), centerZ);
        patch->centerNormal[i].x = 0.0f;
        patch->centerNormal[i].y = 0.0f;
        patch->centerNormal[i].z = 0.0f;
        if (node->kids[i] != kNoNode) WaterPoolSurface__SampleNode(self, node->kids[i], centerX, centerZ, half);
        WaterPoolSurface__LinkQuarter(self, index, node, i);
    }
}

// Computes the normals of a node and of all nodes below it.
void WaterPoolSurface__ComputeNormals(WaterPoolSurface* self, int index)
{
    WaterPoolNode* node = &self->nodes[index];
    for (int i = 0; i < 4; i++) {
        U8 kid = node->kids[i];
        if (kid != kNoNode)
            WaterPoolSurface__ComputeNormals(self, kid);
        else
            WaterPoolSurface__AddQuarterNormals(self, index, node, i);
    }
}

// Nodes of the same size next to each other have their own normals in the middle of the common edge: both get the sum.
void WaterPoolSurface__JoinNormals(WaterPoolSurface* self, int index)
{
    WaterPoolNode* node = &self->nodes[index];
    for (int i = 0; i < 4; i++) {
        if (node->kids[i] != kNoNode) {
            WaterPoolSurface__JoinNormals(self, node->kids[i]);
            for (int j = 0; j < 4; j++) {
                int neighbour = AroundOf(node, i, j);
                if (neighbour != kNoNode) {
                    WaterPoolPatch* other = PatchOf(self, neighbour);
                    WaterPoolPatch* patch = PatchOf(self, KidOf(node, i));
                    patch->midNormal[j] += other->midNormal[Opposite(j)];
                    other->midNormal[Opposite(j)] = patch->midNormal[j];
                }
            }
        }
    }
}

// Samples the heights of the whole surface and computes the normals.
void WaterPoolSurface__SampleHeights(WaterPoolSurface* self)
{
    self->corners[0].Set(0.0f, WaterPoolSurface__GetHeight(self, 0.0f, 0.0f), 0.0f);
    self->corners[1].Set(1.0f, WaterPoolSurface__GetHeight(self, 1.0f, 0.0f), 0.0f);
    self->corners[2].Set(0.0f, WaterPoolSurface__GetHeight(self, 0.0f, 1.0f), 1.0f);
    self->corners[3].Set(1.0f, WaterPoolSurface__GetHeight(self, 1.0f, 1.0f), 1.0f);
    self->corners[4].Set(0.5f, WaterPoolSurface__GetHeight(self, 0.5f, 0.5f), 0.5f);
    self->cornerNormals[0].Zero();
    self->cornerNormals[1].Zero();
    self->cornerNormals[2].Zero();
    self->cornerNormals[3].Zero();
    self->cornerNormals[4].Zero();
    WaterPoolSurface__SampleNode(self, 0, 0.5f, 0.5f, 0.5f);
    WaterPoolSurface__ComputeNormals(self, 0);
    WaterPoolSurface__JoinNormals(self, 0);
}

// Removes the strips of the last frame from all models and sets the textures of the ripples.
void WaterPoolSurface__ResetModels(WaterPoolSurface* self, int rippleCount)
{
    int i;
    for (i = 0; i < self->layerCount; i++) ProcModel__ClearStrips(&self->layerModels[i]);
    if (HasLight(self)) ProcModel__ClearStrips(&self->lightModel);
    for (i = 0; i < rippleCount; i++) {
        WaterRipple* ripple = self->pool->ripples.At(i);
        ProcModel__ClearStrips(&self->rippleModels[i]);
        ProcModel__SetLayer(&self->rippleModels[i], 0, (S16)ripple->texture, 3, 0, 0, 1, (U8)ripple->blendMode);
    }
}
}

void WaterPoolSurface::Draw(Instance* inst, Mtx44* mtx, float distance)
{
    gWaterSurfaceToView = *mtx * gViewMatrix;
    if ((S32)gSplashes->flags <= 1) WaterPoolSurface__DrawVisible(this, inst, mtx, distance);
}

extern "C" {
// Builds the mesh of the surface for the current heights and draws the layers, the ripples and the light, one over the other.
void WaterPoolSurface__DrawLayers(WaterPoolSurface* self, Instance* inst, Mtx44* mtx)
{
    short screen = 0;
    WaterPoolSurface__BuildTree(self);
    WaterPoolSurface__SampleHeights(self);
    PORT_TEMP0(Mtx44, texMtx[8]);
    for (int i = 0; i < self->layerCount; i++) {
        texMtx[i].SetScale(self->layers[i].uWrap, self->layers[i].vWrap, 1.0f);
        float u = fmodf(self->time * self->layers[i].uFlowRate, 1.0f);
        float v = fmodf(self->time * self->layers[i].vFlowRate, 1.0f);
        {
            PORT_TEMP0(Mtx44, flow);
            flow.SetTranslate(u, v, 0.0f);
            texMtx[i].Mul(texMtx[i], flow.Ref());
        }
        if (self->layers[i].mapType == kPoolMap_Screen) {
            if (screen == 0) screen = TextureMgr__CaptureScreenTexture(0, 0, kWaterScreenScale);
            ProcModel__SetLayer(&self->layerModels[i], 0, screen, (U8)self->layers[i].tevMode, 1, 1, (U8)self->layers[i].filter,
                        (U8)self->layers[i].blendMode);
        }
    }
    int i;
    int rippleCount = self->pool->ripples.r->count;
    for (i = 0; i < rippleCount; i++) VertexBufferRef__BeginWrite(&self->rippleVertices[i]);
    for (i = 0; i < self->layerCount; i++) VertexBufferRef__BeginWrite(&self->layerVertices[i]);
    if (HasLight(self)) VertexBufferRef__BeginWrite(&self->lightVertices);
    WaterPoolSurface__ResetModels(self, rippleCount);
    WaterPoolSurface__BuildNode(self, 0.5f, 0);
    for (i = 0; i < self->layerCount; i++) {
        VertexBufferRef__Flush(&self->layerVertices[i]);
        ProcModel__DrawWithTextureMatrices(&self->layerModels[i], mtx, &gViewMatrix, &texMtx[i], 0);
    }
    for (i = 0; i < rippleCount; i++) {
        VertexBufferRef__Flush(&self->rippleVertices[i]);
        WaterRipple* ripple = self->pool->ripples.At(i);
        ProcModel__DrawWithTextureMatrices(&self->rippleModels[i], mtx, &gViewMatrix, &ripple->mtx, 0);
    }
    if (HasLight(self)) {
        VertexBufferRef__Flush(&self->lightVertices);
        PORT_TEMP0(Mtx44, identity);
        identity.SetIdentity();
        ProcModel__DrawWithTextureMatrices(&self->lightModel, mtx, &gViewMatrix, &identity, 0);
    }
}

void WaterPoolSurface__DrawVisible(WaterPoolSurface* self, Instance* inst, Mtx44* mtx, float distance) { WaterPoolSurface__DrawLayers(self, inst, mtx); }
}
