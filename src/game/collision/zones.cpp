// Zones on the stage: spheres and oriented boxes, and the grid over the ground plane that finds the zones around a point.
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"

extern "C" {
extern char ZoneSphere__vtable[];             // vtable of ZoneSphere
extern char ZoneBox__vtable[];             // vtable of ZoneBox
extern char Zone__vtable[];             // vtable of Zone
extern char AabbObbPair__vtable[];             // vtable of AabbObbPair
void SortZones(GP(Zone)* zones, int count, int size, int (*compare)(GP(Zone)*, GP(Zone)*)) asm("qsort");
}

static inline Vec3f Half(const ObbShape& box) { return box.box.hi; }
static inline void GetBoundsXZ(const ObbShape& box, RectXZ& r)
{
    float d = (Abs(box.rot->Col(0)) * Mat33(Half(box))).Ref().Sum();
    r.minX = box.pos->x - d;
    r.maxX = box.pos->x + d;
    d = (Abs(box.rot->Col(2)) * Mat33(Half(box))).Ref().Sum();
    r.minZ = box.pos->z - d;
    r.maxZ = box.pos->z + d;
}

// Takes over the size of another box, with a frame of its own.
static inline void SetBox(ObbShape& box, const ObbShape* from, Mtx33* rot, Vec3f* pos)
{
    box.type = kShapeObb;
    box.rot = rot;
    box.pos = pos;
    box.box.lo = from->box.lo;
    box.box.hi = from->box.hi;
    box.radius = from->radius;
}

// AabbObbPair on the stack, with an inline destructor. The virtual destructor of the header would be a call.
struct LocalCollisionPair : StackPooledObject {
    S32 kind;

    LocalCollisionPair(int k) : StackPooledObject(0) { kind = k; }
};
struct LocalAabbObbPair : LocalCollisionPair {
    GP(AabbShape) aabb;
    GP(ObbShape) obb;
    U32 done;
    S32 hit;

    LocalAabbObbPair(AabbShape* a, ObbShape* b) : LocalCollisionPair(kPairAabbObb)
    {
        vtable = AabbObbPair__vtable;
        aabb = a;
        obb = b;
        done = 0;
    }
};
SIZE_CHECK(LocalAabbObbPair, sizeof(AabbObbPair));

static inline void SetOrdered(RectXZ& r, float x0, float z0, float x1, float z1)
{
    r.Set(x0, z0, x1, z1);
    if (r.minX > r.maxX) {
        float t = r.maxX;
        r.maxX = r.minX;
        r.minX = t;
    }
    if (r.minZ > r.maxZ) {
        float t = r.maxZ;
        r.maxZ = r.minZ;
        r.minZ = t;
    }
}
static inline int Count(const ZoneCell* cell) { return cell->count; }
static inline void Create(RingRef<Zone>& ring, int capacity, int grow, int own)
{
    ring.r = new Array<GP(Zone)>(capacity, grow);
    ring.owns = own;
}

// ---- ZoneSphere ----

extern "C" {
// Constructor of ZoneSphere.
ZoneSphere* ZoneSphere__ctor(ZoneSphere* self, int id, const Vec3f* center, float radius)
{
    self->id = id;
    OFF(void*, self, 4) = ZoneSphere__vtable;
    self->center = *center;
    self->radius = radius;
    return self;
}
}

// The square around the circle that is sqrt(2) times as large.
// (Named return value of g++: the result is written in place.)
RectXZ ZoneSphere::GetBoundsXZ() return r;
{
    float d = radius * 1.4142f;
    float minX = center.x - d;
    float minZ = center.z - d;
    float maxX = center.x + d;
    float maxZ = center.z + d;
    r.Set(minX, minZ, maxX, maxZ);
}

// Whether the centre is in the rectangle or a side of it touches the circle.
int ZoneSphere::IntersectsRect(const RectXZ& r)
{
    int result = 0;
    int inside = 0;
    float x = center.x;
    float z = center.z;
    if (!(x < r.minX) && !(x > r.maxX) && !(z < r.minZ)) inside = z <= r.maxZ;
    if (inside || ZoneSphere__IntersectsSegmentXZ(this, r.minX, r.minZ, r.maxX, r.minZ) || ZoneSphere__IntersectsSegmentXZ(this, r.maxX, r.minZ, r.maxX, r.maxZ) ||
        ZoneSphere__IntersectsSegmentXZ(this, r.maxX, r.maxZ, r.minX, r.maxZ) || ZoneSphere__IntersectsSegmentXZ(this, r.minX, r.maxZ, r.minX, r.minZ))
        result = 1;
    return result;
}

int ZoneSphere::Contains(const Vec3f& p) { return DistSq(p, center) < radius * radius; }

