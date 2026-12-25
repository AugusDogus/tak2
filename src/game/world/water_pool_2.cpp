// Water pools: the physics grid of a cell, the pool itself (creation, update, segment tests, rings) and its settings.
#define OWNS_802FA7AC
#include "game/functions.h"
#include "game/camera.h"
#include "game/variables.h"
#include "game/water.h"

inline void* operator new(unsigned, void* p) { return p; }

// The headers give WaterRipple no destructor; deleting one calls it.
struct OwnedRipple : WaterRipple {
    ~OwnedRipple();                  // 0x803042D4
};

extern "C" {
extern const char lbl_8036E640[];    // vtable of WaterPoolFloater
extern char lbl_803E752C[];          // buffer for the names of settings, 100 characters

float SampleFloatMap(WaterPoolFloatMap* map, float x, float z) asm("Bilinear__SampleFloatGrid");
int AddWaterSurface(CWaterMgr* self, const WaterPoolDef* def, const char* name, int cellX, int cellZ) asm("Water__AddPoolSurface");
void WaterPoolSurface_Update(WaterPoolSurface* self, float dt, CCameraMgr* camera) asm("WaterPoolSurface__Update");

int BindByte(CConsole* self, const char* context, const char* name, U8* target, int hex, int flags, int isSigned,
             int changeEvent, EventHandler* listener) asm("VarInt8__Create");
int BindInt(CConsole* self, const char* context, const char* name, S32* target, int hex, int flags, int isSigned,
            int changeEvent, EventHandler* listener) asm("VarInt__Create");
int BindUInt(CConsole* self, const char* context, const char* name, S32* target, int hex, int flags, int isSigned,
             int changeEvent, EventHandler* listener) asm("VarInt32__Create");
int BindBool(CConsole* self, const char* context, const char* name, S32* target, int flags, int changeEvent,
             EventHandler* listener) asm("VarBool__Create");
int BindString(CConsole* self, const char* context, const char* name, char* target, int size, int flags, int changeEvent,
               EventHandler* listener) asm("VarString__Create");
int BindVector(CConsole* self, const char* context, const char* name, Vec3f* target, int normalize, int flags, int changeEvent,
               EventHandler* listener) asm("VarVector__Create");

int WaterPoolSurface__CastSegment(WaterPoolSurface* self, const Segment* seg, Vec3f* hit);
void WaterPoolSurface__SplatPhysicsHeight(WaterPoolSurface* self, const Vec3f* pos, float height);
void WaterCell__SetPhysicsHeight(WaterPoolSurface* self, int x, int z, float height);
int WaterPool__AddCell(WaterPool* self, int unused, const WaterPoolDef* def, const char* name, int cellX, int cellZ);
void WaterPoolDef__SetDefaults(WaterPoolDef* def);
int Water__ExecutePoolScript(const char* directory, const char* name, WaterPoolDef* def);
void WaterPoolDef__BindVariables(const char* section, WaterPoolDef* def);
char* Water__FormatLayerKey(const char* prefix, int i, const char* suffix);
char* Water__FormatCellKey(const char* prefix, int i, int j, const char* suffix);
void Water__JoinPath(const char* directory, const char* name, char* out);
void WaterPool__StepWaves(WaterPool* self, float dt);
void WaterPool__StepRipples(WaterPool* self, float dt);
}

static inline F32& ValueAt(WaterPoolFloatMap& map, int i) { return ((F32*)map.data)[i]; }

