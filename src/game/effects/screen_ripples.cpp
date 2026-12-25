// The full screen ripple effect: the picture of the screen is drawn again on a grid whose texture coordinates are moved by
// waves. effects/screen_effect.cpp, the cutscenes and the screen fades use it.
#define OWNS_802F5764
#include "game/functions.h"
#include "game/engine.h"
#include "game/gfx.h"
#include "game/ring.h"
#include "game/water.h"
#include "math/color.h"

// A wave that moves the texture coordinates of the grid along one axis, inside or outside a square window. All lengths are
// parts of the screen.
struct ScreenRipple {
    F32 attack, hold, decay;        // seconds, 0 once they are over
    S32 unk_0C, unk_10;
    F32 time;                       // 0x14, in the current phase
    F32 level;                      // 0x18, 0..1
    F32 x, y;                       // 0x1C, centre of the window
    F32 radius;                     // 0x24, half its size
    F32 falloff;                    // 0x28, 1 / width of its edge
    S32 outside;                    // 0x2C, the wave is outside the window
    GP(WaterSignal) wave;           // 0x30, owned
    S32 scatter;                    // 0x34, each point has a phase of its own, otherwise the phase follows the position
    S32 permanent;                  // 0x38, without attack, hold and decay

    ScreenRipple(int outside_, int scatter_, WaterSignal* wave_, float x_, float y_, float radius_, float edge, float attack_,
                 float hold_, float decay_)
    {
        x = x_;
        y = y_;
        radius = radius_;
        falloff = 1.0f / edge;
        outside = outside_;
        wave = wave_;
        scatter = scatter_;
        attack = attack_;
        hold = hold_;
        decay = decay_;
        if (attack_ == 0.0f && hold_ == 0.0f && decay_ == 0.0f) permanent = 1;
        else permanent = 0;
        level = 1.0f;
        time = 0.0f;
    }
    ~ScreenRipple() { delete wave; }

    // One step of the attack, the hold and the decay; 0 when it is over.
    int Update(float dt)
    {
        time += dt;
        if (permanent) return 1;
        if (!(time <= attack) && !(attack <= 0.0f)) {
            time = time - attack;
            attack = 0.0f;
        } else if (attack == 0.0f && !(time <= hold) && !(hold <= 0.0f)) {
            time = time - hold;
            hold = 0.0f;
        }
        if (!(attack <= 0.0f)) {
            level = 1.0f - (attack - time) / attack;
        } else if (!(hold <= 0.0f)) {
            level = 1.0f;
        } else {
            level = (decay - time) / decay;
            if (time > decay) return 0;
        }
        return 1;
    }
};
SIZE_CHECK(ScreenRipple, 0x3C);
OFFSET_CHECK(ScreenRipple, time, 0x14);
OFFSET_CHECK(ScreenRipple, wave, 0x30);

// The ripples of one layer.
struct RippleLayer {
    RingRef<ScreenRipple> x, y;
};

// How the first layer is drawn, lbl_80406100. All of them draw the captured screen.
enum RippleMode {
    kRipple_Plain = 0,
    kRipple_InvertBefore = 1,       // the grid is drawn before the capture too, with the default texture and an inverse blend
    kRipple_InvertAfter = 2,        // the same after the capture
    kRipple_OtherTevMode = 3,
    kRipple_OtherFormat = 4         // the screen is captured in another format
};

