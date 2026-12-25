// Texture combiner (TEV) setups built from materials, their cache, and the graphics context that keeps the state of the chip.
#define OWNS_802BBDE4
#include "game/functions.h"
#include "game/gfx.h"

// Values of the graphics library.
enum { GX_TEXCOORD0 = 0, GX_TEXCOORD_NULL = 0xFF };
enum { GX_TEXMAP0 = 0, GX_TEXMAP_NULL = 0xFF };
enum { GX_COLOR0 = 0, GX_ALPHA0 = 2, GX_COLOR0A0 = 4, GX_COLOR1A1 = 5, GX_COLOR_NULL = 0xFF };
enum { GX_TG_MTX3x4 = 0, GX_TG_MTX2x4 = 1 };
enum { GX_TG_POS = 0, GX_TG_NRM = 1, GX_TG_TEX0 = 4 };
enum { GX_PNMTX0 = 0, GX_TEXMTX0 = 30, GX_IDENTITY = 60, GX_PTIDENTITY = 125 };
enum { GX_TEVPREV = 0, GX_TEVREG0 = 1, GX_TEVREG1 = 2 };
enum { GX_TEV_ADD = 0, GX_TB_ZERO = 0, GX_CS_SCALE_1 = 0 };
enum { GX_CC_CPREV = 0, GX_CC_APREV = 1, GX_CC_C0 = 2, GX_CC_C1 = 4, GX_CC_C2 = 6, GX_CC_TEXC = 8, GX_CC_TEXA = 9, GX_CC_RASC = 10,
       GX_CC_KONST = 14, GX_CC_ZERO = 15 };
enum { GX_CA_APREV = 0, GX_CA_A0 = 1, GX_CA_A1 = 2, GX_CA_A2 = 3, GX_CA_TEXA = 4, GX_CA_RASA = 5, GX_CA_KONST = 6, GX_CA_ZERO = 7 };
enum { GX_TEV_KCSEL_1 = 0, GX_TEV_KCSEL_K1_A = 0x1D };
enum { GX_TEV_KASEL_1 = 0, GX_TEV_KASEL_K0_A = 0x1C, GX_TEV_KASEL_K1_A = 0x1D };
enum { GX_CULL_NONE = 0, GX_CULL_FRONT = 1, GX_CULL_BACK = 2 };
enum { GX_SRC_REG = 0, GX_SRC_VTX = 1, GX_DF_CLAMP = 2, GX_AF_SPOT = 1 };

// Values of MaterialStage::tevMode: how a texture is combined with the result of the layers below it.
enum TevMode {
    kTevMode_Decal = 1,                  // over it, by the alpha of the texture
    kTevMode_Replace = 2,
    kTevMode_Modulate = 3,
    kTevMode_Blend = 4,                  // over it, by konst alpha 1
    kTevMode_ReplaceKonstAlpha = 5,      // the alpha is konst alpha 1
    kTevMode_ModulateInverse = 7         // times 1 - texture
};

const int kTevListSize = 0x400;
const int kMatrixListSize = 0xA0;

// Display list that the GD functions write to.
struct GDLObj {
    char* start;
    U32 length;
    char* ptr;
    char* top;
};

extern "C" {
extern GDLObj* __GDCurrentDL;
extern volatile S32 lbl_80406060;        // lights in use, a bit for each; every use reads it again
void TevMaterial__InitDefaults(TevMaterial* self);
void TevMaterial__BuildDisplayList(TevMaterial* self);
void TevMaterial__Bind(CGfxContext* self, int flags);
}

