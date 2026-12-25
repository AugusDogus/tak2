// Walks through the octree of a terrain mesh part: the triangles near a box, and the triangles along a segment.
#define OWNS_802304E4
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"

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

// An octree cell without its cube: the head of OctreeCell.
struct OctreeBranch {
    S32 count;
    GP(GP(TerrainTriangle)) triangles;
    GP(OctreeNode) children[8];

    void SetCount(int n) { count = n; }
    void SetTriangles(void* t) { triangles = (GP(TerrainTriangle)*)t; }
    void Load(const OctreeNode* node)
    {
        SetCount(node->count);
        SetTriangles((char*)node + 4);
        GetChildren(node, children);
    }
    void Unpack(const OctreeNode* node)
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
    OctreeBranch() {}
    OctreeBranch(const OctreeNode* node) { Unpack(node); }
    OctreeBranch& operator=(const OctreeBranch& o)
    {
        count = o.count;
        triangles = o.triangles;
        for (int i = 0; i < 8; i++) children[i] = o.children[i];
        return *this;
    }
};

static inline bool Contains(const OctreeCube& c, const Vec3f& p)
{
    float x = p.x - c.center.x, y = p.y - c.center.y, z = p.z - c.center.z;
    float half = c.half;
    Vec3f d = Abs(Vec3f(x, y, z));
    return !(d.x > half) && !(d.y > half) && d.z <= half;
}

// The layout of OctreeCell with the operations of the path.
struct PathCell : OctreeBranch {
    OctreeCube cube;

    PathCell() {}
    PathCell(const OctreeCube& c, const OctreeNode* node) : OctreeBranch(node), cube(c) {}
    bool Contains(const Vec3f& p) const { return ::Contains(cube, p); }
    // Number of the child that p is in.
    int ChildAt(const Vec3f& p) const
    {
        Vec3f d = p - cube.center;
        int i = d.x < 0.0f;
        if (!(d.y >= 0.0f)) i |= 2;
        if (!(d.z >= 0.0f)) i |= 4;
        return i;
    }
    PathCell Child(int i) const
    {
        PathCell c(cube.Child(i), children[i]);
        return c;
    }
};
SIZE_CHECK(PathCell, 0x38);

// LineToTerrain::cells and top: the path from the root to the current cell.
struct CellPath {
    PathCell cells[32];
    S32 top;

    PathCell& Top() { return cells[top]; }
    bool Contains(const Vec3f& p) { return Top().Contains(p); }
    int ChildAt(const Vec3f& p) { return Top().ChildAt(p); }
    int Depth() const { return top; }
    void Start(const OctreeCube& c, const OctreeNode* node) { top = 0; cells[0] = PathCell(c, node); }
    void Pop() { top--; }
    void Push(int i) { cells[top + 1] = cells[top].Child(i); top++; }
};
SIZE_CHECK(CellPath, 0x704);

extern "C" {
extern const F32 lbl_80406F84;          // 1e-7: squared length of the shortest segment
float floorf(float);

void BoxToTerrain__CollectNode(BoxToTerrain* walk, const OctreeCube* cube, const OctreeNode* node, const Aabb* box);
int LineToTerrain__Advance(LineToTerrain* walk);
PathCell* LineToTerrain__FindCell(LineToTerrain* walk, const Vec3f* p);
void LineToTerrain__CollectCell(LineToTerrain* walk, OctreeBranch* cell);
}

// A macro, because an inline function gives other code in LineToTerrain__FindCell.
#define PATH(walk) ((CellPath*)(walk)->cells)

// The found cells. Their list is in the scratch memory of the pool, which one walk at a time can use.
static inline void Release(TriangleCells& found)
{
    if (found.pool && found.lock) found.pool->Unlock(found.lock);
    found.lock = 0;
}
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
static inline int Count(const TriangleCells& found) { return found.count; }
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
// The next triangle without this stamp, 0 at the end.
static inline TerrainTriangle* NextTriangle(TriangleCells& found, int stamp)
{
    while (found.cell != Count(found)) {
        if (found.triangle == found.At(found.cell).count) {
            found.cell++;
            if (found.cell == found.count) {
                Release(found);
                return 0;
            }
            found.triangle = 0;
        }
        TerrainTriangle* t = found.At(found.cell).triangles[found.triangle++];
        if (t->stamp != stamp) {
            t->stamp = stamp;
            return t;
        }
    }
    Release(found);
    return 0;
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
    if (walk->stop && PATH(walk)->Contains(walk->stopPos)) r = true;
    return r;
}