extern "C" {
// Sets the height of the physics grid around a point in world space, if the point is in the bounds of the cell.
void WaterPoolSurface__SetPhysicsHeightAt(WaterPoolSurface* self, Vec3f* pos, float height)
{
    if (self->usePhysics) {
        if (self->instance->box.Contains(*pos)) {
            Vec3f local = self->toLocal.TransformOnce(*pos);
            WaterPoolSurface__SplatPhysicsHeight(self, &local, height);
        }
    }
}

// Spreads a height over the four grid points around a point of the unit square.
void WaterPoolSurface__SplatPhysicsHeight(WaterPoolSurface* self, const Vec3f* pos, float height)
{
    float cells = (float)self->grid.cells;
    float x = pos->x * cells;
    float z = pos->z * cells;
    int x0 = (int)x, z0 = (int)z;
    int x1 = x0 + 1, z1 = z0 + 1;
    float fx = x - (float)x0;
    float fz = z - (float)z0;
    WaterCell__SetPhysicsHeight(self, x0, z0, height * (1.0f - fx) * (1.0f - fz));
    WaterCell__SetPhysicsHeight(self, x1, z0, height * fx * (1.0f - fz));
    WaterCell__SetPhysicsHeight(self, x0, z1, height * (1.0f - fx) * fz);
    WaterCell__SetPhysicsHeight(self, x1, z1, height * fx * fz);
}

// Sets a point of the physics grid. The points on the edge do not move.
void WaterCell__SetPhysicsHeight(WaterPoolSurface* self, int x, int z, float height)
{
    if (x <= 0) return;
    if (x >= self->grid.cells) return;
    if (z <= 0) return;
    if (z >= self->grid.cells) return;
    self->gridHeights[x + z * self->grid.width] = height;
}

// Starts without physics.
void WaterPoolSurface__ClearPhysics(WaterPoolSurface* self)
{
    self->gridHeights = 0;
    self->gridSteps = 0;
    self->gridVels = 0;
    self->gridScales = 0;
    self->usePhysics = 0;
}

// Height of a point of the physics grid, for a sum over neighbours: *count grows by 1 if the point exists.
float WaterPoolSurface__GetGridHeight(WaterPoolSurface* self, int x, int z, F32* count)
{
    if (x < 0 || x >= self->grid.width || z < 0 || z >= self->grid.width) return 0.0f;
    *count += 1.0f;
    return ValueAt(self->grid, x + z * self->grid.width);
}

// Height of the physics grid at a point of the unit square.
float WaterPoolSurface__SamplePhysicsHeight(WaterPoolSurface* self, float x, float z) { return SampleFloatMap(&self->grid, x, z); }

// Step of the physics grid: each point is drawn towards the mean of its neighbours one and two points away.
void WaterPoolSurface__StepPhysics(WaterPoolSurface* self, float dt)
{
    int x, z;
    int i = 0;
    for (z = 0; z < self->grid.width; z++) {
        for (x = 0; x < self->grid.width; x++) {
            F32 count = 0.0f;
            float sum = WaterPoolSurface__GetGridHeight(self, x - 2, z, &count)
                      + WaterPoolSurface__GetGridHeight(self, x, z - 2, &count)
                      + WaterPoolSurface__GetGridHeight(self, x + 2, z, &count)
                      + WaterPoolSurface__GetGridHeight(self, x, z + 2, &count)
                      + WaterPoolSurface__GetGridHeight(self, x - 1, z, &count)
                      + WaterPoolSurface__GetGridHeight(self, x, z - 1, &count)
                      + WaterPoolSurface__GetGridHeight(self, x + 1, z, &count)
                      + WaterPoolSurface__GetGridHeight(self, x, z + 1, &count);
            self->gridVels[i] += sum - count * self->gridHeights[i];
            self->gridVels[i] *= self->gridDamping;
            self->gridSteps[i] = self->gridVels[i] * dt;
            i++;
        }
    }
    i = 0;
    for (z = 0; z < self->grid.width; z++) {
        for (x = 0; x < self->grid.width; x++) {
            self->gridHeights[i] += self->gridScales[i] * self->gridVels[i] * dt;
            i++;
        }
    }
}

// Constructor of WaterPool. It owns its surfaces, ripples and waves, not the floaters.
WaterPool* WaterPool__Construct(WaterPool* self)
{
    new (&self->surfaces) RingRef<WaterPoolSurface>(8, 8, 1);
    new (&self->ripples) RingRef<WaterRipple>(10, 1, 1);
    new (&self->volume) WaterPoolVolume;
    new (&self->prevVolume) WaterPoolVolume;
    new (&self->waves) RingRef<WaterWaveGenerator>(4, 4, 1);
    for (int i = 0; i < 3; i++) new (&self->rings[i]) WaterRingHit;
    new (&self->floaters) RingRef<WaterPoolFloater>(1, 1, 0);
    self->waveDriftX = 0.0f;
    self->waveDriftZ = 0.0f;
    self->wakePoints = 0;
    self->level = self->targetLevel = self->levelSpeed = 0.0f;
    self->time = 0.0f;
    self->name = 0;
    return self;
}
}