// Macros, because the constants must not become parameters of an inline function for the code to come out right.
// The members of TevStage: gen.type is the coordinate, gen.src the function and gen.mtx the source of the coordinate generator;
// swap.ras and swap.tex choose the constant of the colour and of the alpha combiner.
#define SetOrder(s, Coord, Map, Color) { (s)->order.coord = (Coord); (s)->order.map = (Map); (s)->order.color = (Color); }
#define SetTexGen(s, Coord, Func, Src) { (s)->gen.type = (Coord); (s)->gen.src = (Func); (s)->gen.mtx = (Src); }
#define SetKonst(s, Color, Alpha) { (s)->swap.ras = (Color); (s)->swap.tex = (Alpha); }
// The result of a combiner is d + (1 - c) * a + c * b, written to a register.
#define SetColorIn(s, A, B, C, D) { (s)->colorIn.a = (A); (s)->colorIn.b = (B); (s)->colorIn.c = (C); (s)->colorIn.d = (D); }
static inline void SetColorOut(TevStage* s, int reg)
{
    s->colorOp.op = GX_TEV_ADD;
    s->colorOp.bias = GX_TB_ZERO;
    s->colorOp.scale = GX_CS_SCALE_1;
    s->colorOp.clamp = 1;
    s->colorOp.reg = reg;
}
#define SetAlphaIn(s, A, B, C, D) { (s)->alphaIn.a = (A); (s)->alphaIn.b = (B); (s)->alphaIn.c = (C); (s)->alphaIn.d = (D); }
static inline void SetAlphaOut(TevStage* s, int reg)
{
    s->alphaOp.op = GX_TEV_ADD;
    s->alphaOp.bias = GX_TB_ZERO;
    s->alphaOp.scale = GX_CS_SCALE_1;
    s->alphaOp.clamp = 1;
    s->alphaOp.reg = reg;
}

// Combines the texture of a layer with the colour and alpha so far.
static inline void SetLayer(TevStage* s, int tevMode, int color, int alpha, int texColor, int reg)
{
    switch (tevMode) {
    case 0:
        break;
    case kTevMode_Decal:
        SetColorIn(s, color, texColor, GX_CC_TEXA, GX_CC_ZERO);
        SetColorOut(s, reg);
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        SetAlphaOut(s, reg);
        break;
    case kTevMode_Replace:
        SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, texColor);
        SetColorOut(s, reg);
        s->alphaIn.a = GX_CA_ZERO;
        s->alphaIn.c = GX_CA_ZERO;
        s->alphaIn.b = GX_CA_TEXA;       // d stays GX_CA_RASA
        SetAlphaOut(s, reg);
        break;
    case kTevMode_Modulate:
        SetColorIn(s, GX_CC_ZERO, texColor, color, GX_CC_ZERO);
        SetColorOut(s, reg);
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_TEXA, alpha, GX_CA_ZERO);
        SetAlphaOut(s, reg);
        break;
    case kTevMode_Blend:
        s->swap.ras = GX_TEV_KCSEL_K1_A;
        SetColorIn(s, color, texColor, GX_CC_KONST, GX_CC_ZERO);
        SetColorOut(s, reg);
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        SetAlphaOut(s, reg);
        break;
    case kTevMode_ReplaceKonstAlpha:
        SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, texColor);
        SetColorOut(s, reg);
        s->swap.tex = GX_TEV_KASEL_K1_A;
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        SetAlphaOut(s, reg);
        break;
    case kTevMode_ModulateInverse:
        SetColorIn(s, color, GX_CC_ZERO, texColor, GX_CC_ZERO);
        SetColorOut(s, reg);
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_TEXA, alpha, GX_CA_ZERO);
        SetAlphaOut(s, reg);
        break;
    }
}