static inline void MoveX(Vec3f& v, const F32& d) { v.x += d; }
static inline void MoveY(Vec3f& v, const F32& d) { v.y += d; }
static inline void MoveZ(Vec3f& v, const F32& d) { v.z += d; }
static inline void MoveBackX(Vec3f& v, const F32& d) { v.x -= d; }
static inline void MoveBackY(Vec3f& v, const F32& d) { v.y -= d; }
static inline void MoveBackZ(Vec3f& v, const F32& d) { v.z -= d; }

// The files are little-endian.
static inline U32 Swap(U32 in)
{
    U32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}

extern "C" {
// Collects the cells of the mesh part that touch the box; 0 if there are no triangles.
int BoxToTerrain__Begin(BoxToTerrain* walk, TerrainMeshPart* part, MarkPool* pool)
{
    const Aabb* box = (const Aabb*)&walk->min;
    part->stamp.Next();
    Begin(walk->found, pool);
    OctreeCube cube = part->header->cube;
    if (Touches(*box, cube)) BoxToTerrain__CollectNode(walk, &cube, part->root, box);
    if (!Count(walk->found)) {
        Release(walk->found);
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
    if (LenSq(walk->to - walk->from) < lbl_80406F84) return 0;
    if (!OctreeCube__ClipSegment(&walk->root, &walk->from, &walk->to)) return 0;
    SetExtent(walk->mid, walk->extent, walk->from, walk->to);
    float cells = (float)(1 << walk->depth);
    walk->step = CellSize(walk->root, cells);
    walk->pos = CellCenter(walk->root, walk->from, CellSize(walk->root, cells));
    walk->stop = 0;
    walk->done = 0;
    PATH(walk)->Start(walk->root, walk->node);
    part->stamp.Next();
    if (!LineToTerrain__Advance(walk)) {
        Release(walk->found);
        return 0;
    }
    return 1;
}

// Next triangle along the segment that does not have the stamp yet; 0 at the end or behind the hit point.
TerrainTriangle* LineToTerrain__Next(LineToTerrain* walk, int stamp)
{
    TerrainTriangle* t = NextTriangle(walk->found, stamp);
    while (!t) {
        if (AtStop(walk) || walk->done) return 0;
        LineToTerrain__Advance(walk);
        t = NextTriangle(walk->found, stamp);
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
    while (!walk->done && !Count(walk->found)) {
        PathCell* cell = LineToTerrain__FindCell(walk, &walk->pos);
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
    return Count(walk->found);
}

// Changes the path to the smallest cell that p is in; 0 if p is outside the octree.
PathCell* LineToTerrain__FindCell(LineToTerrain* walk, const Vec3f* p)
{
    while (!PATH(walk)->Contains(*p)) {
        if (!PATH(walk)->Depth()) break;
        PATH(walk)->Pop();
    }
    if (!PATH(walk)->Contains(*p)) return 0;
    while (PATH(walk)->Depth() < walk->depth) {
        int i = PATH(walk)->ChildAt(*p);
        PATH(walk)->Push(i);
    }
    return &PATH(walk)->Top();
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
    for (int i = 0; i < node->count; i++) triangles[i] = base + Swap(triangles[i]);
    unsigned bits = node->children;
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (bits & 1) count++;
        bits >>= 1;
    }
    U32* offsets = (U32*)ChildLinks(node);
    for (int i = 0; i < count; i++) offsets[i] = base + Swap(offsets[i]);
    OctreeNode* children[8];
    GetChildren(node, children);
    for (int i = 0; i < 8; i++)
        if (children[i]) OctreeNode__Load(children[i], base);
}
}
