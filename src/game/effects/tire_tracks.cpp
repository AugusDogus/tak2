// Tire tracks: the ribbons that wheels and the snowboard leave on the ground. A track is made of pieces of up to 16 pairs of
// points; the pieces come from one pool, and the oldest ones are used again when it runs out.
#include "game/functions.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/offset.h"

enum { kPairsPerPiece = 16 };
enum { kMaterialSize = 6 + sizeof(MaterialStage) };   // without padding at the end
#define kPairStep (1.0f / 15.0f)        // a piece has 15 segments between its 16 pairs

inline void* operator new(unsigned, void* p) { return p; }

extern "C" {
extern char RenderNode__vtable[];         // vtable of RenderNode
extern char TireTrackEffect__vtable[];         // vtable of TireTrackEffect
extern char PooledTireTrack__vtable[];         // vtable of PooledTireTrack
extern char RenderEffect__vtable[];         // vtable of RenderEffect

extern F32 gTireTrackPieceLength;                // length of a piece
extern F32 gTireTrackInvSegmentLength;                // 1 / length of a segment
extern F32 gTireTrackSegmentLength;                // length of a segment
extern F32 gTireTrackMinStepSq;                // square of the smallest movement that changes a track
extern F32 gTireTrackHeight;                // height above the ground
extern F32 kTireTrackPairStep;                // 1 / 15
extern F32 gTireTrackPairV[kPairsPerPiece];        // v of each pair
extern U16 gTireTrackIndices[2 * kPairsPerPiece];    // indices of the strip: 0, 1, 2...

void DrawModel(ProcModel* model, Instance* inst, const Mtx44* mtx, const Mtx44* view, float distance) asm("ProcModel__Draw");
}

__asm__(".set _._12TireTrackSet,TireTrackSet__Destroy");

// Tracks

extern "C" {
TireTrack* TireTrack__Construct(TireTrack* self, TireTrackSet* set)
{
    self->set = set;
    self->piece = 0;
    self->length = 0.0f;
    self->lastPos.Zero();
    self->halfWidth = 0.125f;
    return self;
}

// Sizes for all tracks: the length of a piece, the smallest movement that changes a track and the height above the ground.
void TireTrack__SetSizes(float length, float minStep, float height)
{
    gTireTrackMinStepSq = minStep * minStep;
    gTireTrackSegmentLength = length * kPairStep;
    gTireTrackHeight = height;
}

// Gives back the piece that the track is adding to.
void TireTrack__FreePiece(TireTrack* self)
{
    if (self->piece) {
        TireTrackSet__FreePiece(self->set, self->piece);
        self->piece = 0;
    }
}
}

// Writes a pair of points into a piece. The same as TireTrackEffect__SetPair, but inlined.
static inline void SetPair(TireTrackEffect* piece, int vertex, Vec3f* left, Vec3f* right, float length)
{
    VertexBufferRef__BeginWrite(&piece->vertices);
    piece->vertices.SetColor(vertex, piece->color);
    piece->vertices.SetColor(vertex + 1, piece->color);
    piece->vertices.SetPos(vertex, left->Ref());
    piece->vertices.SetPos(vertex + 1, *right);
    Vec2f a, b;
    a.x = 1.0f;
    b.x = 0.0f;
    a.y = length * gTireTrackInvSegmentLength * kTireTrackPairStep + gTireTrackPairV[vertex >> 1];
    b.y = a.x;                          // not a.y, as in the original
    piece->vertices.SetTexCoord(vertex, a);
    piece->vertices.SetTexCoord(vertex + 1, b);
    VertexBufferRef__Flush(&piece->vertices);
}
static inline void AddPair(TireTrackEffect* piece, Vec3f* left, Vec3f* right, float length)
{
    TireTrackEffect__SetPair(piece, piece->pairCount++ * 2, left, right, length);
}
static inline void GetEdges(TireTrack* track, const Vec3f* pos, const Vec3f* dir, Vec3f* left, Vec3f* right)
{
    TireTrack__GetEdges(track, pos, dir, left, right);
}
static inline void NewPiece(TireTrack* track)
{
    track->piece = TireTrackSet__NewPiece(track->set);
    track->piece->refs++;
}
static inline Vec3f UnitSum(const Vec3f& a, const Vec3f& b) { return Unit(a + b.Ref()); }
static inline void Lerp(const Vec3f& pos0, const Vec3f& pos1, const Vec3f& dir0, const Vec3f& dir1, float t, Vec3f* pos, Vec3f* dir)
{
    *pos = pos0 + (pos1 - pos0) * t;
    Vec3f turn = (dir1 - dir0) * t;
    *dir = UnitSum(dir0, turn);
}
// Macros: do/while (0) counts as a loop, which decides the register of the zero.
#define SET_LENGTH(track, v) do { (track)->length = (v); } while (0)
#define NEXT_PIECE(track, left, right, length) \
    do { (track)->piece->refs--; NewPiece(track); AddPair((track)->piece, left, right, length); } while (0)