// The last stage multiplies the alpha by konst alpha 0.
static inline void SetFadeStage(TevStage* s, int coord)
{
    SetOrder(s, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    SetTexGen(s, coord, GX_TG_MTX2x4, GX_TG_TEX0);
    s->swap.ras = GX_TEV_KCSEL_1;
    SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    SetColorOut(s, GX_TEVPREV);
    s->swap.tex = GX_TEV_KASEL_K0_A;
    SetAlphaIn(s, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    SetAlphaOut(s, GX_TEVPREV);
}

// Default constructor.
extern "C" TevMaterial* TevMaterial__Construct(TevMaterial* self)
{
    TevMaterial__InitDefaults(self);
    return self;
}

// Constructor: the setup that draws all layers of a material in one pass. `environment` allows layers whose texture coordinates
// come from the normal. A setup is only shared by materials with the same `owner`.
extern "C" TevMaterial* TevMaterial__ConstructFromMaterial(TevMaterial* self, Material* material, int environment, int owner)
{
    TevMaterial__InitDefaults(self);
    int stages = 0;
    int uvSet = 0, map = 0, coord = 0;
    TevStage* s = self->stages;
    MaterialStage* layer = material->stages;
    int color = GX_CC_RASC, alpha = GX_CA_RASA;
    int count = material->count;
    if (count == 0) {
        SetOrder(s, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        SetTexGen(s, GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0);
        SetKonst(s, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
        SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, color);
        SetColorOut(s, GX_TEVPREV);
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
        SetAlphaOut(s, GX_TEVPREV);
        stages++;
        s++;
    } else {
        for (; count; count--) {
            if ((layer->flags & kMaterialStage_Environment) && environment) {
                SetTexGen(s, coord, GX_TG_MTX3x4, GX_TG_NRM);
            } else {
                SetTexGen(s, coord, GX_TG_MTX2x4, GX_TG_TEX0 + uvSet++);
            }
            int texColor = GX_CC_TEXC;
            if (TexBind__IsPaletteAllocated(layer->texture)) {
                // The first image goes to register 0, the second one is combined.
                TevStage* first = s++;
                s->gen = first->gen;
                SetOrder(first, coord, map, GX_COLOR0A0);
                SetKonst(first, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
                SetColorIn(first, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, texColor);
                SetColorOut(first, GX_TEVREG0);
                SetAlphaIn(first, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
                SetAlphaOut(first, GX_TEVREG0);
                texColor = GX_CC_C0;
                alpha = GX_CA_A0;
                map++;
                stages++;
            }
            SetOrder(s, coord, map, GX_COLOR0A0);
            SetKonst(s, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
            SetLayer(s, layer->tevMode, color, alpha, texColor, GX_TEVPREV);
            stages++;
            map++;
            coord++;
            s++;
            layer++;
            color = GX_CC_CPREV;
            alpha = GX_CA_APREV;
        }
    }
    SetFadeStage(s, coord);
    stages++;
    self->stageCount = stages;
    self->channelCount = coord;          // texture coordinates
    self->textureCount = 1;              // colour channels
    self->keep = gGfxContext->keepMaterials;
    self->unk_B10 = owner;
    TevMaterial__BuildDisplayList(self);
    return self;
}

// Constructor: draws two materials in one pass, `over` on top of `base` by its alpha. The first uses colour channel 0 and
// register 1, the second colour channel 1.
extern "C" TevMaterial* TevMaterial__ConstructFromMaterialPair(TevMaterial* self, Material* base, Material* over, int environment, int owner)
{
    TevMaterial__InitDefaults(self);
    int stages = 0;
    int uvSet = 0, map = 0, coord = 0;
    TevStage* s = self->stages;
    for (int pass = 0; pass < 2; pass++) {
        Material* material;
        int reg, channel;
        if (pass == 0) {
            material = base;
            reg = GX_TEVREG1;
            channel = GX_COLOR0A0;
        } else {
            material = over;
            reg = GX_TEVPREV;
            channel = GX_COLOR1A1;
        }
        MaterialStage* layer = material->stages;
        int color = GX_CC_RASC, alpha = GX_CA_RASA;
        int count = material->count;
        if (count == 0) {
            SetOrder(s, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, channel);
            SetTexGen(s, GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0);
            SetKonst(s, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
            SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, color);
            SetColorOut(s, reg);
            SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
            SetAlphaOut(s, reg);
            stages++;
            s++;
        } else {
            while (count) {
                if ((layer->flags & kMaterialStage_Environment) && environment) {
                    SetTexGen(s, coord, GX_TG_MTX3x4, GX_TG_NRM);
                } else {
                    SetTexGen(s, coord, GX_TG_MTX2x4, GX_TG_TEX0 + uvSet++);
                }
                int texColor = GX_CC_TEXC;
                if (TexBind__IsPaletteAllocated(layer->texture)) {
                    // The first image goes to register 0, the second one is combined.
                    TevStage* first = s++;
                    s->gen = first->gen;
                    SetOrder(first, coord, map, channel);
                    SetKonst(first, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
                    SetColorIn(first, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, texColor);
                    SetColorOut(first, GX_TEVREG0);
                    SetAlphaIn(first, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
                    SetAlphaOut(first, GX_TEVREG0);
                    texColor = GX_CC_C0;
                    alpha = GX_CA_A0;
                    map++;
                    stages++;
                }
                SetOrder(s, coord, map, channel);
                SetKonst(s, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
                SetLayer(s, layer->tevMode, color, alpha, texColor, reg);
                stages++;
                map++;
                coord++;
                s++;
                layer++;
                count--;
                if (pass == 0) {
                    color = GX_CC_C1;
                    alpha = GX_CA_A1;
                } else {
                    color = GX_CC_CPREV;
                    alpha = GX_CA_APREV;
                }
            }
        }
    }
    SetOrder(s, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    SetTexGen(s, coord, GX_TG_MTX2x4, GX_TG_TEX0);
    SetColorIn(s, GX_CC_C1, GX_CC_CPREV, GX_CC_APREV, GX_CC_ZERO);
    SetColorOut(s, GX_TEVPREV);
    SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A1);
    SetAlphaOut(s, GX_TEVPREV);
    stages++;
    s++;
    SetFadeStage(s, coord);
    stages++;
    self->stageCount = stages;
    self->channelCount = coord;          // texture coordinates
    self->textureCount = 2;              // colour channels
    self->keep = gGfxContext->keepMaterials;
    self->unk_B10 = owner;
    TevMaterial__BuildDisplayList(self);
    return self;
}

// Defaults: one stage that passes the rasterised colour on. All 16 stages get the same values.
extern "C" void TevMaterial__InitDefaults(TevMaterial* self)
{
    self->textureCount = 0;
    self->stageCount = 1;
    self->channelCount = 0;
    TevStage* s = self->stages;
    for (int i = 0; i < 16; i++) {
        SetOrder(s, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        SetTexGen(s, GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0);
        s->gen.norm = 0;
        s->gen.post = GX_PTIDENTITY;
        SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        SetColorOut(s, GX_TEVPREV);
        SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        SetAlphaOut(s, GX_TEVPREV);
        SetKonst(s, GX_TEV_KCSEL_1, GX_TEV_KASEL_1);
        s++;
    }
    self->keep = 0;
    self->unk_B10 = 0;
    self->listSize = 0;
}

// Called when a display list does not fit: stops with an invalid instruction.
extern "C" void TevMaterial__OnListOverflow()
{
    asm volatile(".long 1");
}

// Writes the display list that loads the setup.
extern "C" void TevMaterial__BuildDisplayList(TevMaterial* self)
{
    OSLockMutex(gGfxContext->mutex);
    GDLObj list;
    GDInitGDLObj(&list, self->list, kTevListSize);
    __GDCurrentDL = &list;
    GDSetOverflowCallback((void*)TevMaterial__OnListOverflow);
    // Two stages share a register for the order and for the constants.
    TevStage* s = self->stages;
    TevStage* next = self->stages + 1;
    for (int i = 0; i < self->stageCount; i++) {
        int odd = i & 1;
        if (!odd) GDSetTevOrder(i, s->order.coord, s->order.map, s->order.color, next->order.coord, next->order.map, next->order.color);
        if (i <= 7) GDSetTexCoordGen(s->gen.type, s->gen.src, s->gen.mtx, s->gen.norm, s->gen.post);
        if (!odd) GDSetTevKonstantSel(i, s->swap.ras, s->swap.tex, next->swap.ras, next->swap.tex);
        GDSetTevColorCalc(i, s->colorIn.a, s->colorIn.b, s->colorIn.c, s->colorIn.d, s->colorOp.op, s->colorOp.bias, s->colorOp.scale,
                          s->colorOp.clamp, s->colorOp.reg);
        GDSetTevAlphaCalcAndSwap(i, s->alphaIn.a, s->alphaIn.b, s->alphaIn.c, s->alphaIn.d, s->alphaOp.op, s->alphaOp.bias,
                                 s->alphaOp.scale, s->alphaOp.clamp, s->alphaOp.reg, 0, 0);
        s++;
        next++;
    }
    GDSetGenMode(self->channelCount, self->textureCount, self->stageCount);
    GDPadCurr32();
    GDFlushCurrToMem();
    self->listSize = __GDCurrentDL->ptr - __GDCurrentDL->start;
    OSUnlockMutex(gGfxContext->mutex);
}

// Bytes written to the current display list.
static inline int ListUsed() { return __GDCurrentDL->ptr - __GDCurrentDL->start; }

// Notes where the next list starts, and returns the bytes written before it.
static inline int BeginList(char** list)
{
    char* at = __GDCurrentDL->ptr;
    int start = (int)__GDCurrentDL->start;
    *list = at;
    start = (int)at - start;
    return start;
}

extern "C" CGfxContext* CGfxContext__ctor(CGfxContext* self)
{
    self->materials.tail = 0;
    self->materials.head = 0;
    self->materials.owns = 1;
    self->materials.count = 0;
    gGfxContext = self;
    OSInitMutex(self->mutex);
    self->current = 0;
    self->keepMaterials = 0;
    self->unk_38 = 0;
    self->tevLocked = 0;
    self->channelLocked = 0;
    self->materialColor.r = 0;
    self->materialColor.g = 0;
    self->materialColor.b = 0;
    self->materialColor.a = 0;
    self->unk_1C = 0.0f;
    self->channelMode = -1;
    self->channelLights = -1;

    // One texture without a colour.
    Heap__SetNextAlign(32);
    self->colorMaterial = TevMaterial__Construct(new TevMaterial);
    self->colorMaterial->textureCount = 0;
    self->colorMaterial->stageCount = 1;
    self->colorMaterial->channelCount = 1;
    TevStage* s = self->colorMaterial->stages;
    SetOrder(s, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    SetTexGen(s, GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS);
    SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    SetColorOut(s, GX_TEVPREV);
    SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    SetAlphaOut(s, GX_TEVPREV);
    TevMaterial__BuildDisplayList(self->colorMaterial);

    // The colour in register 2 without a texture.
    Heap__SetNextAlign(32);
    self->textureMaterial = TevMaterial__Construct(new TevMaterial);
    self->textureMaterial->textureCount = 1;
    self->textureMaterial->stageCount = 1;
    self->textureMaterial->channelCount = 0;
    s = self->textureMaterial->stages;
    SetColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
    SetColorOut(s, GX_TEVPREV);
    SetAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A2);
    SetAlphaOut(s, GX_TEVPREV);
    TevMaterial__BuildDisplayList(self->textureMaterial);

    // Four small lists in one buffer. The writer is told a larger size than the buffer has.
    self->matrixList = new char[kMatrixListSize];
    GDLObj list;
    GDInitGDLObj(&list, self->matrixList, kTevListSize);
    __GDCurrentDL = &list;
    GDSetOverflowCallback((void*)TevMaterial__OnListOverflow);
    int start = ListUsed();
    GDSetCurrentMtx(GX_PNMTX0, GX_TEXMTX0, GX_IDENTITY, GX_IDENTITY, GX_IDENTITY, GX_IDENTITY, GX_IDENTITY, GX_IDENTITY, GX_IDENTITY);
    GDPadCurr32();
    self->matrixListSize = ListUsed() - start;
    start = BeginList(&self->cullFrontList);
    GDSetCullMode(GX_CULL_FRONT);
    GDPadCurr32();
    self->cullFrontListSize = ListUsed() - start;
    start = BeginList(&self->cullBackList);
    GDSetCullMode(GX_CULL_BACK);
    GDPadCurr32();
    self->cullBackListSize = ListUsed() - start;
    start = BeginList(&self->cullNoneList);
    GDSetCullMode(GX_CULL_NONE);
    GDPadCurr32();
    self->cullNoneListSize = ListUsed() - start;
    GDFlushCurrToMem();
    return self;
}

// The cached setup for a material; it is built if there is none that is equal.
extern "C" TevMaterial* TevMaterialCache__Get(CGfxContext* self, Material* material, int environment, int owner)
{
    Heap__SetNextAlign(32);
    TevMaterial* made = TevMaterial__ConstructFromMaterial(new TevMaterial, material, environment, self->unk_38 ? owner : 0);
    MemDebugStub(made);
    for (TevMaterial* t = self->materials.head; t; t = t->next) {
        if (*t == *made) {
            delete made;
            return t;
        }
    }
    self->materials.AddHead(made);
    return made;
}

// The same for two materials that are drawn in one pass.
extern "C" TevMaterial* TevMaterialCache__GetPair(CGfxContext* self, Material* base, Material* over, int environment, int owner)
{
    Heap__SetNextAlign(32);
    TevMaterial* made = TevMaterial__ConstructFromMaterialPair(new TevMaterial, base, over, environment, self->unk_38 ? owner : 0);
    MemDebugStub(made);
    for (TevMaterial* t = self->materials.head; t; t = t->next) {
        if (*t == *made) {
            delete made;
            return t;
        }
    }
    self->materials.AddHead(made);
    return made;
}

// Forgets the state that is known to be loaded; flags is a set of GfxResetFlag.
extern "C" void TevMaterial__Bind(CGfxContext* self, int flags)
{
    if (flags & kGfxReset_Tev) {
        self->unk_1C = 0.0f;
        self->current = 0;
        self->tevLocked = 0;
    }
    if (flags & kGfxReset_Channel) {
        self->channelLocked = 0;
        self->channelMode = -1;
        self->channelLights = -1;
    }
    if (flags & kGfxReset_Color) {
        self->materialColor.r = 0;
        self->materialColor.g = 0;
        self->materialColor.b = 0;
        self->materialColor.a = 0;
    }
    if (flags & kGfxReset_Matrices) GXCallDisplayList(self->matrixList, self->matrixListSize);
}

// Frees all setups except those that were built while keepMaterials was set.
extern "C" void TevMaterialCache__Clear(CGfxContext* self)
{
    TevMaterial__Bind(self, kGfxReset_Channel | kGfxReset_Tev | kGfxReset_Matrices | kGfxReset_Color);
    TevMaterial* next = self->materials.head;
    while (next) {
        if (next->keep) {
            next = next->next;
            continue;
        }
        TevMaterial* t = next;
        next = t->next;
        self->materials.Delete(t);
    }
}

// Sets the material colour and where the colour channels take their input from. mode is a set of bits: 1 vertex colours, 2 lighting.
extern "C" void Gfx__SetMaterialChannel(CGfxContext* self, int mode, Color* color)
{
    if (self->channelLocked) return;
    if (mode & 2) RenderState__Change(kRenderState_LightsChanged, 1);
    if (color->r != self->materialColor.r || color->g != self->materialColor.g || color->b != self->materialColor.b ||
        color->a != self->materialColor.a) {
        self->materialColor = *color;
        GXSetChanMatColor(GX_COLOR0A0, *color);
    }
    if (mode == self->channelMode && lbl_80406060 == self->channelLights) return;
    int lights = lbl_80406060;
    self->channelMode = mode;
    self->channelLights = lights;
    if (mode & 2) {
        if (mode & 1) {
            GXSetChanCtrl(GX_COLOR0, 1, GX_SRC_VTX, GX_SRC_REG, lights, GX_DF_CLAMP, GX_AF_SPOT);
            GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_SPOT);
        } else {
            GXSetChanCtrl(GX_COLOR0, 1, GX_SRC_REG, GX_SRC_REG, lights, GX_DF_CLAMP, GX_AF_SPOT);
            GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_SPOT);
        }
    } else if (mode & 1) {
        GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_SPOT);
    } else {
        GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_SPOT);
    }
}