extern "C" {
extern S32 lbl_804060F8;                        // the effect is on
extern S32 lbl_80406100;                        // RippleMode
extern S32 lbl_804060E8, lbl_804060EC;          // cells of the grid across and down
extern ProcModel* lbl_804060E0;                 // the grid
extern WaterVertices* lbl_804060E4;             // its vertices, column by column
extern F32* lbl_804060F0;                       // phase of each vertex for ScreenRipple::scatter
extern F32 lbl_804060F4;                        // opacity of the second layer
extern S32 lbl_804060FC;                        // colour of the grid
extern S32 lbl_80406104;                        // format of the captured screen, 0 for the usual one
extern S32 lbl_80406108;                        // the ripples follow the real time; nothing sets it
extern RingRef<ScreenRipple> lbl_803E748C[], lbl_803E7494[];    // first layer: ripples along x and y
extern RingRef<ScreenRipple> lbl_803E749C[], lbl_803E74A4[];    // second layer, which is drawn with the last frame
extern RingRef<ScreenRipple> kRipples[][2] asm("lbl_803E748C"); // all four: [layer][axis]
extern Mtx44 lbl_803E74AC;                      // identity
extern char lbl_803E3BFC[];                     // state of the noise generator
extern const F32 kTwoPi asm("lbl_80406F6C");    // the code needs it const, math/geom.h has it as a variable

float floorf(float);
float fmodf(float, float);

void ScreenRipples__DrawLayer(int lastFrame, RippleLayer* layer);

// Starts the effect with a grid of columns x rows cells; opacity is that of the second layer.
void ScreenRipples__Start(int columns, int rows, int mode, float opacity)
{
    lbl_804060E8 = columns;
    lbl_804060EC = rows;
    lbl_804060F4 = opacity;
    lbl_80406100 = mode;
    lbl_80406104 = 0;
    lbl_80406108 = 0;
    if (mode == kRipple_OtherFormat) lbl_80406104 = 0x12;
    lbl_803E74AC.SetIdentity();
    lbl_804060E0 = new ProcModel;
    ProcModel__AllocateGeometry(lbl_804060E0, 0);
    U32 texCoordSizes[8];
    memset(texCoordSizes, 0, sizeof(texCoordSizes));
    texCoordSizes[0] = 2;
    lbl_804060E4 = new WaterVertices;
    VertexBufferRef__Create(lbl_804060E4, (lbl_804060E8 + 1) * (lbl_804060EC + 1), 9, texCoordSizes);
    ProcModel__SetVertices(lbl_804060E0, lbl_804060E4);
    // One strip for each column of cells
    U16* indices = new U16[(lbl_804060EC + 1) * 2];
    int i, j;
    struct { int left, right; } first;      // two plain ints give other registers
    first.right = 0;
    for (i = 0; i < lbl_804060E8; i++) {
        first.left = first.right;
        first.right += lbl_804060EC + 1;
        for (j = 0; j < lbl_804060EC + 1; j++) {
            indices[j * 2] = first.left + j;
            indices[j * 2 + 1] = first.right + j;
        }
        ProcModel__AddStrip(lbl_804060E0, indices, (U16)((lbl_804060EC + 1) * 2));
    }
    if (indices) delete[] indices;
    VertexBufferRef__BeginWrite(lbl_804060E4);
    for (i = 0; i < lbl_804060E8 + 1; i++) {
        for (j = 0; j < lbl_804060EC + 1; j++) {
            Vec3f p((float)i / (float)lbl_804060E8, 1.0f - (float)j / (float)lbl_804060EC, 0.0f);
            int vertex = j + i * (lbl_804060EC + 1);
            lbl_804060E4->SetPos(vertex, p.Ref());
            lbl_804060E4->SetColor(vertex, 0xffffffff);
        }
    }
    // The index steps by rows, not rows + 1, so that the last point of a column shares its phase with the
    // first of the next. ScreenRipples__DrawLayer does the same.
    lbl_804060F0 = new F32[(lbl_804060E8 + 1) * (lbl_804060EC + 1)];
    for (i = 0; i < lbl_804060E8 + 1; i++)
        for (j = 0; j < lbl_804060EC + 1; j++)
            lbl_804060F0[j + i * lbl_804060EC] = Random__Float() * kTwoPi;
    VertexBufferRef__Flush(lbl_804060E4);
    lbl_804060FC = -1;
    lbl_804060F8 = 1;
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
    if (!lbl_804060F8) return;
    lbl_804060F8 = 0;
    DeleteRipples(*lbl_803E749C);
    DeleteRipples(*lbl_803E74A4);
    DeleteRipples(*lbl_803E748C);
    DeleteRipples(*lbl_803E7494);
    if (lbl_804060E0) delete lbl_804060E0;
    lbl_804060E0 = 0;
    if (lbl_804060E4) delete lbl_804060E4;
    lbl_804060E4 = 0;
    if (lbl_804060F0) delete[] lbl_804060F0;
    lbl_804060F0 = 0;
}

// Sets the opacity of the second layer.
void ScreenRipples__SetOpacity(float opacity) { lbl_804060F4 = opacity; }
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
    VertexBufferRef__BeginWrite(lbl_804060E4);
    float x = 0.0f;
    for (int i = 0; i < lbl_804060E8 + 1; i++) {
        float weightX = WindowWeight(x - centerX, radius, edge, 1.0f);
        float y = 0.0f;
        for (int j = 0; j < lbl_804060EC + 1; j++) {
            float weightY = WindowWeight(y - centerY, radius, edge, 1.0f);
            int vertex = j + i * (lbl_804060EC + 1);
            float weight = ClampInPlace(weightX * weightY, 0.0f, 1.0f);
            U32& out = lbl_804060E4->Color(vertex);
            Pixel p;
            p.word = out;
            p.color.r = LerpInt(p.color.r, c.r, weight);
            p.color.g = LerpInt(p.color.g, c.g, weight);
            p.color.b = LerpInt(p.color.b, c.b, weight);
            p.color.a = LerpInt(p.color.a, c.a, weight);
            out = p.word;
            y += 1.0f / (float)lbl_804060EC;
        }
        x += 1.0f / (float)(lbl_804060E8 + 1);
    }
    VertexBufferRef__Flush(lbl_804060E4);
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
    VertexBufferRef__BeginWrite(lbl_804060E4);
    lbl_804060FC = color;
    for (int i = 0; i < lbl_804060E8 + 1; i++)
        for (int j = 0; j < lbl_804060EC + 1; j++)
            lbl_804060E4->SetColor(j + i * (lbl_804060EC + 1), c.Word());
    VertexBufferRef__Flush(lbl_804060E4);
}