void ZoneSphere::DebugDraw()
{
    if (IsActive()) DebugDraw__Sphere_801BDB9C(center, 0, radius);
    else DebugDraw__Sphere_801BDB9C(center, 2, radius);
}

// ---- ZoneBox ----

extern "C" {
// Constructor of ZoneBox. The frame of the box is copied.
ZoneBox* ZoneBox__ctor(ZoneBox* self, int id, const ObbShape* box)
{
    self->id = id;
    OFF(void*, self, 4) = ZoneBox__vtable;
    SetBox(self->box, box, &self->box.ownRot, &self->box.ownPos);
    self->box.ownRot.Assign(*box->rot);
    self->box.ownPos = *box->pos;
    return self;
}
}

RectXZ ZoneBox::GetBoundsXZ()
{
    RectXZ r;
    ::GetBoundsXZ(box, r);
    return r;
}

// Tests the box against the rectangle, taken as a box from -10000 to 10000 in height.
int ZoneBox::IntersectsRect(const RectXZ& r)
{
    AabbShape column;
    Vec3f& lo = column.box.lo;
    lo.x = r.minX;
    lo.y = -10000.0f;
    lo.z = r.minZ;
    float x = r.maxX, z = r.maxZ;
    Vec3f& hi = column.box.hi;
    hi.x = x;
    hi.y = 10000.0f;
    hi.z = z;
    LocalAabbObbPair pair(&column, &box);
    return AabbObbPair__Test((AabbObbPair*)(void*)&pair);
}

int ZoneBox::Contains(const Vec3f& p) { return box.Contains(p); }

void ZoneBox::DebugDraw()
{
    if (IsActive()) OrientedBox__DebugDraw(&box, 0);
    else OrientedBox__DebugDraw(&box, 2);
}

// ---- ZoneGrid ----