// The part of a WaterPoolFloater that its destructor touches.
struct OwnedFloater {
    char unk_00[0x18];
    const char* vtable;
    ~OwnedFloater() { vtable = lbl_8036E640; }
};

static inline RingRef<OwnedRipple>& Ripples(WaterPool* self) { return (RingRef<OwnedRipple>&)self->ripples; }
template <class T> static inline void Destroy(RingRef<T>& list) { list.~RingRef<T>(); }

extern "C" {
// Destructor of WaterPool.
void WaterPool__Destroy(WaterPool* self, int flags)
{
    if (self->wakePoints) delete[] self->wakePoints;
    if (self->name) delete[] self->name;
    Destroy((RingRef<OwnedFloater>&)self->floaters);
    Destroy(self->waves);
    Destroy(Ripples(self));
    Destroy(self->surfaces);
    if (flags & 1) delete (char*)self;
}

// Frame update: moves the level towards its target, then steps the waves, the ripples, the wakes and the surfaces.
void WaterPool__Update(WaterPool* self, float dt, CCameraMgr* camera)
{
    unsigned count = self->surfaces.Count();
    self->time += dt;
    self->dt = dt;
    if (self->level != self->targetLevel) {
        if (self->targetLevel < self->level) {
            self->level -= self->levelSpeed * dt;
            if (self->level < self->targetLevel) self->level = self->targetLevel;
        } else {
            self->level += self->levelSpeed * dt;
            if (self->level > self->targetLevel) self->level = self->targetLevel;
        }
    }
    // prevVolume is the volume at the level of the water.
    self->prevVolume.box.lo = self->volume.box.lo;
    self->prevVolume.box.hi = self->volume.box.hi;
    self->prevVolume.radius = self->volume.radius;
    self->prevVolume.rot.Assign(self->volume.rot);
    self->prevVolume.pos = self->volume.pos;
    Vec3f& pos = self->prevVolume.pos;
    pos.y += self->level;
    WaterPool__StepWaves(self, dt);
    WaterPool__StepRipples(self, dt);
    WaterPool__UpdateFloaters(self);
    for (unsigned i = 0; i < count; i++) WaterPoolSurface_Update(self->surfaces.At(i), dt, camera);
}

// Sets a pool of one cell up from its settings file; 0 if that fails.
int WaterPool__InitFromFile(WaterPool* self, const char* directory, const char* name)
{
    WaterPoolDef def;
    WaterPoolDef__SetDefaults(&def);
    if (!Water__ExecutePoolScript(directory, name, &def)) return 0;
    def.angle = Rad(def.angle);
    return WaterPool__AddCell(self, 1, &def, name, -1, -1);
}

// Takes the place and the size of the cells from the settings and makes the water surface of one cell.
int WaterPool__AddCell(WaterPool* self, int unused, const WaterPoolDef* def, const char* name, int cellX, int cellZ)
{
    self->cellSizeX = def->cellSizeX;
    self->cellSizeZ = def->cellSizeZ;
    self->invCellSizeX = 1.0f / self->cellSizeX;
    self->invCellSizeZ = 1.0f / self->cellSizeZ;
    self->position = def->position;
    self->spriteFlowX = 0.0f;
    self->spriteFlowZ = 0.0f;
    self->angle = def->angle;
    AddWaterSurface(gWater, def, name, cellX, cellZ);
    return 1;
}

}

static inline void SetBox(WaterPoolVolume& volume, const Vec3f& lo, const Vec3f& hi)
{
    volume.box.lo = lo;
    volume.box.hi = hi;
    volume.radius = volume.box.hi.Length();
}
static inline void CopyBox(WaterPoolVolume& to, const WaterPoolVolume& from)
{
    to.box.lo = from.box.lo;
    to.box.hi = from.box.hi;
    to.radius = from.radius;
}

