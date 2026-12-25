// Water surfaces, second part: normals, waves and drawing of a WaterMesh, and the WaterPathMesh that lies between two paths.
#define OWNS_802E4EA4
#include "game/functions.h"
#include "game/engine.h"
#include "game/path.h"
#include "game/water.h"

// Nearest hit of a segment with a water surface.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    WaterMesh* mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

enum { kCellChange_Pos = 2 };       // WaterCellChange::mask

// Texture matrices for the layers of a surface.
struct LayerMatrices {
    Mtx44 m[8];
};
enum { kMaxLayers = 5 };            // with the ripples

// The place of a cell in the vertex buffer, 0 outside of the grid.
static inline Vec3f* PosAt(WaterMesh* self, int x, int y)
{
    if (x < 0 || x >= self->xPoints || y < 0 || y >= self->yPoints) return 0;
    return &self->vertices.Pos(x + y * self->xPoints);
}

// The height of a cell, which is counted if it is in the grid.
static inline float HeightAt(WaterMesh* self, int x, int y, float& count)
{
    if (x < 0 || x >= self->xPoints || y < 0 || y >= self->yPoints) return 0.0f;
    count += 1.0f;
    return self->cells[x + y * self->xPoints].height;
}

extern "C" {
// How a layer with this WaterMapType makes its texture coordinates: 1 from the normal and the view, 2 from the height, 0 neither.
int WaterMesh__ClampTextureCount(WaterMesh* self, int mapType)
{
    if (mapType > kWaterMap_Diffuse) {
        if (mapType <= kWaterMap_Environment) return 1;
        int fromHeight = 2;
        if (mapType <= kWaterMap_AbsHeight) return fromHeight;
    }
    return 0;
}

// Normal of a cell, from the triangles between it and its eight neighbours.
Vec3f WaterMesh__ComputeNormal(WaterMesh* self, int x, int y)
{
    Vec3f* center = &self->vertices.Pos(x + y * self->xPoints);
    Vec3f normal(0.0f, 0.0f, 0.0f);
    Vec3f* p[8];
    p[0] = PosAt(self, x + 1, y);
    p[1] = PosAt(self, x + 1, y + 1);
    p[2] = PosAt(self, x, y + 1);
    p[3] = PosAt(self, x - 1, y + 1);
    p[4] = PosAt(self, x - 1, y);
    p[5] = PosAt(self, x - 1, y - 1);
    p[6] = PosAt(self, x, y - 1);
    p[7] = PosAt(self, x + 1, y - 1);
    Vec3f d[8];
    if (p[0]) d[0] = *p[0] - *center;
    if (p[1]) d[1] = *p[1] - *center;
    if (p[2]) d[2] = *p[2] - *center;
    if (p[3]) d[3] = *p[3] - *center;
    if (p[4]) d[4] = *p[4] - *center;
    if (p[5]) d[5] = *p[5] - *center;
    if (p[6]) d[6] = *p[6] - *center;
    if (p[7]) d[7] = *p[7] - *center;
    if (p[0] && p[1]) normal += Cross(d[0], d[1]);
    if (p[1] && p[2]) normal += Cross(d[1], d[2]);
    if (p[2] && p[3]) normal += Cross(d[2], d[3]);
    if (p[3] && p[4]) normal += Cross(d[3], d[4]);
    if (p[4] && p[5]) normal += Cross(d[4], d[5]);
    if (p[5] && p[6]) normal += Cross(d[5], d[6]);
    if (p[6] && p[7]) normal += Cross(d[6], d[7]);
    if (p[7] && p[0]) normal += Cross(d[7], d[0]);
    float length = normal.Length();
    normal *= 1.0f / length;
    return normal;
}

// One step of the waves: every cell is pulled towards the heights of the cells one and two places away.
void WaterMesh__StepPhysics(WaterMesh* self)
{
    float dt = gTime.dt;
    int x, y;
    for (y = 0; y < self->yPoints; y++) {
        for (x = 0; x < self->xPoints; x++) {
            WaterCell* cell = self->Cell(x, y);
            float count = 0.0f;
            float left2 = HeightAt(self, x - 2, y, count);
            float up2 = HeightAt(self, x, y - 2, count);
            float right2 = HeightAt(self, x + 2, y, count);
            float down2 = HeightAt(self, x, y + 2, count);
            float left = HeightAt(self, x - 1, y, count);
            float up = HeightAt(self, x, y - 1, count);
            float right = HeightAt(self, x + 1, y, count);
            float down = HeightAt(self, x, y + 1, count);
            cell->vel += left2 + up2 + right2 + down2 + left + up + right + down - count * cell->height;
            cell->vel *= self->damping;
            cell->step = cell->vel * dt;
        }
    }
    for (y = 0; y < self->yPoints; y++) {
        for (x = 0; x < self->xPoints; x++) {
            WaterCell* cell = self->Cell(x, y);
            cell->height += cell->stiffness * cell->vel * dt;
        }
    }
}
}