extern "C" {
// Moves the end of a track to pos; dir is the direction of the movement and is made horizontal and of length 1. A pair of
// points is fixed after each segment, the last pair moves along. on = 0 ends the track.
void TireTrack__Update(TireTrack* self, const Vec3f* pos, Vec3f* dir, int on)
{
    if (!on) {
        if (self->piece) {
            self->piece->refs--;
            if (self->piece->pairCount == 1) TireTrackSet__FreePiece(self->set, self->piece);
            self->piece = 0;
        }
        return;
    }
    Vec3f d = *pos - self->lastPos;
    float distSq = LenSq(d);
    if (distSq < gTireTrackMinStepSq) return;
    float zero = 0.0f;
    dir->y = zero;
    if (Abs(LenSq(*dir)) < 1e-7f) return;
    NormFast(*dir);
    if (!self->piece) {
        NewPiece(self);
        Vec3f left, right;
        GetEdges(self, pos, dir, &left, &right);
        AddPair(self->piece, &left, &right, zero);
        self->lastPos = *pos;
        self->lastDir = *dir;
        SET_LENGTH(self, zero);
        return;
    }
    float before = self->length;
    self->length += sqrtf(distSq);
    while (self->length > gTireTrackSegmentLength) {
        float t = (gTireTrackSegmentLength - before) / (self->length - before);
        Vec3f p, n;
        Lerp(self->lastPos, *pos, self->lastDir, *dir, t, &p, &n);
        Vec3f left, right;
        GetEdges(self, &p, &n, &left, &right);
        AddPair(self->piece, &left, &right, gTireTrackSegmentLength);
        if (self->piece->pairCount == kPairsPerPiece) NEXT_PIECE(self, &left, &right, zero);
        self->length -= gTireTrackSegmentLength;
        self->lastPos = p;
        self->lastDir = n;
    }
    float length = self->length;
    Vec3f left, right;
    GetEdges(self, pos, dir, &left, &right);
    TireTrackEffect* piece = self->piece;
    if (piece->pairCount == 1) {
        AddPair(piece, &left, &right, length);
    } else {
        int last = piece->pairCount - 1;
        SetPair(piece, last << 1, &left, &right, length);
    }
    self->lastPos = *pos;
    self->lastDir = *dir;
}

// The two points of a track at pos: half the width to either side of dir, a little above the ground.
void TireTrack__GetEdges(TireTrack* self, const Vec3f* pos, const Vec3f* dir, Vec3f* left, Vec3f* right)
{
    float x = pos->x;
    left->Set(x + dir->z * self->halfWidth, pos->y + gTireTrackHeight, pos->z - dir->x * self->halfWidth);
    float dx = dir->x * self->halfWidth;
    float dz = dir->z * self->halfWidth;
    right->Set(pos->x - dz, pos->y + gTireTrackHeight, pos->z + dx);
}
}

// Pieces