extern "C" {
// Sets a pool up from its settings: volume, frames, rings, noise, name and a water surface for each used cell. Always 1.
int WaterPool__Init(WaterPool* self, const WaterPoolDef* def, const char* name)
{
    int ok = 1;
    int i, j;
    self->cellSizeX = def->cellSizeX;
    self->cellSizeZ = def->cellSizeZ;
    self->invCellSizeX = 1.0f / self->cellSizeX;
    self->invCellSizeZ = 1.0f / self->cellSizeZ;
    self->position = def->position;
    self->angle = def->angle;
    float halfX = self->cellSizeX * 0.5f;
    float halfZ = self->cellSizeZ * 0.5f;
    self->spriteFlowX = -def->spriteFlowX * self->cellSizeX;
    self->spriteFlowZ = -def->spriteFlowZ * self->cellSizeZ;
    self->physicsForce = def->physicsForce;
    self->physicsTrailAffector = def->physicsTrailAffector;
    int cellsX = def->cellsX, cellsZ = def->cellsZ;
    Aabb box;
    Vec3f& half = box.hi;
    box.hi.x = (float)cellsX * halfX;
    half.y = 0.1f;
    box.hi.z = (float)cellsZ * halfZ;
    box.lo = -box.hi;
    Mtx44 turn;
    turn.SetRotY(self->angle);
    Mtx33* rot = &self->volume.rot;
    rot->Set(turn);
    {
        Vec3f offset = turn.Rotate(box.hi);
        Vec3f* center = &self->volume.pos;
        Vec3f* corner = &self->position;
        center->Set(corner->x + offset.x, corner->y, corner->z + offset.z);
    }
    SetBox(self->volume, box.lo, half);
    CopyBox(self->prevVolume, self->volume);
    self->prevVolume.rot.Assign(self->volume.rot);
    self->prevVolume.pos = self->volume.pos;
    self->wakePointCount = 0;
    for (i = 0; i < self->wakePointCount; i++) self->wakePoints[i].life = 0.0f;     // never runs
    self->ringAttack = def->ringAttack;
    self->ringSustain = def->ringSustain;
    self->ringRelease = def->ringRelease;
    self->ringGrowRate = def->ringGrowRate;
    self->ringWaveLength = def->ringWaveLength;
    self->ringWaveStartPosition = def->ringWaveStartPosition;
    self->ringWaveHeight = def->ringWaveHeight;
    self->ringEnd = def->unk_84C;
    self->ringWavePhaseShift = def->ringWavePhaseShift;
    for (i = 0; i < 3; i++)
        self->rings[i].time = -(self->ringAttack + self->ringSustain + self->ringRelease + 1.0f);
    Mtx44* world = &self->world;
    world->SetIdentity();
    world->PostScale(self->cellSizeX, 1.0f, self->cellSizeZ);
    world->RotateY(self->angle);
    world->SetPos(self->position);
    Mtx44* frame = &self->frame;
    frame->SetIdentity();
    frame->RotateY(self->angle);
    frame->SetPos(self->position);
    Matrix__InvertAffine(world, &self->invWorld);
    Matrix__InvertAffine(frame, &self->invFrame);
    for (i = 0; i < def->cellsX; i++) {
        for (j = 0; j < def->cellsZ; j++) {
            if (def->cells[i][j].inUse) ok = ok && WaterPool__AddCell(self, 1, def, name, i, j);
        }
    }
    self->noiseScale = def->noiseScale;
    self->noiseFrequency = def->noiseFrequency;
    self->name = new char[strlen(name) + 1];
    strcpy(self->name, name);
    return 1;
}

// Default settings: one cell, small wakes and rings, no noise.
void WaterPoolDef__SetDefaults(WaterPoolDef* def)
{
    int i, j, next;
    memset(def, 0, sizeof(WaterPoolDef));
    def->disableVisRegion = 0;
    def->cellsX = 1;
    def->cellsZ = 1;
    def->cellSizeX = 1.0f;
    def->cellSizeZ = 1.0f;
    def->subDivNodes = 127;
    def->maxSubDivDepth = 4;
    def->minSubDivDepth = 0;
    def->dampenSubDivisions = 0;
    def->shadowSubDivisions = 0;
    def->physicsSubDivisions = 0;
    def->physicsWaveSpeed = 0.5f;
    def->physicsElasticity = 0.9f;
    def->physicsForce = 1.0f;
    def->physicsTrailAffector = 0.0f;
    def->spriteFlowX = 0.0f;
    def->spriteFlowZ = 0.0f;
    def->noiseScale.y = 0.0f;
    def->useAniHF = 0;
    def->usePhysics = 0;
    def->isVisible = 1;
    def->wakePointCount = 0;
    def->wakeRadius = 0.0125f;
    def->wakeHeight = 0.125f;
    def->wakeLifetime = 0.25f;
    def->wakeForwardContribution = 0.25f;
    def->wakePerpendicularContribution = 1.0f;
    def->unk_820 = 0.2f;
    def->wakeTrailAffector = 0.325f;
    def->wakeDelay = 0.0f;
    def->ringAttack = 0.1f;
    def->ringSustain = 1.0f;
    def->ringRelease = 1.0f;
    def->ringGrowRate = 0.2f;
    def->ringWaveLength = 0.02f;
    def->ringWaveStartPosition = 0.1f;
    def->ringWaveHeight = 0.1f;
    def->unk_84C = 10.0f;
    def->ringWavePhaseShift = 3.14f;
    for (i = 0; i < 10; i = next) {
        next = i + 1;
        for (j = 0; j < 10; j++) {
            def->cells[i][j].inUse = 1;
            def->cells[i][j].receiveShadows = 0;
            def->cells[i][j].runPhysics = 1;
            def->cells[i][j].collides = 1;
            def->cells[i][j].clampN = 0;
            def->cells[i][j].clampS = 0;
            def->cells[i][j].clampE = 0;
            def->cells[i][j].clampW = 0;
            def->cells[i][j].scaleWaveOnDepth = 0;
            def->cells[i][j].slowWavesOnDepth = 0;
        }
    }
    for (int k = 0; k < 5; k++) {
        def->layers[k].textureIndex = k;
        def->layers[k].uWrap = 1.0f;
        def->layers[k].vWrap = 1.0f;
        def->layers[k].uFlowRate = 0.0f;
        def->layers[k].vFlowRate = 0.0f;
        def->layers[k].vertexAdj.Set(1.0f, 1.0f, 1.0f);
        def->layers[k].normalAdj.Set(0.0f, 1.0f, 0.0f);
        def->layers[k].opacityOverTime = 0.0f;
        def->layers[k].opacity = 1.0f;
        def->layers[k].fadeEdges = 0;
        def->layers[k].fadeCenter = 0;
        def->layers[k].fadeHeight = 0;
    }
}

// Reads the settings of a pool from the file `name`.var. The subdivisions are fixed, whatever the file says.
int Water__ExecutePoolScript(const char* directory, const char* name, WaterPoolDef* def)
{
    char path[0x100];
    WaterPoolDef__BindVariables(name, def);
    Water__JoinPath(directory, name, path);
    CmdCon__SetContextScriptPath(gConsole, (char*)name, path);
    int ok = CConsole__ExecVarFile(gConsole, (char*)name);
    CmdCon__RemoveContext(gConsole, (char*)name);
    def->dampenSubDivisions = 1;
    def->subDivNodes = 1;
    def->shadowSubDivisions = 0;
    def->physicsSubDivisions = 0;
    def->maxSubDivDepth = 0;
    return ok;
}

static inline CConsole* Console() { return gConsole; }
// Values whose name is the name of the field
#define BIND_BYTE(field) BindByte(Console(), section, #field, &def->field, 0, 0, 0, -1, 0)
#define BIND_BOOL(field) BindBool(Console(), section, #field, &def->field, 0, -1, 0)
#define BIND_FLOAT(field) CConsole__BindFloat(1.0f, Console(), section, #field, &def->field, 0, 0, -1, 0)
#define BIND_VECTOR(field) BindVector(Console(), section, #field, &def->field, 0, 0, -1, 0)
// cell_<i>_<j>_<field>
#define BIND_CELL(field) \
    BindByte(Console(), section, Water__FormatCellKey("cell_", i, j, "_" #field), &def->cells[i][j].field, 0, 0, 0, -1, 0)
// Layer<i>_<field>
#define LAYER_NAME(field) Water__FormatLayerKey("Layer", i, "_" #field)
#define BIND_LAYER_STRING(field) \
    BindString(Console(), section, LAYER_NAME(field), def->layers[i].field, sizeof(def->layers[i].field) - 1, 0, -1, 0)
#define BIND_LAYER_BOOL(field) BindBool(Console(), section, LAYER_NAME(field), &def->layers[i].field, 0, -1, 0)
#define BIND_LAYER_FLOAT(field) \
    CConsole__BindFloat(1.0f, Console(), section, LAYER_NAME(field), &def->layers[i].field, 0, 0, -1, 0)
#define BIND_LAYER_VECTOR(field) BindVector(Console(), section, LAYER_NAME(field), &def->layers[i].field, 0, 0, -1, 0)

// Binds the settings of a pool to console variables of the context `section`.
void WaterPoolDef__BindVariables(const char* section, WaterPoolDef* def)
{
    int i, j;
    BIND_BOOL(disableVisRegion);
    BIND_FLOAT(cellSizeX);
    BIND_FLOAT(cellSizeZ);
    BIND_BYTE(subDivNodes);
    BIND_BYTE(maxSubDivDepth);
    BIND_BYTE(minSubDivDepth);
    BIND_BYTE(dampenSubDivisions);
    BIND_BYTE(shadowSubDivisions);
    BIND_BYTE(physicsSubDivisions);
    BIND_FLOAT(physicsWaveSpeed);
    BIND_FLOAT(physicsElasticity);
    BIND_FLOAT(physicsForce);
    BIND_FLOAT(physicsTrailAffector);
    BIND_FLOAT(spriteFlowX);
    BIND_FLOAT(spriteFlowZ);
    BIND_BYTE(cellsX);
    BIND_BYTE(cellsZ);
    BIND_VECTOR(position);
    BIND_FLOAT(angle);
    BIND_BOOL(useAniHF);
    BIND_BOOL(usePhysics);
    BIND_BOOL(isVisible);
    BindUInt(Console(), section, "wakePointCount", &def->wakePointCount, 0, 0, 0, -1, 0);
    BIND_FLOAT(wakeRadius);
    BIND_FLOAT(wakeHeight);
    BIND_FLOAT(wakeLifetime);
    BIND_FLOAT(wakeForwardContribution);
    BIND_FLOAT(wakePerpendicularContribution);
    BIND_FLOAT(wakeTrailAffector);
    BIND_FLOAT(wakeDelay);
    BIND_FLOAT(ringAttack);
    BIND_FLOAT(ringSustain);
    BIND_FLOAT(ringRelease);
    BIND_FLOAT(ringGrowRate);
    BIND_FLOAT(ringWaveLength);
    BIND_FLOAT(ringWaveStartPosition);
    BIND_FLOAT(ringWaveHeight);
    BIND_FLOAT(ringWavePhaseShift);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            BIND_CELL(inUse);
            BIND_CELL(receiveShadows);
            BIND_CELL(runPhysics);
            BIND_CELL(collides);
            BIND_CELL(clampN);
            BIND_CELL(clampS);
            BIND_CELL(clampE);
            BIND_CELL(clampW);
            BIND_CELL(scaleWaveOnDepth);
            BIND_CELL(slowWavesOnDepth);
        }
    }
    BindString(Console(), section, "textureFile", def->textureFile, sizeof(def->textureFile) - 1, 0, -1, 0);
    for (i = 0; i < 5; i++) {
        BindInt(Console(), section, LAYER_NAME(textureIndex), &def->layers[i].textureIndex, 0, 0, 0, -1, 0);
        BIND_LAYER_STRING(method);
        BindByte(Console(), section, LAYER_NAME(pointsample), &def->layers[i].pointsample, 0, 0, 0, -1, 0);
        BIND_LAYER_STRING(blend);
        BIND_LAYER_STRING(mapType);
        BIND_LAYER_FLOAT(uWrap);
        BIND_LAYER_FLOAT(vWrap);
        BIND_LAYER_FLOAT(uFlowRate);
        BIND_LAYER_FLOAT(vFlowRate);
        BIND_LAYER_VECTOR(vertexAdj);
        BIND_LAYER_VECTOR(normalAdj);
        BIND_LAYER_VECTOR(light);
        BIND_LAYER_BOOL(fadeEdges);
        BIND_LAYER_BOOL(fadeCenter);
        BIND_LAYER_BOOL(fadeHeight);
        BIND_LAYER_FLOAT(opacityOverTime);
        BIND_LAYER_FLOAT(opacity);
    }
    BIND_VECTOR(noiseScale);
    BIND_FLOAT(noiseFrequency);
}

// Name of a setting of a layer, in a buffer that the next call uses again.
char* Water__FormatLayerKey(const char* prefix, int i, const char* suffix)
{
    sprintf(lbl_803E752C, "%s%d%s", prefix, i, suffix);
    return lbl_803E752C;
}

// Name of a setting of a cell, in the same buffer.
char* Water__FormatCellKey(const char* prefix, int i, int j, const char* suffix)
{
    sprintf(lbl_803E752C, "%s%d_%d%s", prefix, i, j, suffix);
    return lbl_803E752C;
}
}

