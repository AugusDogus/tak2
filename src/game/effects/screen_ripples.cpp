// The full screen ripple effect: the picture of the screen is drawn again on a grid whose texture coordinates are moved by
// waves. effects/screen_effect.cpp, the cutscenes and the screen fades use it.
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/screen_ripples.h"
#include "game/water.h"
#include "math/color.h"

extern "C" {
extern S32 gScreenRipplesOn;                        // the effect is on
extern S32 gScreenRippleMode;                        // RippleMode
extern S32 gScreenRippleColumns, gScreenRippleRows;          // cells of the grid across and down
extern ProcModel* gScreenRippleModel;                 // the grid
extern WaterVertices* gScreenRippleVertices;             // its vertices, column by column
extern F32* gScreenRipplePhases;                       // phase of each vertex for ScreenRipple::scatter
extern F32 gScreenRippleOpacity;                        // opacity of the second layer
extern S32 gScreenRippleColor;                        // colour of the grid
extern S32 gScreenRippleFormat;                        // format of the captured screen, 0 for the usual one
extern S32 gScreenRippleRealTime;                        // the ripples follow the real time; nothing turns it on
extern Mtx44 kScreenRippleMatrix;                      // identity
extern char gPerlinNoise[];                     // state of the noise generator

// Starts the effect with a grid of columns x rows cells; opacity is that of the second layer.
void ScreenRipples__Start(int columns, int rows, int mode, float opacity)
{
    gScreenRippleColumns = columns;
    gScreenRippleRows = rows;
    gScreenRippleOpacity = opacity;
    gScreenRippleMode = mode;
    gScreenRippleFormat = 0;
    gScreenRippleRealTime = 0;
    if (mode == kRipple_OtherFormat) gScreenRippleFormat = 0x12;
    kScreenRippleMatrix.SetIdentity();
    gScreenRippleModel = new ProcModel;
    ProcModel__AllocateGeometry(gScreenRippleModel, 0);
    U32 texCoordSizes[8];
    memset(texCoordSizes, 0, sizeof(texCoordSizes));
    texCoordSizes[0] = 2;
    gScreenRippleVertices = new WaterVertices;
    VertexBufferRef__Create(gScreenRippleVertices, (gScreenRippleColumns + 1) * (gScreenRippleRows + 1), 9, texCoordSizes);
    ProcModel__SetVertices(gScreenRippleModel, gScreenRippleVertices);
    // One strip for each column of cells
    U16* indices = new U16[(gScreenRippleRows + 1) * 2];
    int i, j;
    struct { int left, right; } first;      // two plain ints give other registers
    first.right = 0;
    for (i = 0; i < gScreenRippleColumns; i++) {
        first.left = first.right;
        first.right += gScreenRippleRows + 1;
        for (j = 0; j < gScreenRippleRows + 1; j++) {
            indices[j * 2] = first.left + j;
            indices[j * 2 + 1] = first.right + j;
        }
        ProcModel__AddStrip(gScreenRippleModel, indices, (U16)((gScreenRippleRows + 1) * 2));
    }
    if (indices) delete[] indices;
    VertexBufferRef__BeginWrite(gScreenRippleVertices);
    for (i = 0; i < gScreenRippleColumns + 1; i++) {
        for (j = 0; j < gScreenRippleRows + 1; j++) {
            Vec3f p((float)i / (float)gScreenRippleColumns, 1.0f - (float)j / (float)gScreenRippleRows, 0.0f);
            int vertex = j + i * (gScreenRippleRows + 1);
            gScreenRippleVertices->SetPos(vertex, p.Ref());
            gScreenRippleVertices->SetColor(vertex, 0xffffffff);
        }
    }
    // The index steps by rows, not rows + 1, so that the last point of a column shares its phase with the
    // first of the next. ScreenRipples__DrawLayer does the same.
    gScreenRipplePhases = new F32[(gScreenRippleColumns + 1) * (gScreenRippleRows + 1)];
    for (i = 0; i < gScreenRippleColumns + 1; i++)
        for (j = 0; j < gScreenRippleRows + 1; j++)
            gScreenRipplePhases[j + i * gScreenRippleRows] = Random__Float() * kTwoPi;
    VertexBufferRef__Flush(gScreenRippleVertices);
    gScreenRippleColor = -1;
    gScreenRipplesOn = 1;
}
}

static inline void DeleteRipples(RingRef<ScreenRipple>& ripples)
{
    ripples.Clear();
    ripples.r->Free();
}

