// Water surfaces (WaterMesh): creation, baked shadows, settings, per-frame animation and segment tests.
#define OWNS_802DF6A0
#include "game/functions.h"
#include "game/lodbounds.h"
#include "game/query.h"
#include "game/water.h"

inline RenderEffect::~RenderEffect() {}
inline RenderBounds::~RenderBounds() {}

// Nearest hit of a segment with a water surface.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    WaterMesh* mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

// Size of a Material with six stages, without padding at its end.
enum { kMaterialSize = 6 + 6 * sizeof(MaterialStage) };

// WaterCellChange::mask
enum {
    kCellChange_Fixed = 1,
    kCellChange_Pos = 2,
    kCellChange_Stiffness = 4,
    kCellChange_Color = 8,
    kCellChange_Shadow = 0x10
};

extern "C" {
extern S32 lbl_803D6A94[];          // number of the current frame
extern char lbl_803E3BFC[];         // state of the noise generator
extern const F32 kTwoPi asm("lbl_80406F6C");    // the code needs it const, math/geom.h has it as a variable
float floorf(float);
float fmodf(float, float);

int WaterMesh__TryGetCell(WaterMesh* self, int x, int y, WaterCellChange* change);
Vec3f WaterMesh__GetCellWorldPos(WaterMesh* self, int x, int y);
int WaterMesh__IsPointInCell(WaterMesh* self, const Segment* seg, int x, int y, WaterHit* hit);
int WaterMesh__CastSegmentTriangle(WaterMesh* self, const Segment* seg, const Vec3f* a, const Vec3f* b, const Vec3f* c, WaterHit* hit);
int WaterMesh__InitColumns(WaterMesh* self, int xa, int xb);
int WaterMesh__CreateInstance(WaterMesh* self, int isSeeThru, int isVisible);
void WaterMesh__FillVertexColors(WaterMesh* self, Color* color);
void WaterMesh__InitCells(WaterMesh* self);
}

static inline WaterCell* GetCell(WaterMesh* self, int x, int y) { return (WaterCell*)WaterMesh__GetCell(self, x, y); }

extern "C" {
// Spreads the surface between the two paths of its settings; 0 if one is missing.
int WaterPathMesh__BindPath(CWaterMgr* self, WaterPathMesh* mesh, WaterSurfaceDef* def)
{
    char* paths = GetPathMgr((char*)self);
    if (!paths) return 0;
    int a = PathManager__FindPath(paths, def->sidePathA, -1);
    int b = PathManager__FindPath(paths, def->sidePathB, -1);
    if (!a || !b) return 0;
    return WaterPathMesh__SpreadBetweenPaths(mesh, (void*)a, (void*)b);
}
}

// Line query of the two functions below: CQueryLine, RayShape and CCollisionMgr::Find with the vtable pointers as plain
// members. The classes of game/query.h give other code in these loops.
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
struct LineRay : CollisionShape {
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    CollisionPair* hit;
    S32 active;

    LineRay()
    {
        type = kShapeRay;
        start.Zero();
        dir.Set(1.0f, 0.0f, 0.0f);
        Bits f;
        f.v = 0;
        f.Set2(kRayHitBoth, kRaySideMask);
        f.Set2(kRaySegment, kRayRangeMask);
        f.Set2(kRayAll, kRayModeMask);
        flags = f;
        active = 0;
        t0 = 0.0f;
        t1 = 1.0f;
    }
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    void SetMode(U32 k)
    {
        flags.v &= ~kRayModeMask;
        flags.v |= k & kRayModeMask;
    }
};
struct LineQueryEntity {
    TypeId type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    CActor* ignoreActor;
    void* shape;
    char* vtable;

    void SetIgnored(CActor* actor, int select) { selectShape = select; ignoreActor = actor; }
    LineQueryEntity(const TypeId& id)
    {
        vtable = CStageEntity__vtable;
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        SetIgnored(0, 1);
        shape = 0;
    }
};
struct LineQueryShape {
    char* vtable;
    LineRay* shape;
    LineQueryShape() { vtable = lbl_80344E68; shape = 0; }
    void SetShape(LineRay* s) { shape = s; }
};
struct LineQueryMark {
    PooledObject* node;
    PoolMark* prev;
    PoolMark* next;
    S32 top, last;
    LineQueryMark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
};
struct LineQueryHead : LineQueryEntity {
    LineQueryHead(const TypeId& id) : LineQueryEntity(id) { vtable = CQuery__vtable; }
};
struct LineQueryBase : LineQueryHead {
    S32 ownShape;
    LineQueryShape single;
    IgnoreList* ignored;
    S32 ownsIgnored;
    LineQueryMark mark;