// The constructor of RenderNode: an instance at the origin with a huge sphere, which is put into the scene.
static inline void ConstructRenderNode(RenderNode* node, const char* name)
{
    OFF(char*, node, 0) = RenderNode__vtable;
    node->instance = (Instance*)MemAlloc(sizeof(Instance), 8);
    node->instanceInfo = (InstanceInfo*)MemAlloc(sizeof(InstanceInfo), 8);
    Vec3f& lo = node->box.lo;
    int end = 0;
    strncpy(node->name, name, sizeof(node->name) - 1);
    node->name[sizeof(node->name) - 1] = end;
    node->center.Set(0.0f, 0.0f, 0.0f);
    node->radius = 100000.0f;
    lo = node->center - node->radius;
    node->box.hi = node->center + node->radius;
    Instance__InitFromEffect(node, node->instance, node->instanceInfo, 1);
    node->instance->flags |= 0x1408;
    node->instance->state |= 1;
    node->instance->mtx.SetIdentity();
    Instance__InitBounds(node->instance);
    SceneMgr__AttachInstance(node->instance, 0, 0);
}

extern "C" {
TireTrackEffect* TireTrackEffect__Construct(TireTrackEffect* self)
{
    ConstructRenderNode(self, "TireTrack");
    OFF(char*, self, 0) = TireTrackEffect__vtable;
    VertexBufferRef__ctor(&self->vertices);
    ProcModel__Construct(&self->model);
    self->refs = 0;
    self->busy = 0;
    self->pairCount = 0;
    U32 texCoordSizes[8];
    memset(texCoordSizes, 0, sizeof(texCoordSizes));
    texCoordSizes[0] = 2;
    VertexBufferRef__Create(&self->vertices, 2 * kPairsPerPiece, 1, texCoordSizes);
    ProcModel__AllocateGeometry(&self->model, 0);
    ProcModel__SetVertices(&self->model, &self->vertices);
    self->strip = -1;
    return self;
}

// Destructor, with those of RenderNode and RenderEffect.
void TireTrackEffect__Destroy(TireTrackEffect* self, int flags)
{
    OFF(char*, self, 0) = TireTrackEffect__vtable;
    ProcModel__Destroy(&self->model, 2);
    VertexBufferRef__dtor(&self->vertices, 2);
    OFF(char*, self, 0) = RenderNode__vtable;
    SceneMgr__DetachInstance(self->instance, 0);
    MemFree(self->instance);
    MemFree(self->instanceInfo);
    OFF(char*, self, 0) = RenderEffect__vtable;
    if (flags & 1) ::operator delete(self);
}

// Sizes for all tracks: how often the texture is repeated along a piece, and the length of a piece.
void TireTrackEffect__SetTextureRepeat(int repeats, float length)
{
    float step = kPairStep;
    float scale = repeats;
    gTireTrackPieceLength = length;
    gTireTrackInvSegmentLength = 1.0f / (length * step);
    for (int i = 0; i < kPairsPerPiece; i++) gTireTrackPairV[i] = (float)i * step * scale;
    for (int i = 0; i < 2 * kPairsPerPiece; i++) gTireTrackIndices[i] = i;
}
}

void TireTrackEffect::Draw(Instance* inst, const Mtx44* view, float distance)
{
    if (gTireTracks->enabled && pairCount > 1) {
        if (strip == -1) strip = ProcModel__AddStrip(&model, gTireTrackIndices, (U16)(pairCount * 2));
        else strip = ProcModel__ReplaceStrip(&model, strip, gTireTrackIndices, (U16)(pairCount * 2));
        DrawModel(&model, inst, view, &gViewMatrix, distance);
    }
}