extern "C" {
// Ends the effect and frees everything.
void ScreenRipples__Stop()
{
    if (!gScreenRipplesOn) return;
    gScreenRipplesOn = 0;
    DeleteRipples(gScreenRipples[1][0]);
    DeleteRipples(gScreenRipples[1][1]);
    DeleteRipples(gScreenRipples[0][0]);
    DeleteRipples(gScreenRipples[0][1]);
    if (gScreenRippleModel) delete gScreenRippleModel;
    gScreenRippleModel = 0;
    if (gScreenRippleVertices) delete gScreenRippleVertices;
    gScreenRippleVertices = 0;
    if (gScreenRipplePhases) delete[] gScreenRipplePhases;
    gScreenRipplePhases = 0;
}

// Sets the opacity of the second layer.
void ScreenRipples__SetOpacity(float opacity) { gScreenRippleOpacity = opacity; }
}

// The colours come as 0xAABBGGRR with 0x80 for full.
static inline void ReverseColor(Color& c)
{
    U8 t = c.r; c.r = c.a; c.a = t;
    t = c.g; c.g = c.b; c.b = t;
}
// 1 up to radius, then down to 0.
static inline float WindowWeight(float dist, float radius, float falloff, float one)
{
    float weight = one;
    dist = Abs(dist);
    if (dist > radius) {
        weight = one - (dist - radius) * falloff;
        if (weight < 0.0f) weight = 0.0f;
    }
    return weight;
}
static inline float ClampInPlace(float v, float lo, float hi) { if (v < lo) v = lo; else if (v > hi) v = hi; return v; }
static inline int LerpInt(int a, int b, float t) { return (int)((float)a + (float)(b - a) * t); }
union Pixel {
    U32 word;
    Color color;
};

extern "C" {
// Blends a colour into the grid, in the square around (centerX, centerY); it fades out over edge.
void ScreenRipples__BlendColor(float centerX, float centerY, float radius, float edge, U32 color)
{
    Color c = *(Color*)&color;
    c.r = Min(c.r << 1, 0xff);
    c.g = Min(c.g << 1, 0xff);
    c.b = Min(c.b << 1, 0xff);
    c.a = Min(c.a << 1, 0xff);
    ReverseColor(c);
    edge = 1.0f / edge;
    VertexBufferRef__BeginWrite(gScreenRippleVertices);
    float x = 0.0f;
    for (int i = 0; i < gScreenRippleColumns + 1; i++) {
        float weightX = WindowWeight(x - centerX, radius, edge, 1.0f);
        float y = 0.0f;
        for (int j = 0; j < gScreenRippleRows + 1; j++) {
            float weightY = WindowWeight(y - centerY, radius, edge, 1.0f);
            int vertex = j + i * (gScreenRippleRows + 1);
            float weight = ClampInPlace(weightX * weightY, 0.0f, 1.0f);
            U32& out = gScreenRippleVertices->Color(vertex);
            Pixel p;
            p.word = out;
            p.color.r = LerpInt(p.color.r, c.r, weight);
            p.color.g = LerpInt(p.color.g, c.g, weight);
            p.color.b = LerpInt(p.color.b, c.b, weight);
            p.color.a = LerpInt(p.color.a, c.a, weight);
            out = p.word;
            y += 1.0f / (float)gScreenRippleRows;
        }
        x += 1.0f / (float)(gScreenRippleColumns + 1);
    }
    VertexBufferRef__Flush(gScreenRippleVertices);
}

// Sets the colour of the whole grid.
void ScreenRipples__SetColor(U32 color)
{
    Color c = *(Color*)&color;
    c.r = Min(c.r << 1, 0xff);
    c.g = Min(c.g << 1, 0xff);
    c.b = Min(c.b << 1, 0xff);
    c.a = Min(c.a << 1, 0xff);
    ReverseColor(c);
    VertexBufferRef__BeginWrite(gScreenRippleVertices);
    gScreenRippleColor = color;
    for (int i = 0; i < gScreenRippleColumns + 1; i++)
        for (int j = 0; j < gScreenRippleRows + 1; j++)
            gScreenRippleVertices->SetColor(j + i * (gScreenRippleRows + 1), c.Word());
    VertexBufferRef__Flush(gScreenRippleVertices);
}

// Adds a ripple of the points along an axis (0: x, 1: y). It is full within radius of the center and fades out over edge;
// outside: the other way round. attack, hold and decay of 0 keep it running. layer 1 is drawn with the last frame.
// The effect owns the wave.
ScreenRipple* ScreenRipples__Add(int axis, float x, float y, float radius, float edge, float attack, int outside, float hold,
                          float decay, int scatter, int layer, WaterSignal* wave)
{
    ScreenRipple* ripple = new ScreenRipple(outside, scatter, wave, x, y, radius, edge, attack, hold, decay);
    gScreenRipples[layer][axis].Add(ripple);
    if (layer == 0) TextureMgr__GetScreenTexture(1.0f, 1, gScreenRippleFormat);
    else TextureMgr__GetFramebufferTexture();
    return ripple;
}
}