    LineQueryBase(const TypeId& id) : LineQueryHead(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    int IgnoresNone() const { return ignored == 0; }
    void ApplyIgnored()
    {
        if (IgnoresNone()) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
};
struct LineQueryTyped : LineQueryBase {
    LineQueryTyped(const TypeId& id) : LineQueryBase(id) { vtable = lbl_80384B70; }
};
struct LineQuery : LineQueryTyped {
    LineRay ray;

    LineQuery(const TypeId& id = kClass_64000000[0]) : LineQueryTyped(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
    }
    ~LineQuery();       // CastQuery__dtor_a
};
SIZE_CHECK(LineQuery, 0x90);
struct LineQueryResult {
    MarkPool* pool;
    S32 prev, self, end;
    char* vtable;
    Contact* items;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    LineQueryResult(MarkPool* p) { pool = p; vtable = lbl_80344E50; items = 0; }
    int IsEmpty() const { return items == 0; }
};
SIZE_CHECK(LineQueryResult, 0x18);
static inline LineQueryResult* NewResult(MarkPool* p)
{
    if (p) return new (p) LineQueryResult(p);
    return new LineQueryResult(p);
}
static inline LineQueryResult* Find(CCollisionMgr* world, LineQuery* query)
{
    MarkPool* p = &world->pool;
    LineQueryResult* n = NewResult(p);
    if (!n) return 0;
    world->Cast((PooledListChunk*)n, p, (CStageEntity*)query);
    if (n->IsEmpty()) {
        PoolDelete((PooledObject*)n);
        n = 0;
    }
    return n;
}

static inline float Mix(float a, float b, float t) { return (b - a) * t + a; }
static inline Color MixColors(const S32* a, const S32* b, float t)
{
    t = Clamp(t, 0.0f, 1.0f);
    float red = Mix(a[0], b[0], t), green = Mix(a[1], b[1], t), blue = Mix(a[2], b[2], t), alpha = Mix(a[3], b[3], t);
    Color c;
    c.Set((int)red, (int)green, (int)blue, (int)alpha);
    return c;
}

extern "C" {
// Bakes shadows into the vertex colours. A cell with something up to 10 units above it gets the shadow colour. Then a
// segment towards the light gives a colour between shadow and default by the distance of the hit; a hit in the nearer half
// marks the cell as shadowed.
void Water__BakeShadows(CWaterMgr* self, WaterMesh* mesh, WaterSurfaceDef* def)
{
    WaterCellChange change;
    Vec3f up(0.0f, 1.0f, 0.0f);
    up *= 10.0f;
    Vec3f toLight = def->shadowLightSource;
    toLight.y *= def->shadowLightYFactor;
    NormFast(toLight);
    toLight *= def->shadowTestD;
    VertexBufferRef__BeginWrite(&mesh->vertices);
    for (int y = 0; y < mesh->yPoints; y++) {
        for (int x = 0; x < mesh->xPoints; x++) {
            gCollision->pool.Rewind();
            LineQuery query;
            query.includeMask = kLayerC0000000;
            LineRay& ray = query.ray;
            ray.SetMode(kRayAny);
            Vec3f pos = WaterMesh__GetCellWorldPos(mesh, x, y);
            ray.Set(pos, up);
            if (Find(gCollision, &query)) {
                change.mask = kCellChange_Color;
                change.color = MixColors(def->shadowColor, def->defaultVertexColor, 0.0f);
                WaterMesh__TryGetCell(mesh, x, y, &change);
            }
            ray.SetMode(kRayNearest);
            query.ray.dir = toLight;
            if (Find(gCollision, &query)) {
                float t = ray.t / def->shadowTestD;
                Color color = MixColors(def->shadowColor, def->defaultVertexColor, t);
                change.mask = kCellChange_Color;
                change.color = color;
                if (t < 0.5f) {
                    change.shadow = 1;
                    change.mask = kCellChange_Color | kCellChange_Shadow;
                }
                WaterMesh__TryGetCell(mesh, x, y, &change);
            }
        }
    }
    VertexBufferRef__Flush(&mesh->vertices);
}

// Stops the waves of every cell that has something up to 1.5 units above it.
void Water__AutoFindSurfaces(CWaterMgr* self, WaterMesh* mesh)
{
    WaterCellChange change;
    change.mask = kCellChange_Stiffness;
    change.stiffness = 0.0f;
    Vec3f up(0.0f, 1.0f, 0.0f);
    up *= 1.5f;
    VertexBufferRef__BeginWrite(&mesh->vertices);
    for (int y = 0; y < mesh->yPoints; y++) {
        for (int x = 0; x < mesh->xPoints; x++) {
            gCollision->pool.Rewind();
            LineQuery query;
            query.includeMask = kLayerC0000000;
            LineRay& ray = query.ray;
            ray.SetMode(kRayAny);
            Vec3f pos = WaterMesh__GetCellWorldPos(mesh, x, y);
            ray.Set(pos, up);
            if (Find(gCollision, &query)) WaterMesh__TryGetCell(mesh, x, y, &change);
        }
    }
    VertexBufferRef__Flush(&mesh->vertices);
}
}

WaterMesh::WaterMesh()
{
    float zero = 0.0f;
    cells = 0;
    instance = 0;
    instanceInfo = 0;
    material = 0;
    stageCount = 0;
    geometryAnimateLOD = zero;
    textureAnimateLOD = zero;
    nothingLOD = zero;
    normals = 0;
    lighting = 0;
    needView = 0;
    needNormals = 0;
    levelSpeed = zero;
    targetLevel = zero;
    bumpMap = 0;
    level = zero;
    for (int i = 0; i < 6; i++) memset(&layers[i], 0, sizeof(WaterMeshLayer));
    physics = 0;
    ProcModel__AllocateGeometry(&model, 0);
    pool = -1;
    flags = 0;
    layerCount = 0;
    updated = 0;
}

WaterMesh::~WaterMesh()
{
    if (instance) SceneMgr__DetachInstance(instance, 0);
    if (cells) delete[] (char*)cells;
    if (normals) delete[] normals;
    if (instance) {
        if (instance->colors[0]) MemFree(instance->colors[0]);
    }
    if (instanceInfo) MemFree(instanceInfo);
    if (instance) MemFree(instance);
    if (material) MemFree(material);
}

// Rectangle in x and z that cuts segments. Each end is in one of nine regions; for each pair of them a table has the
// method that finds the two ends of the part inside, or none.
struct ClipRect {
    F32 minX, minZ, maxX, maxZ;

    typedef int (ClipRect::*ClipMethod)(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);

    void Set(float x0, float z0, float x1, float z1) { minX = x0; minZ = z0; maxX = x1; maxZ = z1; }
    int Region(const Vec3f& p) const
    {
        int region = 0;
        if (p.x > maxX) region = 2;
        else if (p.x > minX) region = 1;
        if (p.z > maxZ) region += 6;
        else if (p.z > minZ) region += 3;
        return region;
    }
    int Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
};
extern ClipRect::ClipMethod lbl_803A6C10[9][9];
inline int ClipRect::Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    int regionA = Region(*a);
    int regionB = Region(*b);
    ClipMethod method = lbl_803A6C10[regionA][regionB];
    if (!method) return 0;
    if (regionA < regionB) return (this->*method)(a, b, outA, outB);
    return (this->*method)(b, a, outB, outA);
}

// WaterCell while it is made: the constructor of Vec2f runs for uv, but not for uvPhase.
struct NewWaterCell {
    Vec3f* positions[2];
    Vec3f* normals[2];
    Color* colors[2];
    Vec2f* texCoords[2][6];
    U32 flags;
    Vec3f pos;
    Vec2f uv[6];
    F32 phase[3];
    F32 uvPhase[6][2];
    Vec3f view;
    F32 height, step, vel, stiffness;

