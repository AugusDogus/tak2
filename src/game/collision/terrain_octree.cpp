// Walks through the octree of a terrain mesh part: the triangles near a box, and the triangles along a segment.
#include "game/functions.h"
#include "game/collision.h"
#include "game/byte_order.h"
#include "game/pool.h"
#include "game/terrain_walk.h"

// Three bytes that nothing reads. What they are for is not known.
struct UnusedIndex {
    S8 value;

    UnusedIndex() { value = -1; }
};

extern "C" {
UnusedIndex lbl_80405FB4;
UnusedIndex lbl_80405FB5;
UnusedIndex lbl_80405FB6;

Vec3f gOctreeChildDirections[8] = {
    Vec3f(1.0f, 1.0f, 1.0f),  Vec3f(-1.0f, 1.0f, 1.0f),  Vec3f(1.0f, -1.0f, 1.0f),  Vec3f(-1.0f, -1.0f, 1.0f),
    Vec3f(1.0f, 1.0f, -1.0f), Vec3f(-1.0f, 1.0f, -1.0f), Vec3f(1.0f, -1.0f, -1.0f), Vec3f(-1.0f, -1.0f, -1.0f),
};
}

static inline OctreeNode** ChildLinks(const OctreeNode* node) { return (OctreeNode**)((char*)node + (node->count * 4 + 4)); }
// The children of a stored cell, 0 where there is none.
static inline void GetChildren(const OctreeNode* node, GP(OctreeNode)* to)
{
    unsigned bits = node->children;
    OctreeNode** from = ChildLinks(node);
    for (int i = 0; i < 8; i++, bits >>= 1) {
        if (bits & 1) to[i] = *from++;
        else to[i] = 0;
    }
}

inline void OctreeBranch::Load(const OctreeNode* node)
{
    SetCount(node->count);
    SetTriangles((char*)node + 4);
    GetChildren(node, children);
}
inline void OctreeBranch::Unpack(const OctreeNode* node)
{
    if (node) {
        SetCount(node->count);
        SetTriangles((char*)node + 4);
        unsigned bits = node->children;
        OctreeNode** from = ChildLinks(node);
        GP(OctreeNode)* to = children;
        for (int i = 0; i < 8; i++, bits >>= 1) {
            if (bits & 1) to[i] = *from++;
            else to[i] = 0;
        }
    } else {
        count = 0;
        for (int i = 0; i < 8; i++) children[i] = 0;
    }
}
inline OctreeBranch::OctreeBranch(const OctreeNode* node) { Unpack(node); }
inline OctreeBranch& OctreeBranch::operator=(const OctreeBranch& o)
{
    count = o.count;
    triangles = o.triangles;
    for (int i = 0; i < 8; i++) children[i] = o.children[i];
    return *this;
}

static inline bool Contains(const OctreeCube& c, const Vec3f& p)
{
    float x = p.x - c.center.x, y = p.y - c.center.y, z = p.z - c.center.z;
    float half = c.half;
    Vec3f d = Abs(Vec3f(x, y, z));
    return !(d.x > half) && !(d.y > half) && d.z <= half;
}
inline OctreeCell::OctreeCell(const OctreeCube& c, const OctreeNode* node) : OctreeBranch(node), cube(c) {}
inline bool OctreeCell::Contains(const Vec3f& p) const { return ::Contains(cube, p); }
inline int OctreeCell::ChildAt(const Vec3f& p) const
{
    Vec3f d = p - cube.center;
    int i = d.x < 0.0f;
    if (!(d.y >= 0.0f)) i |= 2;
    if (!(d.z >= 0.0f)) i |= 4;
    return i;
}
inline OctreeCell OctreeCell::Child(int i) const
{
    OctreeCell c(cube.Child(i), children[i]);
    return c;
}

inline bool OctreePath::Contains(const Vec3f& p) { return Top().Contains(p); }
inline int OctreePath::ChildAt(const Vec3f& p) { return Top().ChildAt(p); }
inline void OctreePath::Start(const OctreeCube& c, const OctreeNode* node) { top = 0; cells[0] = OctreeCell(c, node); }
inline void OctreePath::Push(int i) { cells[top + 1] = cells[top].Child(i); top++; }

