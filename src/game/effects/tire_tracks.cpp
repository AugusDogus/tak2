// Tire tracks: the ribbons that wheels and the snowboard leave on the ground. A track is made of pieces of up to 16 pairs of
// points; the pieces come from one pool, and the oldest ones are used again when it runs out.
#include "game/functions.h"
#include "game/effect.h"
#include "game/files.h"
#include "game/inline/placement_new.h"
#include "game/inline/render_effect.h"

enum { kPairsPerPiece = 16 };
enum { kTrackMaterialSize = 6 + sizeof(MaterialStage) };   // without padding at the end
#define kPairStep (1.0f / 15.0f)        // a piece has 15 segments between its 16 pairs

static F32 kTireTrackPairStep = kPairStep;      // share of a piece between two pairs

TireTrackMgr* gTireTracks = 0;

F32 TireTrackEffect::pieceLength;
F32 TireTrackEffect::invSegmentLength;
U16 TireTrackEffect::indices[2 * kPairsPerPiece];
F32 TireTrackEffect::pairV[kPairsPerPiece];

// Tracks

F32 TireTrack::segmentLength;
F32 TireTrack::minStepSq;
F32 TireTrack::height;

TireTrack::TireTrack(TireTrackSet* set) : set(set)
{
    piece = 0;
    length = 0.0f;
    lastPos.Zero();
    halfWidth = 0.125f;
}

extern "C" {
// Sizes for all tracks: the length of a piece, the smallest movement that changes a track and the height above the ground.
void TireTrack__SetSizes(float length, float minStep, float height)
{
    TireTrack::minStepSq = minStep * minStep;
    TireTrack::segmentLength = length * kPairStep;
    TireTrack::height = height;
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
    a.y = length * TireTrackEffect::invSegmentLength * kTireTrackPairStep + TireTrackEffect::pairV[vertex >> 1];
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
    if (distSq < TireTrack::minStepSq) return;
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
    while (self->length > TireTrack::segmentLength) {
        float t = (TireTrack::segmentLength - before) / (self->length - before);
        Vec3f p, n;
        Lerp(self->lastPos, *pos, self->lastDir, *dir, t, &p, &n);
        Vec3f left, right;
        GetEdges(self, &p, &n, &left, &right);
        AddPair(self->piece, &left, &right, TireTrack::segmentLength);
        if (self->piece->pairCount == kPairsPerPiece) NEXT_PIECE(self, &left, &right, zero);
        self->length -= TireTrack::segmentLength;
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
    left->Set(x + dir->z * self->halfWidth, pos->y + TireTrack::height, pos->z - dir->x * self->halfWidth);
    float dx = dir->x * self->halfWidth;
    float dz = dir->z * self->halfWidth;
    right->Set(pos->x - dz, pos->y + TireTrack::height, pos->z + dx);
}
}

// Pieces

TireTrackEffect::TireTrackEffect() : RenderNode("TireTrack")
{
    refs = 0;
    busy = 0;
    pairCount = 0;
    U32 texCoordSizes[8];
    memset(texCoordSizes, 0, sizeof(texCoordSizes));
    texCoordSizes[0] = 2;
    VertexBufferRef__Create(&vertices, 2 * kPairsPerPiece, 1, texCoordSizes);
    ProcModel__AllocateGeometry(&model, 0);
    ProcModel__SetVertices(&model, &vertices);
    strip = -1;
}

TireTrackEffect::~TireTrackEffect() {}

extern "C" {
// Sizes for all tracks: how often the texture is repeated along a piece, and the length of a piece.
void TireTrackEffect__SetTextureRepeat(int repeats, float length)
{
    float scale = repeats;
    float step = kPairStep;
    TireTrackEffect::pieceLength = length;
    TireTrackEffect::invSegmentLength = 1.0f / (length * step);
    for (int i = 0; i < kPairsPerPiece; i++) TireTrackEffect::pairV[i] = (float)i * step * scale;
    for (int i = 0; i < 2 * kPairsPerPiece; i++) TireTrackEffect::indices[i] = i;
}
}

void TireTrackEffect::Draw(Instance* inst, Mtx44* view, float distance)
{
    if (gTireTracks->enabled && pairCount > 1) {
        if (strip == -1) strip = ProcModel__AddStrip(&model, TireTrackEffect::indices, (U16)(pairCount * 2));
        else strip = ProcModel__ReplaceStrip(&model, strip, TireTrackEffect::indices, (U16)(pairCount * 2));
        model.Draw(inst, view, &gViewMatrix, distance);
    }
}

PooledTireTrack::~PooledTireTrack() {}

// Sets: the tracks with the same texture

// name is the database with the texture. The pieces belong to the pool.
TireTrackSet::TireTrackSet(TireTrackMgr* mgr, const char* name, float alpha) : mgr(mgr)
{
    List<PooledTireTrack>* list = &pieces;
    this->name = new char[strlen(name) + 1];
    strcpy(this->name, name);
    library = (int)dblLoad(name, 0, 0);
    TireTrackSet__InitMaterial(this, (void*)library, alpha);
    list->owns = 0;
}

TireTrackSet::~TireTrackSet()
{
    if (name) delete[] name;
}

extern "C" {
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
    memset(&self->material, 0, kTrackMaterialSize);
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

}

// All tracks

TireTrackMgr::TireTrackMgr() : pool(16, 256), sets(1, 8, 0, 1)
{
    maxPieces = 0;
    piecesLeft = 0;
    serial = 0;
    enabled = 1;
    TireTrackMgr__SetMaxPieces(this, 1000);
    unk_24 = 100.0f;
}

TireTrackMgr::~TireTrackMgr() {}

extern "C" {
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
    TireTrackSet* set = new TireTrackSet(self, name, alpha);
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
    return new TireTrack(self->sets.At(set));
}

// Removes the pieces of all sets.
void TireTrackMgr__FreeAllPieces(TireTrackMgr* self)
{
    for (int i = 0; i < self->sets.Count(); i++) TireTrackSet__FreeAllPieces(self->sets.At(i));
}
}

static inline PooledTireTrack* NewPiece(NodePool<PooledTireTrack>& pool)
{
    void* place = pool.Alloc();
    if (!place) return 0;
    return new (place) PooledTireTrack;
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