static inline float NearestNoise(NoiseTable& noise, float t)
{
    t = fmodf(t, 1.0f);
    return noise.values[(int)(t * noise.last + 0.5f)];
}
static inline float SmoothNoise(NoiseTable& noise, float t)
{
    float x = fmodf(t, 1.0f) * noise.last;
    float lo = floorf(x);
    float hi = floorf(x + 1.0f);
    float a = noise.values[(int)lo];
    float b = noise.values[(int)hi];
    return (b - a) * (x - lo) + a;
}
static inline float Evaluate(WaterSignal& wave, float time, float phase)
{
    switch (wave.type) {
    case kWaterSignal_Sin: return wave.amp * sinf(time * wave.freq + phase);
    case kWaterSignal_Cos: return wave.amp * cosf(time * wave.freq + phase);
    case kWaterSignal_Noise:
        return wave.amp * PerlinNoise__TileableNoise1((const PerlinNoise*)gPerlinNoise, fmodf(time * wave.freq + phase, wave.freq), wave.freq);
    case kWaterSignal_FastNoise: return wave.amp * NearestNoise(wave.noise, time + phase);
    case kWaterSignal_FastSmoothNoise: return wave.amp * SmoothNoise(wave.noise, time + phase);
    }
    return 0.0f;
}
static inline void ClampRef(float& v, float lo, float hi) { if (v < lo) v = lo; else if (v > hi) v = hi; }

// How much of a ripple there is at a point.
static inline float RippleWeight(ScreenRipple* ripple, float x, float y)
{
    float weightX = 1.0f, weightY = 1.0f;
    float dx = Abs(x - ripple->x);
    float dy = Abs(y - ripple->y);
    if (dx > ripple->radius) {
        dx -= ripple->radius;
        weightX = 1.0f - dx * ripple->falloff;
        if (weightX < 0.0f) weightX = 0.0f;
    }
    if (dy > ripple->radius) {
        dy -= ripple->radius;
        weightY = 1.0f - dy * ripple->falloff;
        if (weightY < 0.0f) weightY = 0.0f;
    }
    float weight = weightX * weightY;
    ClampRef(weight, 0.0f, 1.0f);
    if (ripple->outside) weight = 1.0f - weight;
    return weight;
}
// Its movement of a point; along is the position on the axis of the ripple.
static inline float RippleOffset(ScreenRipple* ripple, float x, float y, float along, float phase)
{
    float weight = RippleWeight(ripple, x, y);
    if (ripple->scatter) return weight * ripple->level * Evaluate(*ripple->wave, ripple->time, phase);
    return weight * ripple->level * Evaluate(*ripple->wave, ripple->time, along * kTwoPi);
}