// Adds a ripple of the points along an axis (0: x, 1: y). It is full within radius of the centre and fades out over edge;
// outside: the other way round. attack, hold and decay of 0 keep it running. layer 1 is drawn with the last frame.
// The effect owns the wave.
ScreenRipple* ScreenRipples__Add(int axis, float x, float y, float radius, float edge, float attack, int outside, float hold,
                          float decay, int scatter, int layer, WaterSignal* wave)
{
    ScreenRipple* ripple = new ScreenRipple(outside, scatter, wave, x, y, radius, edge, attack, hold, decay);
    kRipples[layer][axis].Add(ripple);
    if (layer == 0) TextureMgr__GetScreenTexture(1.0f, 1, lbl_80406104);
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
        return wave.amp * PerlinNoise__TileableNoise1(lbl_803E3BFC, fmodf(time * wave.freq + phase, wave.freq), wave.freq);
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
    VertexBufferRef__BeginWrite(lbl_804060E4);
    for (int i = 0; i < lbl_804060E8 + 1; i++) {
        float y = 0.0f;
        float u = (float)i / (float)lbl_804060E8;
        for (int j = 0; j < lbl_804060EC + 1; j++) {
            float v = (float)j / (float)lbl_804060EC;
            Vec2f uv(u, v);
            float phase = lbl_804060F0[j + i * lbl_804060EC];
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
            lbl_804060E4->SetTexCoord(j + i * (lbl_804060EC + 1), uv);
            y += 1.0f / (float)(lbl_804060EC + 1);
        }
        x += 1.0f / (float)(lbl_804060E8 + 1);
    }
    VertexBufferRef__Flush(lbl_804060E4);
    RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(1.0f));
    if (lbl_80406100 == kRipple_InvertBefore && !lastFrame) {
        ProcModel__SetLayer(lbl_804060E0, 0, (short)TextureMgr__GetDefaultTexture(), 3, 0, 0, 1, kBlend_MultiplyInverse);
        ProcModel__DrawWithTextureMatrices(lbl_804060E0, &lbl_803E74AC, &lbl_803E74AC, &lbl_803E74AC, 0);
    }
    int texture;
    if (lastFrame) {
        texture = (short)TextureMgr__GetFramebufferTextureId();
        if (!TextureMgr__IsFramebufferCaptured()) texture = 0;
    } else {
        TextureMgr__GetScreenTexture(1.0f, 1, lbl_80406104);
        if (lbl_80406100 == kRipple_OtherFormat) texture = TextureMgr__CaptureScreen(0, 1, 1.0f);
        else texture = TextureMgr__CaptureScreenTexture(lbl_80406100 == kRipple_OtherTevMode, 1, 1.0f);
    }
    if (!texture) return;
    if (lbl_80406100 == kRipple_InvertAfter && !lastFrame) {
        ProcModel__SetLayer(lbl_804060E0, 0, (short)TextureMgr__GetDefaultTexture(), 3, 0, 0, 1, kBlend_MultiplyInverse);
        ProcModel__DrawWithTextureMatrices(lbl_804060E0, &lbl_803E74AC, &lbl_803E74AC, &lbl_803E74AC, 0);
    }
    if (lastFrame) {
        RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(lbl_804060F4 * maxLevel));
        ProcModel__SetLayer(lbl_804060E0, 0, texture, 3, 0, 0, 1, kBlend_Alpha);
    } else {
        int tevMode = 3;
        if (lbl_80406100 == kRipple_OtherTevMode) tevMode = 7;
        ProcModel__SetLayer(lbl_804060E0, 0, texture, tevMode, 0, 0, 1, kBlend_Alpha);
    }
    ProcModel__DrawWithTextureMatrices(lbl_804060E0, &lbl_803E74AC, &lbl_803E74AC, &lbl_803E74AC, 0);
    RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
}

// Draws the two layers over the whole screen.
void ScreenRipples__Draw()
{
    if (!lbl_804060F8) return;
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Ortho(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, 1.0f);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Change(kRenderState_DepthTest, 0);
    ScreenRipples__DrawLayer(1, (RippleLayer*)lbl_803E749C);
    ScreenRipples__DrawLayer(0, (RippleLayer*)lbl_803E748C);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
}

// Updates the ripples and deletes those that are over.
void ScreenRipples__Update()
{
    if (!lbl_804060F8) return;
    float dt = 0.0f;
    if (gTime.mode != Clock::kPaused) {
        if (lbl_80406108) dt = (float)gTime.delta * 0.001f;
        else dt = gTime.dt;
    }
    int i;
    for (i = lbl_803E748C->Count() - 1; i >= 0; i--)
        if (!lbl_803E748C->At(i)->Update(dt)) lbl_803E748C->Delete(i);
    for (i = lbl_803E7494->Count() - 1; i >= 0; i--)
        if (!lbl_803E7494->At(i)->Update(dt)) lbl_803E7494->Delete(i);
    for (i = lbl_803E749C->Count() - 1; i >= 0; i--)
        if (!lbl_803E749C->At(i)->Update(dt)) lbl_803E749C->Delete(i);
    for (i = lbl_803E74A4->Count() - 1; i >= 0; i--)
        if (!lbl_803E74A4->At(i)->Update(dt)) lbl_803E74A4->Delete(i);
}
}