static inline void Attach(TriangleCells& found, MarkPool* pool)
{
    if (found.pool && found.lock) found.pool->Unlock(found.lock);
    found.pool = pool;
    found.lock = 0;
    if (!found.pool->Owns(found.lock)) found.lock = found.pool->Lock();
}
static inline void Clear(TriangleCells& found)
{
    found.count = 0;
    found.pool->ResetScratch(found.lock);
    found.cell = 0;
    found.triangle = 0;
}
static inline void Begin(TriangleCells& found, MarkPool* pool)
{
    Attach(found, pool);
    Clear(found);
}
static inline TriangleCells::Cell* NewCell(TriangleCells& found)
{
    TriangleCells::Cell* cell = (TriangleCells::Cell*)found.pool->AllocScratch(found.lock, sizeof(TriangleCells::Cell));
    if (!cell) return 0;
    found.count++;
    found.last = cell;
    return cell;
}
static inline void AddCell(TriangleCells& found, GP(GP(TerrainTriangle)) triangles, int count)
{
    TriangleCells::Cell* cell = NewCell(found);
    if (cell) {
        cell->triangles = triangles;
        cell->count = count;
    }
}

static inline bool Touches(const Aabb& box, const OctreeCube& c)
{
    return !(box.Hi().x < c.center.x - c.half) && !(box.lo.x > c.center.x + c.half) && !(box.Hi().y < c.center.y - c.half) &&
           !(box.lo.y > c.center.y + c.half) && !(box.Hi().z < c.center.z - c.half) && box.lo.z <= c.center.z + c.half;
}
static inline bool Reaches(const OctreeCube& c, const Vec3f& end)
{
    Vec3f d = Abs(end - c.center);
    return !(d.x > c.half) && !(d.y > c.half) && d.z <= c.half;
}
static inline void SetExtent(Vec3f& mid, Vec3f& extent, const Vec3f& a, const Vec3f& b)
{
    mid = (a + b) * 0.5f;
    extent = b - mid;
}
static inline Vec3f Low(const OctreeCube& c) { return c.center - c.half; }
// Edge of a cell when the cube is divided into n cells per axis.
static inline float CellSize(const OctreeCube& c, float n) { return c.half / n * 2.0f; }
// Centre of the cell of the given size that p is in.
static inline Vec3f CellCenter(const OctreeCube& c, const Vec3f& p, float size)
{
    float inv = 1.0f / size;
    float half = size * 0.5f;
    Vec3f g = (p - Low(c)) * inv;
    g.x = floorf(g.x) * size + half;
    g.y = floorf(g.y) * size + half;
    g.z = floorf(g.z) * size + half;
    return g.Ref() + Low(c);
}
// Whether the walk is in the cell of the hit point.
static inline bool AtStop(LineToTerrain* walk)
{
    bool r = false;
    if (walk->stop && walk->path.Contains(walk->stopPos)) r = true;
    return r;
}

static inline void MoveX(Vec3f& v, const F32& d) { v.x += d; }
static inline void MoveY(Vec3f& v, const F32& d) { v.y += d; }
static inline void MoveZ(Vec3f& v, const F32& d) { v.z += d; }
static inline void MoveBackX(Vec3f& v, const F32& d) { v.x -= d; }
static inline void MoveBackY(Vec3f& v, const F32& d) { v.y -= d; }
static inline void MoveBackZ(Vec3f& v, const F32& d) { v.z -= d; }