extern "C" {
// Constructor of ZoneGrid: a grid over the rectangle with cells of the given size, but at most maxCells in each direction.
ZoneGrid* SpatialGrid__ctor(ZoneGrid* self, const RectXZ* rect, float cellSize, int maxCells)
{
    Create(self->zones, 8, 8, 1);
    SetOrdered(self->rect, rect->minX, rect->minZ, rect->maxX, rect->maxZ);
    float width = self->rect.Width();
    float depth = self->rect.Depth();
    self->invCellSize = 1.0f / cellSize;
    self->cellSize = cellSize;
    self->countX = (int)(width * self->invCellSize) + 1;
    self->countZ = (int)(depth * self->invCellSize) + 1;
    if (self->countX > maxCells || self->countZ > maxCells) {
        float s = 1.0f / (float)maxCells;
        self->cellSize = Max(width * s, depth * s);
        self->invCellSize = 1.0f / self->cellSize;
        self->countX = (int)(width * self->invCellSize) + 1;
        self->countZ = (int)(depth * self->invCellSize) + 1;
    }
    self->built = 0;
    self->lists = 0;
    self->cells = 0;
    self->table = 0;
    self->everywhere = 0;
    self->maxZones = 0;
    return self;
}

// Destructor of ZoneGrid; deletes the zones as well.
void SpatialGrid__dtor(ZoneGrid* self, int flags)
{
    if (self->table) delete[] self->table;
    if (self->lists) delete[] self->lists;
    delete[] self->cells;
    self->zones.~RingRef<Zone>();
    if (flags & 1) delete (char*)self;
}

// Adds a zone; 0 if the cells have been built already.
int SpatialGrid__AddZone(ZoneGrid* self, Zone* zone)
{
    if (self->built || !zone) return 0;
    self->zones.Add(zone);
    return 1;
}

// Builds the cells: counts the zones of every cell, then makes the lists. 0 if there is no memory.
int SpatialGrid__Build(ZoneGrid* self)
{
    int everywhere = 0;
    S32* counts = new S32[self->countZ * self->countX];
    if (!counts) return 0;
    int i;
    for (i = 0; i < self->countZ * self->countX; i++) counts[i] = 0;
    int total = 0;
    int used = 0;
    for (i = 0; i < self->zones.Count(); i++) {
        RectXZ r = self->zones.Get(i)->GetBoundsXZ();
        if (SpatialGrid__IsBoundsInCell(self, &r)) {
            everywhere++;
            total++;
        } else {
            S32 x0, z0, x1, z1;
            SpatialGrid__GetCellRange(self, &r, &x0, &z0, &x1, &z1);
            for (int z = z0; z <= z1; z++) {
                for (int x = x0; x <= x1; x++) {
                    RectXZ cell = SpatialGrid__GetCellBounds(self, x, z);
                    if (self->zones.Get(i)->IntersectsRect(cell)) {
                        int k = SpatialGrid__GetCellIndex(self, x, z);
                        if (counts[k] == 0) used++;
                        counts[k]++;
                        total++;
                    }
                }
            }
        }
    }
    int listBytes = total * sizeof(GP(Zone));
    self->lists = new GP(Zone)[total];
    if (!self->lists) {
        if (counts) delete[] counts;
        return 0;
    }
    int pos = 0;
    self->cells = new ZoneCell[used + 1];
    int bytes = listBytes + (used + 1) * sizeof(ZoneCell);
    if (!self->cells) {
        if (counts) delete[] counts;
        return 0;
    }
    int next = 0;
    self->table = new GP(ZoneCell)[self->countZ * self->countX];
    bytes += self->countZ * self->countX * sizeof(GP(ZoneCell));
    if (!self->table) {
        if (counts) delete[] counts;
        return 0;
    }
    int k = 0;
    for (int z = 0; z < self->countZ; z++)
        for (int x = 0; x < self->countX; x++) self->table[k++] = 0;
    self->everywhere = &self->cells[next];
    SpatialGrid__InitCellList(&self->cells[next], self->lists + pos, everywhere);
    pos += everywhere;
    next++;
    for (i = 0; i < self->zones.Count(); i++) {
        RectXZ r = self->zones.Get(i)->GetBoundsXZ();
        if (SpatialGrid__IsBoundsInCell(self, &r)) {
            SpatialGrid__AddToCellList(self->everywhere, self->zones.Get(i));
            self->maxZones++;
        } else {
            S32 x0, z0, x1, z1;
            SpatialGrid__GetCellRange(self, &r, &x0, &z0, &x1, &z1);
            for (int z = z0; z <= z1; z++) {
                for (int x = x0; x <= x1; x++) {
                    RectXZ cell = SpatialGrid__GetCellBounds(self, x, z);
                    if (self->zones.Get(i)->IntersectsRect(cell)) {
                        int k = SpatialGrid__GetCellIndex(self, x, z);
                        if (self->table[k] == 0) {
                            self->table[k] = &self->cells[next];
                            next++;
                            SpatialGrid__InitCellList(self->table[k], self->lists + pos, counts[k]);
                            pos += counts[k];
                        }
                        SpatialGrid__AddToCellList(self->table[k], self->zones.Get(i));
                        int n = self->table[k]->count + self->everywhere->count;
                        if (n > self->maxZones) self->maxZones = n;
                    }
                }
            }
        }
    }
    if (counts) delete[] counts;
    DebugPrintf("ZoneGrid %dx%d used %d bytes.\n", self->countZ, self->countX, bytes);
    self->built = 1;
    return 1;
}

// Number of zones.
int SpatialGrid__GetZoneCount(ZoneGrid* self) { return self->zones.Count(); }

// Zone i, 0 if there is no such zone.
Zone* SpatialGrid__GetZone(ZoneGrid* self, int i)
{
    if (i < 0 || i >= self->zones.Count()) return 0;
    return self->zones.Get(i);
}

// The largest number of zones that a search can find.
int SpatialGrid__GetMaxZones(ZoneGrid* self) { return self->maxZones; }

// Writes the zones that contain the point to out, at most max, sorted by id if sort is set. The result is their number; 0 outside of
// the grid.
int SpatialGrid__FindZones(ZoneGrid* self, const Vec3f* p, GP(Zone)* out, int max, int sort)
{
    if (!self->built) SpatialGrid__Build(self);
    S32 x, z;
    if (!SpatialGrid__GetCell(self, p, &x, &z)) return 0;
    int n = 0;
    int i;
    for (i = 0; i < Count(self->everywhere) && n != max; i++) {
        Zone* zone = self->everywhere->zones[i];
        if (zone->Contains(*p)) out[n++] = zone;
    }
    ZoneCell* cell = self->table[SpatialGrid__GetCellIndex(self, x, z)];
    if (cell) {
        for (i = 0; i < cell->count && n != max; i++) {
            Zone* zone = cell->zones[i];
            if (zone->Contains(*p)) out[n++] = zone;
        }
        if (sort) SortZones(out, n, sizeof(GP(Zone)), Zone__CompareIds);
    }
    return n;
}

// Compares two zones by id, for qsort.
int Zone__CompareIds(GP(Zone)* a, GP(Zone)* b) { return (*a)->Id() - (*b)->Id(); }

// The cell that the point is in; 0 outside of the grid.
int SpatialGrid__GetCell(ZoneGrid* self, const Vec3f* p, S32* x, S32* z)
{
    float dx = p->x - self->rect.minX;
    float fx = dx * self->invCellSize;
    float dz = p->z - self->rect.minZ;
    int ix = (int)fx;
    *x = ix;
    if (ix < 0 || ix >= self->countX) return 0;
    int iz = (int)(dz * self->invCellSize);
    *z = iz;
    if (iz < 0 || iz >= self->countZ) return 0;
    return 1;
}

// The cell that is nearest to the point.
void SpatialGrid__GetClampedCell(ZoneGrid* self, float px, float pz, S32* x, S32* z)
{
    float fx = (px - self->rect.minX) * self->invCellSize;
    float dz = pz - self->rect.minZ;
    int ix = (int)fx;
    *x = ix;
    if (ix < 0) *x = 0;
    else if (ix >= self->countX) *x = self->countX - 1;
    int iz = (int)(dz * self->invCellSize);
    *z = iz;
    if (iz < 0) *z = 0;
    else if (iz >= self->countZ) *z = self->countZ - 1;
}

// The rectangle of a cell.
RectXZ SpatialGrid__GetCellBounds(ZoneGrid* self, int x, int z) return r;
{
    float size = self->cellSize;
    float minX = (float)x * size + self->rect.minX;
    float minZ = (float)z * size + self->rect.minZ;
    r.minX = minX;
    r.minZ = minZ;
    r.maxX = minX + size;
    r.maxZ = minZ + size;
}

// The cells that the rectangle touches.
void SpatialGrid__GetCellRange(ZoneGrid* self, const RectXZ* rect, S32* x0, S32* z0, S32* x1, S32* z1)
{
    SpatialGrid__GetClampedCell(self, rect->minX, rect->minZ, x0, z0);
    SpatialGrid__GetClampedCell(self, rect->maxX, rect->maxZ, x1, z1);
}

// Whether a zone with this rectangle goes into the list that every search visits: it covers at least half of the area of the grid, or it
// lies outside of the grid.
int SpatialGrid__IsBoundsInCell(ZoneGrid* self, const RectXZ* rect)
{
    int result = 0;
    const RectXZ& grid = self->rect;
    float area = rect->Width() * rect->Depth();
    if (area >= grid.Width() * grid.Depth() * 0.5f) {
        result = 1;
    } else {
        int touches = 0;
        if (!(rect->maxX < grid.minX) && !(rect->minX > grid.maxX) && !(rect->minZ > grid.maxZ)) touches = rect->maxZ >= grid.minZ;
        if (!touches) result = 1;
    }
    return result;
}

// Gives the cell an empty list with room for count zones.
void SpatialGrid__InitCellList(ZoneCell* cell, GP(Zone)* zones, int count)
{
    cell->zones = zones;
    cell->count = count;
    for (int i = 0; i < cell->count; i++) cell->zones[i] = 0;
}

// Destructor of ZoneSphere.
void ZoneSphere__dtor(ZoneSphere* self, int flags)
{
    OFF(void*, self, 4) = Zone__vtable;
    if (flags & 1) delete (char*)self;
}

// Destructor of ZoneBox.
void ZoneBox__dtor(ZoneBox* self, int flags)
{
    OFF(void*, self, 4) = Zone__vtable;
    if (flags & 1) delete (char*)self;
}

// The shape of a volume. (CollisionVolume::GetCollisionShape; written as a member it would put the vtable into this file.)
ObbShape* CollisionVolume__GetShape(CollisionVolume* self) { return &self->box; }

// Whether the circle of the sphere touches the segment on the ground plane.
int ZoneSphere__IntersectsSegmentXZ(const ZoneSphere* self, float x0, float z0, float x1, float z1)
{
    // The segment is start + t * dir; its distance from the centre is the radius where a t^2 + 2 b t + c is 0.
    float dirZ = z1 - z0;
    float dirX = x1 - x0;
    float startZ = z0 - self->center.z;
    float startX = x0 - self->center.x;
    float c = startX * startX + startZ * startZ - self->radius * self->radius;
    float b = startX * dirX + startZ * dirZ;
    float a = dirX * dirX + dirZ * dirZ;
    float disc = b * b - a * c;
    if (disc < 0.0f) return 0;
    if (b >= 0.0f) return b * b <= disc;
    float s = a + b;
    int touches = 0;
    if (s >= 0.0f || s * s <= disc) touches = 1;
    return touches;
}

// Index of a cell in ZoneGrid::table.
int SpatialGrid__GetCellIndex(ZoneGrid* self, int x, int z) { return z * self->countX + x; }

// Puts the zone into the first free place of the list.
void SpatialGrid__AddToCellList(ZoneCell* cell, Zone* zone)
{
    for (int i = 0; i < cell->count; i++) {
        if (cell->zones[i] == 0) {
            cell->zones[i] = zone;
            return;
        }
    }
}
}