// Draws the surface. The ripples of its pool are extra texture layers after its own.
void WaterMesh::Draw(Instance* inst, Mtx44* mtx, float distance)
{
    WaterPool* ripplePool;
    int rippleCount = 0;
    if (pool != -1) {
        ripplePool = (WaterPool*)Water__GetPool(gSplashes, pool);
        rippleCount = ripplePool->ripples.Count();
    }
    if (flags & kWaterMesh_NoDraw) return;
    fn_802B7F40((int)textures, 0);
    Mtx44 unused;       // takes stack space in the original
    LayerMatrices matrices;
    matrices.m[0].SetIdentity();
    matrices.m[1].SetIdentity();
    matrices.m[2].SetIdentity();
    matrices.m[3].SetIdentity();
    matrices.m[4].SetIdentity();
    matrices.m[5].SetIdentity();
    matrices.m[6].SetIdentity();
    matrices.m[7].SetIdentity();
    if (rippleCount) {
        int ripple = 0;
        int end = layerCount + rippleCount;
        if (end > kMaxLayers) end = kMaxLayers;
        for (int i = layerCount; i < end; i++) {
            matrices.m[i] = ripplePool->ripples.At(ripple)->mtx;
            ripple++;
        }
        ProcModel__SetLayerCount((char*)&model, end);
    } else {
        ProcModel__SetLayerCount((char*)&model, layerCount);
    }
    ProcModel__DrawWithTextureMatrices(&model, mtx, &lbl_803D5FB8, matrices.m, 0);
    fn_802B7F34((int)textures, 0);
}

WaterPathMesh::WaterPathMesh()
{
    sidePathA = 0;
    sidePathB = 0;
}

WaterPathMesh::~WaterPathMesh() {}

// Points and directions of a path; part is 0 at its start and 1 at its end.
static inline Vec3f PointAt(Path* path, float part) { return path->EvaluateAtDistance(part * CPath__GetLength(path)); }
static inline Vec3f TangentAt(Path* path, float part) { return path->GetTangentAtDistance(part * CPath__GetLength(path)); }
static inline Vec3f DerivativeAt(Path* path, float part)
{
    return ((BezierPath*)path)->GetDerivativeAtDistance(part * CPath__GetLength(path));
}

// Spreads the surface between two paths. Its frame stands in the middle, with y along the paths and z up or down; the rows of
// the grid go from one path to the other.
extern "C" int WaterPathMesh__SpreadBetweenPaths(WaterPathMesh* self, Path* a, Path* b)
{
    self->sidePathA = a;
    self->sidePathB = b;
    Vec3f middle = (PointAt(a, 0.5f) + PointAt(b, 0.5f)) * 0.5f;
    Vec3f along = Unit(TangentAt(a, 0.5f) + TangentAt(b, 0.5f));
    Vec3f across = Unit(PointAt(a, 0.5f) - PointAt(b, 0.5f));
    Vec3f normal = Cross(along, across);
    float length = normal.Length();
    normal *= 1.0f / length;
    across = Cross(along, normal);
    Mtx44 frame;
    frame.SetIdentity();
    frame.SetRow(0, across);
    frame.SetRow(1, along);
    frame.SetRow(2, normal);
    frame.SetRow(3, middle);
    WaterMesh__SetTransform(self, &frame);
    Mtx44 toLocal;
    Matrix__InvertAffine(&frame, &toLocal);
    WaterCellChange change;
    change.mask = kCellChange_Pos;
    VertexBufferRef__BeginWrite(&self->vertices);
    float du = 1.0f / ((float)self->xPoints - 1.0f);
    float dv = 1.0f / ((float)self->yPoints - 1.0f);
    float v = 0.0f;
    for (int y = 0; y < self->yPoints; y++, v += dv) {
        Vec3f from = PointAt(a, v);
        Vec3f to = PointAt(b, v);
        Vec3f d = to - from;
        float u = 0.0f;
        for (int x = 0; x < self->xPoints; x++, u += du) {
            change.pos = (from + d * u) * toLocal;
            WaterMesh__TryGetCell(self, x, y, &change);
        }
    }
    WaterMesh__RecalcBounds(self);
    VertexBufferRef__Flush(&self->vertices);
    return 1;
}