extern "C" {
// Destructor of PooledTireTrack.
void PooledTireTrack__Destroy(PooledTireTrack* self, int flags)
{
    OFF(char*, self, 0) = PooledTireTrack__vtable;
    TireTrackEffect__Destroy(self, flags);
}

// Sets: the tracks with the same texture

// Constructor. name is the database with the texture.
TireTrackSet* TireTrackSet__Construct(TireTrackSet* self, TireTrackMgr* mgr, const char* name, float alpha)
{
    self->mgr = mgr;
    List<PooledTireTrack>* pieces = new (&self->pieces) List<PooledTireTrack>(1);
    self->name = new char[strlen(name) + 1];
    strcpy(self->name, name);
    int library = (int)dblLoad(name, 0, 0);
    self->library = library;
    TireTrackSet__InitMaterial(self, (void*)library, alpha);
    pieces->owns = 0;                   // the pieces belong to the pool
    return self;
}

// Destructor.
void TireTrackSet__Destroy(TireTrackSet* self, int flags)
{
    if (self->name) delete[] self->name;
    self->pieces.~List<PooledTireTrack>();
    if (flags & 1) ::operator delete(self);
}

// Takes a new piece from the pool and gives it the material of the set; 0 if there is none.
PooledTireTrack* TireTrackSet__NewPiece(TireTrackSet* self)
{
    PooledTireTrack* piece = TireTrackMgr__AllocPiece(self->mgr, self);
    if (piece) {
        ProcModel* model = &piece->model;
        model->SetTextures(self->textureSet, 0);
        Material* m = &self->material;
        ProcModel__SetLayer(model, 0, m->stages[0].texture, m->stages[0].tevMode, m->stages[0].wrapS, m->stages[0].wrapT, 1,
                   m->stages[0].blendMode);
        piece->color = self->material.color;
        self->pieces.AddTail(piece);
    }
    return piece;
}

// Takes a piece out of the set and gives it back to the pool.
void TireTrackSet__FreePiece(TireTrackSet* self, PooledTireTrack* piece)
{
    if (piece) {
        self->pieces.Delete(piece);
        TireTrackMgr__FreePiece(self->mgr, piece);
    }
}

// Gives back all pieces.
void TireTrackSet__FreeAllPieces(TireTrackSet* self)
{
    PooledTireTrack* piece;
    while ((piece = self->pieces.head) != 0) TireTrackSet__FreePiece(self, piece);
}

// Makes the material: white with the given alpha and the first texture of the database.
void TireTrackSet__InitMaterial(TireTrackSet* self, void* database, float alpha)
{
    memset(&self->material, 0, kMaterialSize);
    ((Color&)self->material.color).r = 255;
    ((Color&)self->material.color).g = 255;
    ((Color&)self->material.color).b = 255;
    ((Color&)self->material.color).a = (int)(alpha * 255.0f);
    if (database) {
        self->textureSet = (TextureSet*)dblFindSection(kChunkTextures, "1000", (DatabaseFile*)database, 0);
        if (self->textureSet) {
            self->material.count = 1;
            self->material.stages[0].texture = TextureSet__GetTexture(self->textureSet, 0);
            self->material.stages[0].tevMode = 3;
            self->material.stages[0].blendMode = kBlend_Alpha;
            self->material.stages[0].wrapS = 1;
            self->material.stages[0].wrapT = 1;
            self->material.stages[0].flags = 0;
        }
    }
}

// All tracks

// Constructor.
TireTrackMgr* TireTrackMgr__Construct(TireTrackMgr* self)
{
    new (&self->pool) NodePool<PooledTireTrack>(16, 256);
    new (&self->sets) RingRef<TireTrackSet>(1, 8, 0, 1);
    self->maxPieces = 0;
    self->piecesLeft = 0;
    self->serial = 0;
    self->enabled = 1;
    TireTrackMgr__SetMaxPieces(self, 1000);
    self->unk_24 = 100.0f;
    return self;
}

// Destructor.
void TireTrackMgr__Destroy(TireTrackMgr* self, int flags)
{
    self->sets.~RingRef<TireTrackSet>();
    self->pool.~NodePool<PooledTireTrack>();
    if (flags & 1) ::operator delete(self);
}

// Sizes for all tracks: the smallest movement that changes a track, the height above the ground, the length of a piece and
// how often the texture is repeated along it.
void TireTrackMgr__SetSizes(TireTrackMgr* self, float minStep, float height, float length, int repeats)
{
    TireTrackEffect__SetTextureRepeat(repeats, length);
    TireTrack__SetSizes(length, minStep, height);
}

// Changes how many pieces there may be at once.
void TireTrackMgr__SetMaxPieces(TireTrackMgr* self, int count)
{
    int used = self->maxPieces - self->piecesLeft;
    self->maxPieces = count;
    self->piecesLeft = count - used;
}

// Index of the set with the texture of this database, which is made if there is none; -1 if that fails.
int TireTrackMgr__AddSet(TireTrackMgr* self, const char* name, float alpha)
{
    int index = TireTrackMgr__FindSet(self, name);
    if (index >= 0) return index;
    TireTrackSet* set = TireTrackSet__Construct(PORT_NEW(TireTrackSet), self, name, alpha);
    if (!set) return -1;
    if (!self->sets.Add(set)) {
        delete set;
        return -1;
    }
    return self->sets.Count() - 1;
}

// Index of the set with the texture of this database, or -1.
int TireTrackMgr__FindSet(TireTrackMgr* self, const char* name)
{
    if (!name || *name == 0) return -1;
    int count = self->sets.Count();
    for (int i = 0; i < count; i++) {
        if (!strcasecmp(name, self->sets.At(i)->name)) return i;
    }
    return -1;
}

// Makes a track that uses a set.
TireTrack* TireTrackMgr__CreateTrack(TireTrackMgr* self, int set)
{
    TireTrack* track = PORT_NEW(TireTrack);
    return TireTrack__Construct(track, self->sets.At(set));
}

// Removes the pieces of all sets.
void TireTrackMgr__FreeAllPieces(TireTrackMgr* self)
{
    for (int i = 0; i < self->sets.Count(); i++) TireTrackSet__FreeAllPieces(self->sets.At(i));
}
}