extern "C" {
// Moves the texture coordinates of the grid by the ripples of a layer and draws it: with the last frame, as strong as the
// strongest ripple, or with a new capture of the screen.
void ScreenRipples__DrawLayer(int lastFrame, RippleLayer* layer)
{
    float maxLevel = 0.0f;
    if (layer->x.r->count == 0 && layer->y.r->count == 0) return;
    float x = 0.0f;
    VertexBufferRef__BeginWrite(gScreenRippleVertices);
    for (int i = 0; i < gScreenRippleColumns + 1; i++) {
        float y = 0.0f;
        float u = (float)i / (float)gScreenRippleColumns;
        for (int j = 0; j < gScreenRippleRows + 1; j++) {
            float v = (float)j / (float)gScreenRippleRows;
            Vec2f uv(u, v);
            float phase = gScreenRipplePhases[j + i * gScreenRippleRows];
            int k;
            // += would load the coordinate after the call.
            for (k = layer->x.r->count - 1; k >= 0; k--) {
                { float before = uv.x; uv.x = before + RippleOffset(layer->x.At(k), x, y, u, phase); }
                maxLevel = Max(maxLevel, layer->x.At(k)->level);
            }
            for (k = layer->y.r->count - 1; k >= 0; k--) {
                { float before = uv.y; uv.y = before + RippleOffset(layer->y.At(k), x, y, v, phase); }
                maxLevel = Max(maxLevel, layer->y.At(k)->level);
            }
            uv.x = Clamp(uv.x, 0.0f, 1.0f);
            uv.y = Clamp(uv.y, 0.0f, 1.0f);
            gScreenRippleVertices->SetTexCoord(j + i * (gScreenRippleRows + 1), uv);
            y += 1.0f / (float)(gScreenRippleRows + 1);
        }
        x += 1.0f / (float)(gScreenRippleColumns + 1);
    }
    VertexBufferRef__Flush(gScreenRippleVertices);
    RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(1.0f));
    if (gScreenRippleMode == kRipple_InvertBefore && !lastFrame) {
        ProcModel__SetLayer(gScreenRippleModel, 0, (short)TextureMgr__GetDefaultTexture(), 3, 0, 0, 1, kBlend_MultiplyInverse);
        ProcModel__DrawWithTextureMatrices(gScreenRippleModel, &kScreenRippleMatrix, &kScreenRippleMatrix, &kScreenRippleMatrix, 0);
    }
    short texture;
    if (lastFrame) {
        texture = (short)TextureMgr__GetFramebufferTextureId();
        if (!TextureMgr__IsFramebufferCaptured()) texture = 0;
    } else {
        TextureMgr__GetScreenTexture(1.0f, 1, gScreenRippleFormat);
        if (gScreenRippleMode == kRipple_OtherFormat) texture = TextureMgr__CaptureScreen(0, 1, 1.0f);
        else texture = TextureMgr__CaptureScreenTexture(gScreenRippleMode == kRipple_OtherTevMode, 1, 1.0f);
    }
    if (!texture) return;
    if (gScreenRippleMode == kRipple_InvertAfter && !lastFrame) {
        ProcModel__SetLayer(gScreenRippleModel, 0, (short)TextureMgr__GetDefaultTexture(), 3, 0, 0, 1, kBlend_MultiplyInverse);
        ProcModel__DrawWithTextureMatrices(gScreenRippleModel, &kScreenRippleMatrix, &kScreenRippleMatrix, &kScreenRippleMatrix, 0);
    }
    if (lastFrame) {
        RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(gScreenRippleOpacity * maxLevel));
        ProcModel__SetLayer(gScreenRippleModel, 0, texture, 3, 0, 0, 1, kBlend_Alpha);
    } else {
        int tevMode = 3;
        if (gScreenRippleMode == kRipple_OtherTevMode) tevMode = 7;
        ProcModel__SetLayer(gScreenRippleModel, 0, texture, tevMode, 0, 0, 1, kBlend_Alpha);
    }
    ProcModel__DrawWithTextureMatrices(gScreenRippleModel, &kScreenRippleMatrix, &kScreenRippleMatrix, &kScreenRippleMatrix, 0);
    RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
}

// Draws the two layers over the whole screen.
void ScreenRipples__Draw()
{
    if (!gScreenRipplesOn) return;
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Ortho(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, 1.0f);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Change(kRenderState_DepthTest, 0);
    ScreenRipples__DrawLayer(1, (RippleLayer*)gScreenRipples[1]);
    ScreenRipples__DrawLayer(0, (RippleLayer*)gScreenRipples[0]);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
}

// Updates the ripples and deletes those that are over.
void ScreenRipples__Update()
{
    if (!gScreenRipplesOn) return;
    float dt = 0.0f;
    if (gTime.mode != Clock::kPaused) {
        if (gScreenRippleRealTime) dt = (float)gTime.delta * 0.001f;
        else dt = gTime.dt;
    }
    int i;
    for (i = gScreenRipples[0][0].Count() - 1; i >= 0; i--)
        if (!gScreenRipples[0][0].At(i)->Update(dt)) gScreenRipples[0][0].Delete(i);
    for (i = gScreenRipples[0][1].Count() - 1; i >= 0; i--)
        if (!gScreenRipples[0][1].At(i)->Update(dt)) gScreenRipples[0][1].Delete(i);
    for (i = gScreenRipples[1][0].Count() - 1; i >= 0; i--)
        if (!gScreenRipples[1][0].At(i)->Update(dt)) gScreenRipples[1][0].Delete(i);
    for (i = gScreenRipples[1][1].Count() - 1; i >= 0; i--)
        if (!gScreenRipples[1][1].At(i)->Update(dt)) gScreenRipples[1][1].Delete(i);
}
}