extern "C" {
// Collects the cells of the mesh part that touch the box; 0 if there are no triangles.
int BoxToTerrain__Begin(BoxToTerrain* walk, TerrainMeshPart* part, MarkPool* pool)
{
    const Aabb* box = &walk->box;
    part->stamp.Next();
    Begin(walk->found, pool);
    OctreeCube cube = part->header->cube;
    if (Touches(*box, cube)) BoxToTerrain__CollectNode(walk, &cube, part->root, box);
    if (!walk->found.Count()) {
        walk->found.Release();
        return 0;
    }
    return 1;
}

// Adds the triangles of the node and visits its children that touch the box.
void BoxToTerrain__CollectNode(BoxToTerrain* walk, const OctreeCube* cube, const OctreeNode* node, const Aabb* box)
{
    OctreeBranch cell;
    cell.Unpack(node);
    int count = cell.count;
    if (count) AddCell(walk->found, cell.triangles, count);
    for (int i = 0; i < 8; i++) {
        if (cell.children[i]) {
            OctreeCube child = cube->Child(i);
            if (Touches(*box, child)) BoxToTerrain__CollectNode(walk, &child, cell.children[i], box);
        }
    }
}

// Starts the walk from walk->from to walk->to through the mesh part; 0 if it finds no triangles.
int LineToTerrain__Begin(LineToTerrain* walk, TerrainMeshPart* part, MarkPool* pool)
{
    walk->root = part->header->cube;
    walk->node = part->root;
    walk->depth = part->header->depth;
    walk->pool = pool;
    if (LenSq(walk->to - walk->from) < kTinyLengthSq) return 0;
    if (!OctreeCube__ClipSegment(&walk->root, &walk->from, &walk->to)) return 0;
    SetExtent(walk->mid, walk->extent, walk->from, walk->to);
    float cells = (float)(1 << walk->depth);
    walk->step = CellSize(walk->root, cells);
    walk->pos = CellCenter(walk->root, walk->from, CellSize(walk->root, cells));
    walk->stop = 0;
    walk->done = 0;
    walk->path.Start(walk->root, walk->node);
    part->stamp.Next();
    if (!LineToTerrain__Advance(walk)) {
        walk->found.Release();
        return 0;
    }
    return 1;
}

// Next triangle along the segment that does not have the stamp yet; 0 at the end or behind the hit point.
TerrainTriangle* LineToTerrain__Next(LineToTerrain* walk, int stamp)
{
    TerrainTriangle* t = walk->found.Next(stamp);
    while (!t) {
        if (AtStop(walk) || walk->done) return 0;
        LineToTerrain__Advance(walk);
        t = walk->found.Next(stamp);
    }
    return t;
}

// The walk ends with the cell that the hit point is in.
void LineToTerrain__SetHitPoint(LineToTerrain* walk, const Vec3f* p)
{
    walk->stop = 1;
    walk->stopPos = *p;
}

// Moves on to the next cell with triangles or to the end of the segment; the number of cells found.
int LineToTerrain__Advance(LineToTerrain* walk)
{
    TriangleCells& found = walk->found;
    Attach(found, walk->pool);
    Clear(found);
    while (!walk->done && !walk->found.Count()) {
        OctreeCell* cell = LineToTerrain__FindCell(walk, &walk->pos);
        if (!cell) {
            walk->done = 1;
            return 0;
        }
        LineToTerrain__CollectCell(walk, cell);
        // The face through which the segment leaves the cell.
        switch (OctreeCube__FindExitFace(&cell->cube, &walk->from, &walk->to)) {
        case 0: MoveX(walk->pos, walk->step); break;
        case 3: MoveBackX(walk->pos, walk->step); break;
        case 1: MoveY(walk->pos, walk->step); break;
        case 4: MoveBackY(walk->pos, walk->step); break;
        case 2: MoveZ(walk->pos, walk->step); break;
        case 5: MoveBackZ(walk->pos, walk->step); break;
        }
        walk->done = Reaches(cell->cube, walk->to);
    }
    return walk->found.Count();
}

// Changes the path to the smallest cell that p is in; 0 if p is outside the octree.
OctreeCell* LineToTerrain__FindCell(LineToTerrain* walk, const Vec3f* p)
{
    while (!walk->path.Contains(*p)) {
        if (!walk->path.Depth()) break;
        walk->path.Pop();
    }
    if (!walk->path.Contains(*p)) return 0;
    while (walk->path.Depth() < walk->depth) {
        int i = walk->path.ChildAt(*p);
        walk->path.Push(i);
    }
    return &walk->path.Top();
}

// Adds the triangles of the cell and of all cells below it.
void LineToTerrain__CollectCell(LineToTerrain* walk, OctreeBranch* cell)
{
    int count = cell->count;
    if (count) AddCell(walk->found, cell->triangles, count);
    for (int i = 0; i < 8; i++) {
        OctreeNode* node = cell->children[i];
        if (node) {
            OctreeBranch child;
            child.Load(node);
            LineToTerrain__CollectCell(walk, &child);
        }
    }
}

// Converts a stored cell and the cells below it: swaps the bytes and adds base to the offsets.
void OctreeNode__Load(OctreeNode* node, unsigned base)
{
    {
        U16 in, out;
        char* i = (char*)&in;
        char* o = (char*)&out;
        in = node->count;
        o[0] = i[1];
        o[1] = i[0];
        node->count = out;
        unsigned bits = node->children;
        in = bits;
        o[0] = i[1];
        o[1] = i[0];
        node->children = out;
    }
    U32* triangles = (U32*)node->data;
    for (int i = 0; i < node->count; i++) triangles[i] = base + Swapped(triangles[i]);
    unsigned bits = node->children;
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (bits & 1) count++;
        bits >>= 1;
    }
    U32* offsets = (U32*)ChildLinks(node);
    for (int i = 0; i < count; i++) offsets[i] = base + Swapped(offsets[i]);
    OctreeNode* children[8];
    GetChildren(node, children);
    for (int i = 0; i < 8; i++)
        if (children[i]) OctreeNode__Load(children[i], base);
}
}