    NewWaterCell()
    {
        for (int i = 0; i < 2; i++) {
            positions[i] = 0;
            normals[i] = 0;
            colors[i] = 0;
            for (int j = 0; j < 6; j++) texCoords[i][j] = 0;
        }
        flags = 0;
    }
};
SIZE_CHECK(NewWaterCell, 0xE0);

extern "C" {
// Sets the base colour and the texture layers; 0 if the texture file is missing.
int WaterMesh__SetupMaterial(WaterMesh* self, Color* color, const char* textureFile, int count, WaterLayerParams* params)
{
    self->material = (Material*)MemAlloc(kMaterialSize, 8);
    memset(self->material, 0, kMaterialSize);
    self->stageCount = 0;
    self->material->color = color->Word();
    self->needView = 0;
    if (textureFile) {
        void* file = (void*)dblLoad(textureFile, 0, 0);
        if (!file) return 0;
        self->textures = (TextureSet*)dblFindSection(0x82, "1000", file, 0);
        if (!self->textures) return 0;
        self->material->count = count;
        self->stageCount = count;
        for (int i = 0; i < count; i++) {
            self->material->stages[i].texture = TextureSet__GetTexture(self->textures, params[i].textureIndex);
            self->material->stages[i].tevMode = params[i].tevMode;
            self->material->stages[i].blendMode = params[i].blendMode;
            self->material->stages[i].wrapS = 1;
            self->material->stages[i].wrapT = 1;
            self->material->stages[i].filter = params[i].filter;
            self->material->stages[i].flags = params[i].diffuseMap;
            if (i >= self->layerCount) {
                self->material->stages[i].wrapS = 0;
                self->material->stages[i].wrapT = 0;
            }
            self->layers[i].uWrap = params[i].uWrap;
            self->layers[i].vWrap = params[i].vWrap;
            self->layers[i].mapType = params[i].mapType;
            self->layers[i].coordMode = WaterMesh__ClampTextureCount(self, self->layers[i].mapType);
            if (self->layers[i].coordMode == 1) {
                self->needView = 1;
                self->needNormals = 1;
                if (self->layers[i].mapType != kWaterMap_Environment) {
                    self->layers[i].light = params[i].light;
                    NormFast(self->layers[i].light);
                    self->layers[i].localLight = self->layers[i].light;
                }
            } else if (self->layers[i].coordMode == 2) {
                self->layers[i].localLight.x = params[i].low;
                self->layers[i].localLight.y = params[i].high;
                self->layers[i].localLight.z = 0.5f / (self->layers[i].localLight.y - self->layers[i].localLight.x);
            } else if (self->layers[i].mapType == kWaterMap_Turbulence) {
                self->layers[i].localLight.x = params[i].low;
                self->layers[i].localLight.y = params[i].high;
            } else if (self->layers[i].mapType == kWaterMap_BumpMap) {
                self->bumpMap = 1;
                self->needNormals = 1;
                self->layers[i].light = params[i].light;
                NormFast(self->layers[i].light);
                self->layers[i].localLight = self->layers[i].light;
            }
        }
    }
    return 1;
}

// Builds the grid, its vertices and strips and the instance. xSize and ySize are the size of the whole grid; without a color
// the vertices are white. Needs the material of WaterMesh__SetupMaterial.
int WaterMesh__Create(WaterMesh* self, int xPoints, int yPoints, float xSize, float ySize, int lighting, int lockEdges,
                int wantVertexColors, int isSeeThru, int isVisible, Color* color)
{
    if (!self->material || xPoints <= 1 || yPoints <= 1) return 0;
    self->lighting = lighting;
    if (lighting) self->needNormals = 1;
    self->xPoints = xPoints;
    self->yPoints = yPoints;
    self->dx = xSize / (float)(xPoints - 1);
    self->dy = ySize / (float)(yPoints - 1);
    self->invDx = 1.0f / self->dx;
    self->invDy = 1.0f / self->dy;
    self->cells = (WaterCell*)new NewWaterCell[xPoints * yPoints];
    for (int i = 0; i < self->xPoints * self->yPoints; i++) self->cells[i].view.Zero();
    if (!self->cells) return 0;
    if (lockEdges) {
        for (int y = 0; y < self->yPoints; y++) {
            WaterCell* a = GetCell(self, 0, y);
            WaterCell* b = GetCell(self, self->xPoints - 1, y);
            a->flags |= kWaterCell_Fixed;
            b->flags |= kWaterCell_Fixed;
        }
        for (int x = 1; x < self->xPoints - 1; x++) {
            WaterCell* a = GetCell(self, x, 0);
            WaterCell* b = GetCell(self, x, self->yPoints - 1);
            a->flags |= kWaterCell_Fixed;
            b->flags |= kWaterCell_Fixed;
        }
    }
    S32 texCoordSizes[8] = { 0 };
    if (self->stageCount > 0) texCoordSizes[0] = 2;
    if (self->stageCount > 1) texCoordSizes[1] = 2;
    if (self->stageCount > 2) texCoordSizes[2] = 2;
    if (self->stageCount > 3) texCoordSizes[3] = 2;
    if (self->stageCount > 4) texCoordSizes[4] = 2;
    if (self->stageCount > 5) texCoordSizes[5] = 2;
    if (self->stageCount > 6) texCoordSizes[6] = 2;
    if (self->stageCount > 7) texCoordSizes[7] = 2;
    VertexBufferRef__Create(&self->vertices, self->yPoints * self->xPoints, 1, texCoordSizes);
    VertexBufferRef__BeginWrite(&self->vertices);
    int x, y, layer;
    for (x = 0; x < self->stageCount; x++) {
        MaterialStage& stage = self->material->stages[x];
        ProcModel__SetLayer(&self->model, x, (S16)stage.texture, stage.tevMode, stage.wrapS, stage.wrapT, stage.filter, stage.blendMode);
    }
    for (x = 0; x < self->xPoints; x++) {
        for (y = 0; y < self->yPoints; y++) {
            for (layer = 0; layer < self->stageCount; layer++) {
                Vec2f& uv = self->vertices.TexCoord(x + y * self->xPoints, layer);
                uv.x = 0.0f;
                uv.y = 0.0f;
            }
        }
    }
    ProcModel__SetVertices(&self->model, &self->vertices);
    S16* strip = new S16[self->xPoints * 2];
    for (y = 0; y < self->yPoints - 1; y++) {
        for (x = 0; x < self->xPoints; x++) {
            strip[x * 2] = x + y * self->xPoints;
            strip[x * 2 + 1] = x + (y + 1) * self->xPoints;
        }
        ProcModel__AddStrip(&self->model, strip, (U16)(self->xPoints * 2));
    }
    delete[] strip;
    int ok = 1;
    for (y = 0; y < self->xPoints - 1 && ok; y++)
        if (!WaterMesh__InitColumns(self, y, y + 1)) ok = 0;
    if (!ok) {
        delete[] (char*)self->cells;
        self->cells = 0;
        return 0;
    }
    if (!WaterMesh__CreateInstance(self, isSeeThru, isVisible)) return 0;
    Color white = { 0xff, 0xff, 0xff, 0xff };
    if (!color) color = &white;
    if (wantVertexColors || self->bumpMap) WaterMesh__FillVertexColors(self, color);
    WaterMesh__InitCells(self);
    // The clip rectangle is the grid, smaller by one step of the float format on every side.
    F32 minX = 0.0f, minY = 0.0f, maxX = self->dx * (float)(self->xPoints - 1), maxY = self->dy * (float)(self->yPoints - 1);
    ++*(S32*)&minX;
    ++*(S32*)&minY;
    --*(S32*)&maxX;
    --*(S32*)&maxY;
    self->hasClip = 1;
    ((ClipRect*)&self->clipMinX)->Set(minX, minY, maxX, maxY);
    self->worldBox = &self->instance->box;
    VertexBufferRef__Flush(&self->vertices);
    return 1;
}

// Switches the wave physics on (settings waveSpeed and viscosity, 0..1).
void WaterMesh__EnablePhysics(WaterMesh* self, float waveSpeed, float viscosity)
{
    self->physics = 1;
    waveSpeed = waveSpeed / self->dx;
    float stiffness = waveSpeed * waveSpeed;
    for (int y = 0; y < self->yPoints; y++) {
        for (int x = 0; x < self->xPoints; x++) {
            WaterCell* cell = GetCell(self, x, y);
            if (cell->flags & kWaterCell_Fixed) continue;
            cell->stiffness = stiffness;
        }
    }
    self->damping = 1.0f - Clamp(viscosity, 0.0f, 1.0f);
    if (self->instance) Matrix__InvertAffine(&self->instance->mtx, &self->inverse);
}

// Changes one cell; 0 if it is outside of the grid.
int WaterMesh__TryGetCell(WaterMesh* self, int x, int y, WaterCellChange* change)
{
    if (x < 0 || x >= self->xPoints || y < 0 || y >= self->yPoints) return 0;
    WaterCell* cell = GetCell(self, x, y);
    if (change->mask & kCellChange_Fixed) {
        if (change->fixed == 0) {
            cell->flags &= ~kWaterCell_Fixed;
        } else {
            cell->flags |= kWaterCell_Fixed;
            cell->stiffness = 0.0f;
        }
    }
    if (change->mask & kCellChange_Pos) {
        cell->pos = change->pos;
        self->vertices.Pos(x + y * self->xPoints) = cell->pos;
    }
    if (change->mask & kCellChange_Stiffness) cell->stiffness = change->stiffness * change->stiffness;
    if (change->mask & kCellChange_Color) self->vertices.Color(x + y * self->xPoints) = change->color.Word();
    if (change->mask & kCellChange_Shadow) {
        if (change->shadow) cell->flags |= kWaterCell_Shadow;
        else cell->flags &= ~kWaterCell_Shadow;
    }
    return 1;
}
}

// World bounds of an instance from the transformed box of its model.
static inline void UpdateBoundsFromBox(Instance* inst)
{
    if (inst->state & kInstanceEffect) {
        inst->effect->InitBounds(inst);
    } else {
        Model* model = inst->Lod(0.0f);
        if (model) {
            AABB__Transform(&model->box, &inst->box, &inst->mtx);
            inst->center = AABB__GetCenter(&inst->box);
            inst->radius = (inst->center - inst->box.lo).Ref().Length();
        }
    }
}

extern "C" {
// Bounds from the rest positions of the cells. The first cell is left out.
void WaterMesh__RecalcBounds(WaterMesh* self)
{
    Profiler__Start(PROFILE_ANIMATED_HEIGHT_FIELDS);
    AABB__SetEmpty(&self->box);
    for (int i = 1; i < self->xPoints * self->yPoints; i++) AABB__AddPoint(&self->box, &self->cells[i].pos);
    self->center = AABB__GetCenter(&self->box);
    self->radius = (self->center - self->box.lo).Length();
    self->instance->center = self->instance->mtx.Transform(self->center);
    UpdateBoundsFromBox(self->instance);
    Profiler__Stop(PROFILE_ANIMATED_HEIGHT_FIELDS);
}

// Places the surface in the world. localLight holds the light as it was given; light gets it in the space of the mesh.
void WaterMesh__SetTransform(WaterMesh* self, const Mtx44* mtx)
{
    if (!self->instance) return;
    self->instance->mtx = *mtx;
    Matrix__InvertAffine(&self->instance->mtx, &self->inverse);
    self->instance->UpdateBounds();
    for (int i = 0; i < self->stageCount; i++) {
        if (self->layers[i].coordMode == 1) self->layers[i].light = mtx->Unrotate(self->layers[i].localLight);
    }
}

void WaterMesh__SetLODDistances(WaterMesh* self, float geometryAnimateLOD, float textureAnimateLOD, float nothingLOD)
{
    self->geometryAnimateLOD = geometryAnimateLOD;
    self->textureAnimateLOD = textureAnimateLOD;
    self->nothingLOD = nothingLOD;
}
}

// The two fast noise types need a table with 0x80 values for one period.
static inline void SetSignal(WaterSignal* signal, int type, float freq, float amp)
{
    if (freq == 0.0f || amp == 0.0f) type = kWaterSignal_None;
    signal->amp = amp;
    signal->type = type;
    signal->freq = freq;
    if (type == kWaterSignal_FastNoise || type == kWaterSignal_FastSmoothNoise) NoiseTable__Fill(&signal->noise, freq, 0x80);
}

extern "C" {
void WaterMesh__SetHeightWave(WaterMesh* self, int type, float freq, float amp) { SetSignal(&self->wave, type, freq, amp); }

void WaterMesh__SetXYWaves(WaterMesh* self, int xType, float xFreq, float xAmp, float yFreq, float yAmp, int yType)
{
    SetSignal(&self->xSignal, xType, xFreq, xAmp);
    SetSignal(&self->ySignal, yType, yFreq, yAmp);
}

void WaterMesh__SetLayerWaves(WaterMesh* self, int layer, int uType, int vType, float uFreq, float uAmp, float vFreq, float vAmp)
{
    SetSignal(&self->layers[layer].uSignal, uType, uFreq, uAmp);
    SetSignal(&self->layers[layer].vSignal, vType, vFreq, vAmp);
}

void WaterMesh__SetLayerFlow(WaterMesh* self, int layer, float uFlow, float vFlow)
{
    self->layers[layer].uFlow = uFlow;
    self->layers[layer].vFlow = vFlow;
}

// Pushes the surface at a point of the world, if the physics is on and the point is in the box of the surface.
void WaterMesh__AddImpulseAt(WaterMesh* self, Vec3f* pos, float power)
{
    if (self->instance && self->physics) {
        if (self->instance->box.Contains(*pos)) {
            Vec3f local = self->inverse.TransformOnce(*pos);
            WaterMesh__AddImpulseBilinear(self, &local, power);
        }
    }
}
}

// Length and direction with more steps than in math/geom.h: WaterMesh__Update needs their exact number.
static inline float LengthSqRef(const Vec3f& v) { return (v * v).Ref().Ref().Ref().Sum(); }
static inline float SumRef(const Vec3f& v) { return v.Ref().Sum(); }
static inline float LengthSqSum(const Vec3f& v) { return SumRef((v * v).Ref()); }
static inline Vec3f Direction(const Vec3f& v)
{
    Vec3f r = v;
    float l = sqrtf(LengthSqSum(Self(r)));
    Self(r) *= 1.0f / l;
    return r;
}

static inline float NearestNoise(NoiseTable& noise, float t)
{
    t = fmodf(t, 1.0f);
    return noise.values[(int)(t * noise.last + 0.5f)];
}
static inline float SmoothNoise(NoiseTable& noise, float t)
{
    t = fmodf(t, 1.0f);
    float x = t * noise.last;
    float lo = floorf(x);
    float hi = floorf(x + 1.0f);
    float a = noise.values[(int)lo];
    float b = noise.values[(int)hi];
    return a + (b - a) * (x - lo);
}
static inline float Evaluate(WaterSignal& s, float time, float phase)
{
    switch (s.type) {
    case kWaterSignal_Sin: return s.amp * sinf(time * s.freq + phase);
    case kWaterSignal_Cos: return s.amp * cosf(time * s.freq + phase);
    case kWaterSignal_Noise:
        return s.amp * PerlinNoise__TileableNoise1(lbl_803E3BFC, fmodf(time * s.freq + phase, s.freq), s.freq);
    case kWaterSignal_FastNoise: return s.amp * NearestNoise(s.noise, time + phase);
    case kWaterSignal_FastSmoothNoise: return s.amp * SmoothNoise(s.noise, time + phase);
    }
    return 0.0f;
}
static inline float Offset(WaterSignal& s, float base, float time, float phase) { return base + Evaluate(s, time, phase); }
static inline void AddV(Vec2f& uv, float v) { uv.y += v; }
static inline void SetTexCoord(WaterCell* cell, int layer, const Vec2f& uv)
{
    for (int i = 0; i < 2; i++) if (cell->texCoords[i][layer]) *cell->texCoords[i][layer] = uv;
}
static inline void SetNormal(WaterCell* cell, const Vec3f& n)
{
    for (int i = 0; i < 2; i++) if (cell->normals[i]) *cell->normals[i] = n;
}
// Packs a normal into the vertex colours, for the bump map.
static inline void SetNormalColor(WaterCell* cell, const Vec3f& n)
{
    Vec3f one;
    Self(one).Set(1.0f, 1.0f, 1.0f);
    Vec3f v = (n + Self(one)) * 0.5f * 255.0f;
    Color c;
    c.r = (int)v.x;
    c.g = (int)v.y;
    c.b = (int)v.z;
    c.a = 0xff;
    for (int i = 0; i < 2; i++) if (cell->colors[i]) *cell->colors[i] = c;
}

extern "C" {
// Moves the surface by one frame, if it was drawn in this one: the water level, the flow of the layers, the positions
// of the cells near the camera, their texture coordinates and the normals. view is the view matrix.
void WaterMesh__Update(WaterMesh* self, float dt, Mtx44* view)
{
    if (!self->cells) return;
    if (self->flags & kWaterMesh_NoUpdate) return;
    if (self->instance->info->drawnFrame != lbl_803D6A94[0]) return;
    self->dt = dt;
    self->time += dt;
    Mtx44 mtx;
    mtx = self->instance->mtx;
    float height = mtx.m[3][1];
    if (self->level != self->targetLevel) {
        if (self->targetLevel < self->level) {
            float d = self->levelSpeed * dt;
            self->level -= d;
            height -= d;
            if (self->level < self->targetLevel) self->level = self->targetLevel;
        } else {
            float d = self->levelSpeed * dt;
            self->level += d;
            height += d;
            if (self->level > self->targetLevel) self->level = self->targetLevel;
        }
    }
    mtx.m[3][1] = height;
    self->instance->mtx = mtx;
    Vec3f viewPos;
    viewPos = view->Pos();
    Vec3f camera = view->Unrotate(viewPos);
    Negate(camera);
    Vec3f pos;
    pos = self->instance->mtx.Pos();
    (pos - camera).Length();        // not used
    Vec3f origin;
    origin = self->instance->mtx.Pos();
    Vec3f localCamera(self->instance->mtx.Unrotate(camera - origin));
    int updateNormals = 1;
    float time = gTime.prevTime;
    float frameTime = gTime.dt;
    if (self->physics) WaterMesh__StepPhysics(self);
    VertexBufferRef__BeginWrite(&self->vertices);
    float geometryDistSq = self->geometryAnimateLOD * self->geometryAnimateLOD;
    float textureDistSq = self->textureAnimateLOD * self->textureAnimateLOD;
    int x, y, k;
    for (int k = 0; k < self->stageCount; k++) {
        if (!(__builtin_fabsf(self->layers[k].uFlow) < 1e-7f)) {
            float t = self->layers[k].uTime;
            float period = 1.0f / self->layers[k].uFlow;
            t += frameTime;
            period = __builtin_fabsf(period);
            if (t > period) t -= period;
            self->layers[k].uTime = t;
        }
        if (!(__builtin_fabsf(self->layers[k].vFlow) < 1e-7f)) {
            float t = self->layers[k].vTime;
            float period = 1.0f / self->layers[k].vFlow;
            t += frameTime;
            period = __builtin_fabsf(period);
            if (t > period) t -= period;
            self->layers[k].vTime = t;
        }
    }
    for (y = 0; y < self->yPoints; y++) {
        for (x = 0; x < self->xPoints; x++) {
            WaterCell* cell = GetCell(self, x, y);
            float distSq = LengthSqRef(cell->pos - localCamera);
            int animateGeometry, animateTexture;
            if (self->updated) {
                animateGeometry = distSq < geometryDistSq;
                animateTexture = distSq < textureDistSq;
            } else {
                animateGeometry = 1;
                animateTexture = 1;
            }
            if (animateGeometry) {
                if (self->needView) cell->view = Direction(localCamera - self->vertices.Pos(x + y * self->xPoints));
                if ((cell->flags & kWaterCell_Fixed) == 0) {
                    Vec3f p = cell->pos;
                    if (self->xSignal.IsOn()) p.x = Offset(self->xSignal, p.x, time, cell->phase[0]);
                    if (self->ySignal.IsOn()) p.y = Offset(self->ySignal, p.y, time, cell->phase[1]);
                    if (self->wave.IsOn()) p.z = Offset(self->wave, p.z, time, cell->phase[2]);
                    p.z += cell->height;
                    self->vertices.Pos(x + y * self->xPoints) = p;
                }
            }
            if (animateTexture) {
                for (k = 0; k < self->stageCount; k++) {
                    Vec2f uv;
                    uv = cell->uv[k];
                    if (self->layers[k].uFlow != 0.0f) uv.x += self->layers[k].uFlow * self->layers[k].uTime;
                    if (self->layers[k].vFlow != 0.0f) AddV(uv, self->layers[k].vFlow * self->layers[k].vTime);
                    if (self->layers[k].mapType == kWaterMap_Specular)
                        WaterMesh__GetSpecularCoord(self, x, y, &localCamera, &self->layers[k], &uv.x);
                    else if (self->layers[k].mapType == kWaterMap_Environment)
                        WaterMesh__GetEnvironmentCoord((char*)self, cell, (char*)&localCamera, &self->layers[k], &uv.x);
                    else if (self->layers[k].mapType == kWaterMap_Turbulence)
                        WaterMesh__GetTurbulenceCoord((char*)self, (char*)cell, (char*)&self->layers[k], &uv.x);
                    else if (self->layers[k].coordMode == 2)
                        WaterMesh__GetHeightCoord(self, x, y, cell, &self->layers[k], &uv);
                    if (self->layers[k].uSignal.IsOn() || self->layers[k].vSignal.IsOn()) {
                        if (self->layers[k].uSignal.IsOn()) uv.x += Evaluate(self->layers[k].uSignal, time, (cell->uvPhase + k)->x);
                        if (self->layers[k].vSignal.IsOn()) uv.y += Evaluate(self->layers[k].vSignal, time, (cell->uvPhase + k)->y);
                    }
                    self->vertices.TexCoord(x + y * self->xPoints, k).Set(uv.x, uv.y);
                    SetTexCoord(cell, k, uv);
                }
            }
        }
    }
    if (updateNormals && self->needNormals) {
        for (y = 0; y < self->yPoints; y++) {
            for (x = 0; x < self->xPoints; x++) {
                WaterCell* cell = GetCell(self, x, y);
                if (cell->flags & kWaterCell_Fixed) continue;
                Vec3f normal = WaterMesh__ComputeNormal(self, x, y);
                SetNormal(cell, normal);
                if (self->bumpMap) SetNormalColor(cell, normal);
            }
        }
    }
    VertexBufferRef__Flush(&self->vertices);
    self->updated = 1;
}

// World position of a cell at rest, the origin for a cell outside of the grid.
Vec3f WaterMesh__GetCellWorldPos(WaterMesh* self, int x, int y)
{
    if (x < 0 || x >= self->xPoints || y < 0 || y >= self->yPoints) {
        Vec3f zero;
        zero.Zero();
        return zero;
    }
    WaterCell* cell = GetCell(self, x, y);
    return self->instance->mtx.Transform(cell->pos);
}
}

// Segment against a box, by separating axes.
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

// Nearest hit of a segment. The segment is cut at the edges of the grid, then the cells below it are tested. The flow is
// always 0: only a river has one.
int WaterMesh::CastSegment(const Segment* seg, void* result, Vec3f* flow)
{
    WaterHit* hit = (WaterHit*)result;
    if (!Touches(*seg, *worldBox)) return 0;
    Segment s;
    s.a = inverse.Transform(seg->a);
    s.b = inverse.Transform(seg->b);
    float t;
    // The grid lies in x and y, ClipRect works in x and z.
    t = Self(s.a).y; Self(s.a).y = Self(s.a).z; Self(s.a).z = t;
    t = s.b.y; s.b.y = s.b.z; s.b.z = t;
    Segment cut;
    if (!((ClipRect*)&clipMinX)->Clip(&s.a, &s.b, &cut.a, &cut.b)) return 0;
    t = cut.a.y; cut.a.y = cut.a.z; cut.a.z = t;
    t = cut.b.y; cut.b.y = cut.b.z; cut.b.z = t;
    if (cut.a.x > cut.b.x) { t = cut.a.x; cut.a.x = cut.b.x; cut.b.x = t; }
    if (cut.a.y > cut.b.y) { t = cut.a.y; cut.a.y = cut.b.y; cut.b.y = t; }
    int x0 = (int)(cut.a.x * invDx);
    int x1 = (int)(cut.b.x * invDx);
    int y0 = (int)(cut.a.y * invDy);
    int y1 = (int)(cut.b.y * invDy);
    if (x0 > 0) x0--;
    if (x1 < xPoints - 2) x1++;
    if (y0 > 0) y0--;
    if (y1 < yPoints - 2) y1++;
    hit->mesh = 0;
    hit->t = 10000.0f;
    VertexBufferRef__BeginWrite(&vertices);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (WaterMesh__IsPointInCell(this, &cut, x, y, hit)) hit->mesh = this;
    VertexBufferRef__Flush(&vertices);
    if (!hit->mesh) return 0;
    hit->pos = instance->mtx.Transform(hit->pos);
    hit->normal = instance->mtx.Rotate(hit->normal);
    if (flow) ZeroVec(*flow);
    return 1;
}

extern "C" {
// Segment in the space of the mesh against the two triangles between a cell and its neighbours.
int WaterMesh__IsPointInCell(WaterMesh* self, const Segment* seg, int x, int y, WaterHit* hit)
{
    Vec3f* corners[4];
    int width = self->xPoints;
    int row = x + y * width;
    int nextRow = x + (y + 1) * width;
    corners[0] = &self->vertices.Pos(row);
    corners[1] = &self->vertices.Pos(row + 1);
    corners[2] = &self->vertices.Pos(nextRow);
    corners[3] = &self->vertices.Pos(nextRow + 1);
    int found = 0;
    if (WaterMesh__CastSegmentTriangle(self, seg, corners[0], corners[1], corners[2], hit) ||
        WaterMesh__CastSegmentTriangle(self, seg, corners[1], corners[2], corners[3], hit)) found = 1;
    return found;
}
}

static inline Vec3f TriangleNormal(const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    Vec3f n = Cross(c - b, a - b);
    Self(n).Normalize();
    return n;
}
static inline bool HitPlane(const Segment* s, const Vec3f& a, const Vec3f& n, float* t, Vec3f* p)
{
    Vec3f d = s->b - s->a;
    float k = Dot(d.Ref(), n);
    if (__builtin_fabsf(k) < 1e-7f) return false;
    *t = Dot(a - s->a, n) / k;
    if (*t < 0.0f || *t > 1.0f) return false;
    *p = s->a + d.Ref() * *t;
    return true;
}
// Sign that tells on which side of the edge a -> b a point is.
static inline int EdgeSide(float bx, float by, float x, float y, float ax, float ay)
{
    float ex = bx - ax, ey = by - ay, dx = x - bx, dy = y - by;
    return Triangle__EdgeSign(ex * dy - ey * dx);
}
static inline int IsInsideXY(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    int ab = EdgeSide(b.x, b.y, p.x, p.y, a.x, a.y);
    int bc = EdgeSide(c.x, c.y, p.x, p.y, b.x, b.y);
    int ca = EdgeSide(a.x, a.y, p.x, p.y, c.x, c.y);
    return Triangle__IsInsideFromEdgeSigns(ab, bc, ca);
}

extern "C" {
// Segment against a triangle, whose inside is tested in x and y. Keeps the hit if it is nearer than hit->t.
int WaterMesh__CastSegmentTriangle(WaterMesh* self, const Segment* seg, const Vec3f* a, const Vec3f* b, const Vec3f* c, WaterHit* hit)
{
    Vec3f normal = TriangleNormal(*a, *b, *c);
    float t;
    Vec3f pos;
    if (HitPlane(seg, *a, normal, &t, &pos) && t < hit->t && IsInsideXY(*a, *b, *c, pos)) {
        hit->pos = pos;
        hit->normal = normal;
        hit->t = t;
        return 1;
    }
    return 0;
}
}

// Position of a cell in the flat grid.
static inline Vec4f GridPos(WaterMesh* self, int x, int y)
{
    Vec4f r((float)x * self->dx, (float)y * self->dy, 0.0f, 0.0f);
    return r;
}
// Returns the vector by value, as the original does.
static inline Vec3f SetXYZ(Vec3f& v, const Vec4f& p) { v.Set(p.x, p.y, p.z); return v; }

extern "C" {
// Puts the vertices of two columns in their places and, with lighting, joins the cells to their normals.
int WaterMesh__InitColumns(WaterMesh* self, int xa, int xb)
{
    Vec3f up(0.0f, 0.0f, 1.0f);
    for (int y = 0; y < self->yPoints; y++) {
        Vec4f p = GridPos(self, xa, y);
        WaterCell* a = &self->cells[xa + y * self->xPoints];
        WaterCell* b = &self->cells[xb + y * self->xPoints];
        SetXYZ(self->vertices.Pos(xa + y * self->xPoints), p);
        p = GridPos(self, xb, y);
        SetXYZ(self->vertices.Pos(xb + y * self->xPoints), p);
        if (self->lighting) {
            a->AddNormal(&self->vertices.Normal(xa + y * self->xPoints));
            b->AddNormal(&self->vertices.Normal(xb + y * self->xPoints));
            SetNormal(a, up);
            SetNormal(b, up);
        }
    }
    return 1;
}

// Creates the instance that draws the surface.
int WaterMesh__CreateInstance(WaterMesh* self, int isSeeThru, int isVisible)
{
    self->instance = (Instance*)MemAlloc(sizeof(Instance), 8);
    self->instanceInfo = (InstanceInfo*)MemAlloc(sizeof(InstanceInfo), 8);
    self->box.lo.Set(0.0f, 0.0f, -1.0f);
    self->box.hi.Set((float)self->xPoints * self->dx, (float)self->yPoints * self->dy, 1.0f);
    self->center = AABB__GetCenter(&self->box);
    self->radius = Max((float)self->xPoints * self->dx, (float)self->yPoints * self->dy);
    Instance__InitFromEffect(self, self->instance, self->instanceInfo, 1);
    self->instance->state |= 1;
    self->instance->flags |= 0x2000;
    if (isSeeThru) {
        self->instance->flags |= 8;
        self->instance->state |= 0x80 | kInstanceNoZWrite;
        self->instance->flags |= 0x400;
    }
    if (!isVisible) self->instance->flags |= kInstanceHidden;
    if (!self->lighting) self->instance->flags |= 0x80;
    self->instance->mtx.SetIdentity();
    UpdateBoundsFromBox(self->instance);
    return 1;
}

// Gives all vertices one colour.
void WaterMesh__FillVertexColors(WaterMesh* self, Color* color)
{
    Color c = *color;
    for (int y = 0; y < self->yPoints; y++)
        for (int x = 0; x < self->xPoints; x++) self->vertices.SetColor(x + y * self->xPoints, c.Word());
}
}

// 0..1
static inline float Random() { return (float)(int)(U16)rand() * (1.0f / 65535.0f); }
static inline void SetX(Vec2f& v, float x) { v.x = x; }
static inline void SetY(Vec2f& v, float y) { v.y = y; }
// Texture coordinates of a cell at rest, 0 in the middle of the grid.
static inline Vec2f RestTexCoord(WaterMesh* self, int x, int y, int layer)
{
    Vec2f r;
    float u = (float)x / (float)(self->xPoints - 1) * self->layers[layer].uWrap - self->layers[layer].uWrap * 0.5f;
    float v = (float)y / (float)(self->yPoints - 1) * self->layers[layer].vWrap - self->layers[layer].vWrap * 0.5f;
    r.x = u;
    r.y = v;
    return r;
}

extern "C" {
// Puts all cells at rest, with random phases. If the layers need normals that are not in the vertices, the mesh gets
// an array for them.
void WaterMesh__InitCells(WaterMesh* self)
{
    Vec3f up(0.0f, 0.0f, 1.0f);
    int nextNormal;
    if (self->needNormals && !self->lighting) {
        self->normals = new Vec3f[self->xPoints * self->yPoints];
        nextNormal = 0;
    }
    for (int y = 0; y < self->yPoints; y++) {
        for (int x = 0; x < self->xPoints; x++) {
            WaterCell* cell = &self->cells[x + y * self->xPoints];
            Vec4f p = GridPos(self, x, y);
            cell->pos = *(Vec3f*)&p;
            ((Vec3f*)cell->phase)->Set(Random() * kTwoPi, Random() * kTwoPi, Random() * kTwoPi);
            cell->height = 0.0f;
            cell->step = 0.0f;
            cell->vel = 0.0f;
            cell->stiffness = 0.0f;
            for (int k = 0; k < self->stageCount; k++) {
                cell->uv[k] = RestTexCoord(self, x, y, k);
                SetX(cell->uvPhase[k], Random() * kTwoPi);
                SetY(cell->uvPhase[k], Random() * kTwoPi);
            }
            if (self->needNormals && !self->lighting) {
                cell->AddNormal(&self->normals[nextNormal++]);
                SetNormal(cell, up);
            }
        }
    }
}
}