// Test of a segment with a box by separating axes.
static inline bool Touches(const Segment& s, const Aabb& box)
{
    Vec3f center = (s.a + s.b) * 0.5f;
    Vec3f half = s.b - center.Ref();
    Vec3f absHalf = Abs(half);
    Vec3f boxCenter = (box.hi + box.lo).Ref() * 0.5f;
    Vec3f d = center.Ref() - boxCenter;
    Vec3f boxHalf = box.hi - boxCenter;
    Vec3f absD = Abs(d);
    Vec3f sum = absHalf + boxHalf;
    if (absD.x > sum.x || absD.y > sum.y || absD.z > sum.z) return false;
    Vec3f n = Abs(Cross(d, half));
    if (n.x > boxHalf.y * absHalf.z + boxHalf.z * absHalf.y || n.y > boxHalf.x * absHalf.z + boxHalf.z * absHalf.x) return false;
    return n.z <= boxHalf.x * absHalf.y + boxHalf.y * absHalf.x;
}

// Tests the rows of cells beside the segment. `flow` gets the direction of the river at the hit, between those of the paths.
int WaterPathMesh::CastSegment(const Segment* seg, void* result, Vec3f* flow)
{
    WaterHit* hit = (WaterHit*)result;
    if (!Touches(*seg, *worldBox)) return 0;
    Segment local;
    local.a = inverse.Transform(seg->a);
    local.b = inverse.Transform(seg->b);
    // The segment made long in y, to find the part of the paths that it is near to.
    Vec3f low = seg->a;
    Vec3f high = seg->b;
    int firstX = 0;
    int lastX = xPoints - 2;
    Vec3f reach = Max(Abs(seg->a), Abs(seg->b));
    low.y = (-reach).y;
    high.y = reach.y;
    float invLengthA = 1.0f / CPath__GetLength(sidePathA);
    float invLengthB = 1.0f / CPath__GetLength(sidePathB);
    float startA = sidePathA->GetNearestDistance(low) * invLengthA;
    float startB = sidePathB->GetNearestDistance(low) * invLengthB;
    float endA = sidePathA->GetNearestDistance(high) * invLengthA;
    float endB = sidePathB->GetNearestDistance(high) * invLengthB;
    float start = Min(startA, startB);
    float end = Max(endA, endB);
    int firstY = (int)((float)(yPoints - 1) * start);
    int lastY = (int)((float)(yPoints - 1) * end);
    firstY = Max(0, firstY);
    lastY = Min(yPoints - 2, lastY);
    hit->mesh = 0;
    hit->t = 10000.0f;
    VertexBufferRef__BeginWrite(&vertices);
    for (int y = firstY; y <= lastY; y++) {
        for (int x = firstX; x <= lastX; x++) {
            if (WaterMesh__IsPointInCell(this, &local, x, y, hit)) {
                hit->mesh = this;
                y = lastY;
                x = lastX;
            }
        }
    }
    VertexBufferRef__Flush(&vertices);
    if (!hit->mesh) return 0;
    hit->pos = instance->mtx.Transform(hit->pos);
    hit->normal = instance->mtx.Rotate(hit->normal);
    if (flow) {
        float partA = (startA + endA) * 0.5f;
        float partB = (startB + endB) * 0.5f;
        Vec3f flowA = DerivativeAt(sidePathA, partA);
        Vec3f flowB = DerivativeAt(sidePathB, partB);
        Vec3f a = PointAt(sidePathA, partA);
        Vec3f b = PointAt(sidePathB, partB);
        Vec3f across = b - a;
        Vec3f n = Unit(across);
        float t = Dot(n, hit->pos - a) / Dot(n, across);
        *flow = flowA + (flowB - flowA) * t;
    }
    return 1;
}