// Cuts the part [enter, leave] of a line with the slab between two faces of a box that is centred at the origin; 0 if nothing is
// left. The faces are numbered axis * 2, + 1 for the positive side.
static inline void SetCut(S32& face, F32& at, int newFace, float newAt) { face = newFace; at = newAt; }
static inline int CutSlab(float dir, float start, float half, int axis, S32& enterFace, F32& enter, S32& leaveFace, F32& leave)
{
    if (!IsZero(dir, __builtin_fabsf(start) + half)) {
        float toLow = (start - half) / dir;
        float toHigh = (start + half) / dir;
        if (toLow <= toHigh) {
            if (toLow > leave || toHigh < enter) return 0;
            if (toLow > enter) SetCut(enterFace, enter, axis * 2, toLow);
            if (toHigh < leave) SetCut(leaveFace, leave, axis * 2 + 1, toHigh);
        } else {
            if (toHigh > leave || toLow < enter) return 0;
            if (toHigh > enter) SetCut(enterFace, enter, axis * 2 + 1, toHigh);
            if (toLow < leave) SetCut(leaveFace, leave, axis * 2, toLow);
        }
    } else {
        if (__builtin_fabsf(start) > half) return 0;
    }
    return 1;
}
static inline int CutBox(const Aabb& box, const Vec3f& dir, S32& enterFace, F32& enter, S32& leaveFace, F32& leave,
                         const Vec3f& start)
{
    if (CutSlab(dir.x, -start.x, box.Hi().x, 0, enterFace, enter, leaveFace, leave) &&
        CutSlab(dir.y, -start.y, box.Hi().y, 1, enterFace, enter, leaveFace, leave) &&
        CutSlab(dir.z, -start.z, box.Hi().z, 2, enterFace, enter, leaveFace, leave)) return 1;
    return 0;
}
// Whether the infinite line through a segment meets the volume.
static inline int MeetsVolume(const WaterPoolVolume& volume, const Vec3f& start, const Vec3f& dir)
{
    Vec3f localStart = MulRows(start - *volume.posRef, *volume.rotRef);
    Vec3f localDir = MulRows(dir, *volume.rotRef);
    S32 enterFace, leaveFace;
    F32 enter = -3.39e38f, leave = 3.39e38f;
    return CutBox(volume.box, localDir, enterFace, enter, leaveFace, leave, localStart);
}