static inline PooledTireTrack* ConstructPiece(PooledTireTrack* piece)
{
    TireTrackEffect__Construct(piece);
    OFF(char*, piece, 0) = PooledTireTrack__vtable;
    return piece;
}
static inline PooledTireTrack* NewPiece(NodePool<PooledTireTrack>& pool)
{
    PooledTireTrack* piece = pool.Alloc();
    if (!piece) return 0;
    return ConstructPiece(piece);
}

extern "C" {
// Takes a piece from the pool. When all are in use, the oldest ones that no track adds to are freed first.
PooledTireTrack* TireTrackMgr__AllocPiece(TireTrackMgr* self, TireTrackSet* set)
{
    if (self->piecesLeft <= 0) TireTrackMgr__FreeOldestPieces(self);
    PooledTireTrack* piece = NewPiece(self->pool);
    if (piece) {
        piece->serial = ++self->serial;
        self->piecesLeft--;
    }
    return piece;
}

// Destroys a piece and gives it back to the pool.
void TireTrackMgr__FreePiece(TireTrackMgr* self, PooledTireTrack* piece)
{
    if (piece) {
        if (piece->IsReferenced()) piece->refs--;
        self->pool.Free(piece);
        self->piecesLeft++;
    }
}

// Frees the four oldest pieces that no track adds to.
void TireTrackMgr__FreeOldestPieces(TireTrackMgr* self)
{
    for (int n = 3; n >= 0; n--) {
        PooledTireTrack* oldest = 0;
        TireTrackSet* owner;
        for (int i = 0; i < self->sets.Count(); i++) {
            TireTrackSet* set = self->sets.At(i);
            PooledTireTrack* piece = set->Oldest();
            if (piece && (!oldest || piece->serial < oldest->serial)) {
                oldest = piece;
                owner = set;
            }
        }
        if (!oldest) return;
        if (!oldest->IsReferenced()) TireTrackSet__FreePiece(owner, oldest);
    }
}
}