extern "C" {
// First surface of the pool that a segment hits; 0 if there is none.
int WaterPool__CastSegment(WaterPool* self, const Segment* seg, Vec3f* hit)
{
    Vec3f v = seg->b - seg->a;       // the direction, then the hit
    if (MeetsVolume(self->prevVolume, seg->a, v)) {
        int count = self->surfaces.Count();
        for (int i = 0; i < count; i++) {
            if (WaterPoolSurface__CastSegment(self->surfaces.At(i), seg, &v)) {
                if (hit) *hit = v;
                return 1;
            }
        }
    }
    return 0;
}

// directory\name
void Water__JoinPath(const char* directory, const char* name, char* out)
{
    strcpy(out, directory);
    int length = strlen(out);
    if (length > 0 && out[length - 1] != '\\') strcat(out, "\\");
    strcat(out, name);
}

// Steps the wave generators and deletes those that have ended.
void WaterPool__StepWaves(WaterPool* self, float dt)
{
    float dx = self->waveDriftX * dt;
    float dz = self->waveDriftZ * dt;
    for (int i = self->waves.Count() - 1; i >= 0; i--) {
        WaterWaveGenerator* wave = self->waves.At(i);
        if (wave->Step(dt, dx, dz)) {
            self->waves.At(i);
            self->waves.Delete(i);
        }
    }
}

// Steps the ripples and deletes those whose time is up.
void WaterPool__StepRipples(WaterPool* self, float dt)
{
    for (int i = self->ripples.Count() - 1; i >= 0; i--) {
        WaterRipple* ripple = self->ripples.At(i);
        WaterRipple__Step(ripple, dt);
        if (ripple->timeLeft > 0.0f) {
            ripple->timeLeft -= dt;
            if (ripple->timeLeft <= 0.0f) Ripples(self).Delete(i);
        }
    }
}
}

static inline void SetPos(WaterRingHit& ring, const Vec3f& pos)
{
    float x = pos.x, z = pos.z;
    ring.x = x;
    ring.z = z;
}

extern "C" {
// Starts a ring at a point in world space, in the place of the oldest one.
void WaterPool__StartRing(WaterPool* self, Vec3f pos)
{
    int oldest = 0;
    for (int i = 1; i <= 2; i++) {
        if (self->rings[i].time < self->rings[oldest].time) oldest = i;
    }
    Vec3f local = self->InvWorld().Transform(pos);
    SetPos(self->rings[oldest], local);
    self->rings[oldest].time = self->time;
}
}

static inline float Distance(const WaterRingHit& ring, float x, float z)
{
    float dx = x - ring.x, dz = z - ring.z;
    return sqrtf(dx * dx + dz * dz);
}

extern "C" {
// Height of the rings at a point, whose place is given in cells. A ring is a band of cosine waves, highest in its middle, that
// moves outwards; it rises during ringAttack seconds, stays for ringSustain and falls during ringRelease.
float WaterPool__GetRingHeight(WaterPool* self, float time, float x, float z)
{
    float height = 0.0f;
    float releaseTime = self->ringAttack + self->ringSustain;
    float oldest = self->time - (releaseTime + self->ringRelease);
    for (int i = 0; i < 3; i++) {
        if (self->rings[i].time < oldest) continue;
        float age = self->time - self->rings[i].time;
        float strength;
        if (age < self->ringAttack) strength = age / self->ringAttack;
        else if (age < releaseTime) strength = 1.0f;
        else strength = 1.0f - (age - releaseTime) / self->ringRelease;
        float phase = Distance(self->rings[i], x, z);
        phase = (phase - self->ringGrowRate * age + self->ringWaveStartPosition) * (1.0f / self->ringWaveLength);
        if (phase < 0.0f || phase > self->ringEnd) continue;
        float edge = 1.0f - __builtin_fabsf(phase * (1.0f / self->ringEnd) * 2.0f - 1.0f);
        height += strength * (cosf(phase + self->ringWavePhaseShift) * edge * self->ringWaveHeight);
    }
    return height;
}
}
