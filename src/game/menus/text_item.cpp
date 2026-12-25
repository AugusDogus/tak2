// TextItem, the menu item that draws a text: its settings, the layout into glyph quads, and the quads themselves.
#define OWNS_802D6350
#include "game/functions.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/text.h"

// The screen quads with the types used here. A quad is held as an id, 0 for none.
extern "C" {
EffectHandle* CreateQuad(int texture, int group, int priority, int flags, Vec3f* pos, Vec2f* texCoord, Color* colors,
                         int sprite) asm("EffectHandle__Create");
int UpdateQuad(EffectHandle* quad, int group, int priority, int flags, Vec3f* pos, Vec2f* texCoord,
               Color* colors) asm("EffectHandle__Update");
int GetQuadInfo(EffectHandle* quad, U32* flags, Vec3f** pos, Vec2f** texCoord,
                Color** colors) asm("EffectHandle__GetInfo");
int ShowQuad(EffectHandle* quad) asm("EffectHandle__ClearFrontPriority");
int HideQuad(EffectHandle* quad) asm("EffectHandle__SetFrontPriority");
int ReleaseQuad(EffectHandle* quad) asm("EffectHandle__Release");
int SelectTextures(void* textures) asm("EffectHandle__SelectTextureSet");
Font* GetDefaultFont() asm("DefaultFont__Get");
}

// The bits of a float: a cheap test for zero and sign, and an ordered compare of positive values.
static inline int FloatBits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}

static inline void SetU(Vec2f& texCoord, float u) { texCoord.x = u; }
static inline void SetV(Vec2f& texCoord, float v) { texCoord.y = v; }

// m = m * scale(x, y, z)
static inline void ScaleAfter(Mtx44& m, float x, float y, float z)
{
    Mtx44 scale;
    scale.SetScale(x, y, z);
    m.Mul(m, scale);
}

TextItem::TextItem()
{
    TextItem::Reset();
    glyphs = 0;
    glyphCount = 0;
    glyphShadows = 0;
    glyphShadowCount = 0;
    effect = 0;
}

TextItem::~TextItem()
{
    TextItem::Clear();
}

int TextItem::IsDrawable()
{
    if (!props.visible) return 0;
    return props.color.a != 0.0f;
}

// Default settings: no text, the default font, no limits.
void TextItem::Reset()
{
    MenuItem::Reset();
    ClearText();
    SetFont(GetDefaultFont(), 0.0f, 0.0f);
    SetShadowAlpha(128);
    SetLineHeight(0.0f);
    SetSpacing(0.0f);
    SetCellWidth(0.0f);
    SetLineGap(0.0f);
    SetJustify(0.0f);
    SetWrapWidth(0.0f);
    SetMaxSize(0.0f, 0.0f);
    SetIndent(0.0f);
    subdivision = 1;
    DisableEffect();
}

void TextItem::SetFont(Font* newFont, float height, float letterSpacing)
{
    font = newFont;
    if (!newFont) font = GetDefaultFont();
    SetLineHeight(height);
    SetSpacing(letterSpacing);
}

void TextItem::SetText(const char* s)
{
    text.Assign(s);
}

void TextItem::ClearText()
{
    SetText("");
}

// Frees everything the item owns.
void TextItem::Clear()
{
    MenuItem::Clear();
    text.EzString_v04();
    ReleaseSprites();
    TextEffect* owned = effect;
    if (owned) delete owned;
    effect = 0;
}

void TextItem::UpdateSprites()
{
    MenuItem::UpdateSprites();
    Layout(0, 0);
}

// Lays out the text and brings its quads up to date: word wrap, proportional or fixed advance, justification, pivot
// and size limits, then one quad per glyph part and one per shadow. With `measure` it only fills `bounds`.
void TextItem::Layout(int measure, TextBounds* bounds)
{
    if (measure && !bounds) return;
    if (bounds) {
        bounds->left = 0.0f;
        bounds->top = 0.0f;
        bounds->right = 0.0f;
        bounds->bottom = 0.0f;
        bounds->width = 0.0f;
        bounds->height = 0.0f;
    }
    if (!font || !font->textures) return;

    MenuItemColor tint;
    tint.a = props.color.a;
    tint.r = props.color.r;
    tint.g = props.color.g;
    tint.b = props.color.b;
    for (MenuItem* item = this; item; item = item->parent) {
        tint.a *= item->props.treeColor.a;
        tint.r *= item->props.treeColor.r;
        tint.g *= item->props.treeColor.g;
        tint.b *= item->props.treeColor.b;
    }
    if ((!props.visible || tint.a == 0.0f) && !bounds) {
        ReleaseSprites();
        return;
    }

    Mtx44 toScreen;
    Vec3f pos[4];
    Vec2f texCoord[4];
    Color colors[4];
    float maxX, advance, height;
    int breakLine = 0;
    int length = text.EzString_v10();
    int lastBreak = 0;
    int quadCount = length * subdivision * subdivision;
    ReserveGlyphs(quadCount);
    float penY = 0.0f;
    float penX = indent;
    TextGlyph* quads = glyphs;
    float y0 = 0.0f;
    float ascent = font->GetAscent();
    float descent = font->GetDescent();
    float gap = lineGap;
    height = lineHeight;
    if (height == 0.0f) height = 32.0f;
    // Colours are kept as 1 + c * 255 / 2^23: the low byte of such a float is the value from 0 to 255
    const float colorScale = 255.0f / 8388608.0f;
    tint.r *= colorScale;
    tint.g *= colorScale;
    tint.b *= colorScale;
    tint.a *= colorScale;
    int lineStart = 1;
    float lastLineHeight = 0.0f;
    float scale = height / ascent;
    float totalHeight = 0.0f;
    maxX = 0.0f;
    float glyphRight;
    if (__builtin_fabsf(cellWidth) >= 1e-7f) advance = 0.0f;
    float u0, v0, u1, v1;
    int i, j;
    for (i = 0; i < length; i++) {
        unsigned c = (U8)text.GetChar(i);
        float epsilon = 1e-7f;   // a variable set here, long before its use
        if (!measure) {
            u0 = font->glyphs[c].u0;
            v0 = font->glyphs[c].v0;
            u1 = font->glyphs[c].u1;
            v1 = font->glyphs[c].v1;
        }
        float glyphLeft, glyphTop;
        if (__builtin_fabsf(cellWidth) < epsilon) {
            glyphLeft = font->glyphs[c].left;
            glyphTop = font->glyphs[c].top;
            glyphRight = font->glyphs[c].right;
            advance = font->glyphs[c].advance;
        } else {   // in the middle of the cell
            glyphLeft = (cellWidth - font->glyphs[c].right) * 0.5f;
            glyphTop = font->glyphs[c].top;
            glyphRight = cellWidth - glyphLeft;
        }
        float glyphWidth = (float)(font->file.glyphs[c].u1 - font->file.glyphs[c].u0);
        float glyphHeight = (float)(font->file.glyphs[c].v1 - font->file.glyphs[c].v0);
        if (c == 0xAE) {   // the registered trademark sign
            glyphWidth *= 1.3f;
            glyphHeight *= 1.3f;
        }
        float cellLeft = penX;
        float cellRight = glyphRight * scale + penX;
        float cellTop = penY * scale;
        float cellBottom = y0 + glyphHeight * scale;
        penX += glyphLeft * scale;
        y0 = (penY + glyphTop) * scale;
        float x1 = glyphWidth * scale + penX;
        float y1 = y0 + glyphHeight * scale;

        // Too wide: go back to the last blank, or break before this character if the line has none
        if (FloatBits(wrapWidth) > 0 && x1 > wrapWidth && c > ' ') {
            for (j = i; j > lastBreak; j--) {
                if ((U8)text.GetChar(j) <= ' ') {
                    lastBreak = j;
                    i = j;
                    breakLine = 1;
                }
            }
            if (!breakLine && i > lastBreak) {
                i--;
                breakLine = 1;
            }
        }
        if (!breakLine) {
            if (!measure) {
                if (!quads) return;
                if (subdivision == 1) {
                    quads[i].corners[0].x = penX;
                    quads[i].corners[0].y = y0;
                    quads[i].corners[0].u = u0;
                    quads[i].corners[0].v = v0;
                    quads[i].corners[1].x = x1;
                    quads[i].corners[1].y = y0;
                    quads[i].corners[1].u = u1;
                    quads[i].corners[1].v = v0;
                    quads[i].corners[2].x = x1;
                    quads[i].corners[2].y = y1;
                    quads[i].corners[2].u = u1;
                    quads[i].corners[2].v = v1;
                    quads[i].corners[3].x = penX;
                    quads[i].corners[3].y = y1;
                    quads[i].corners[3].u = u0;
                    quads[i].corners[3].v = v1;
                    for (int k = 0; k < 4; k++) {
                        quads[i].corners[k].a = tint.a * props.corners[k].a + 1.0f;
                        quads[i].corners[k].r = tint.r * props.corners[k].r + 1.0f;
                        quads[i].corners[k].g = tint.g * props.corners[k].g + 1.0f;
                        quads[i].corners[k].b = tint.b * props.corners[k].b + 1.0f;
                    }
                    quads[i].left = cellLeft;
                    quads[i].top = cellTop;
                    quads[i].right = cellRight;
                    quads[i].bottom = cellBottom;
                    quads[i].index = i;
                    quads[i].ch = c;
                    quads[i].lineStart = lineStart;
                    lineStart = 0;
                } else {
                    float step = 1.0f / (float)subdivision;
                    int q = i * subdivision * subdivision;
                    float dx = x1 - penX;
                    float dy = y1 - y0;
                    float du = u1 - u0;
                    float dv = v1 - v0;
                    float t0 = 0.0f, t1 = step;
                    for (int row = 0; row < subdivision; row++) {
                        float s0 = 0.0f, s1 = step;
                        for (int column = 0; column < subdivision; column++) {
                            quads[q].corners[0].x = dx * s0 + penX;
                            quads[q].corners[0].y = dy * t0 + y0;
                            quads[q].corners[0].u = du * s0 + u0;
                            quads[q].corners[0].v = dv * t0 + v0;
                            quads[q].corners[1].x = dx * s1 + penX;
                            quads[q].corners[1].y = dy * t0 + y0;
                            quads[q].corners[1].u = du * s1 + u0;
                            quads[q].corners[1].v = dv * t0 + v0;
                            quads[q].corners[2].x = dx * s1 + penX;
                            quads[q].corners[2].y = dy * t1 + y0;
                            quads[q].corners[2].u = du * s1 + u0;
                            quads[q].corners[2].v = dv * t1 + v0;
                            quads[q].corners[3].x = dx * s0 + penX;
                            quads[q].corners[3].y = dy * t1 + y0;
                            quads[q].corners[3].u = du * s0 + u0;
                            quads[q].corners[3].v = dv * t1 + v0;
                            for (int k = 0; k < 4; k++) {
                                quads[q].corners[k].a = tint.a * props.corners[k].a + 1.0f;
                                quads[q].corners[k].r = tint.r * props.corners[k].r + 1.0f;
                                quads[q].corners[k].g = tint.g * props.corners[k].g + 1.0f;
                                quads[q].corners[k].b = tint.b * props.corners[k].b + 1.0f;
                            }
                            quads[q].left = cellLeft;
                            quads[q].top = cellTop;
                            quads[q].right = cellRight;
                            quads[q].bottom = cellBottom;
                            quads[q].index = i;
                            quads[q].ch = c;
                            quads[q].lineStart = lineStart;
                            lineStart = 0;
                            q++;
                            s0 += step;
                            s1 += step;
                        }
                        t0 += step;
                        t1 += step;
                    }
                }
            }
            lastLineHeight = height;
            x1 = scale * (glyphRight + advance) + penX;
            float letterSpacing = spacing * (1.0f / 48.0f);
            penX = letterSpacing * height + x1;
            if (FloatBits(maxX) < FloatBits(x1)) maxX = x1;
        }
        if (breakLine || c == '\n') {
            lineStart = 1;
            lastLineHeight = 0.0f;
            penX = 0.0f;
            breakLine = 0;
            penY = penY + ascent + descent + gap;
            if (lastBreak == i) lastBreak++;
            else lastBreak = i;
        }
    }

    totalHeight = penY * scale + lastLineHeight;
    float pivotX = props.pivot.x * maxX;
    float pivotY = props.pivot.y * totalHeight;
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    if (maxX > maxWidth && maxWidth != 0.0f) scaleX = maxWidth / maxX;
    if (totalHeight > maxHeight && maxHeight != 0.0f) scaleY = maxHeight / totalHeight;
    if (FloatBits(justify) && !measure) {
        for (i = 0; i < quadCount;) {
            float left = quads[i].left;
            float right = quads[i].right;
            int end;
            for (end = i + 1; end < quadCount && !quads[end].lineStart; end++) right = quads[end].right;
            float shift = (maxX - (right - left)) * justify;
            for (j = i; j < end; j++) {
                quads[j].corners[0].x += shift;
                quads[j].corners[1].x += shift;
                quads[j].corners[2].x += shift;
                quads[j].corners[3].x += shift;
            }
            i = end;
        }
    }
    if (FloatBits(pivotX) || FloatBits(pivotY)) {
        if (!measure) {
            for (i = 0; i < quadCount; i++) {
                for (j = 0; j < 4; j++) {
                    quads[i].corners[j].x -= pivotX;
                    quads[i].corners[j].y -= pivotY;
                }
            }
        }
        maxX -= pivotX;
        totalHeight -= pivotY;
    }
    if (bounds) {
        bounds->left = -pivotX;
        bounds->top = -pivotY;
        bounds->right = maxX;
        bounds->bottom = totalHeight;
        bounds->width = maxX - bounds->left;
        bounds->height = totalHeight - bounds->top;
    }
    if (measure) return;

    // Quads are placed on a screen of 1 by 1
    float pixelX = gScreenWidthOverride;
    float pixelY = gScreenHeightOverride;
    if (pixelX == 0.0f) pixelX = (float)gScreenWidth.width;
    if (pixelY == 0.0f) pixelY = (float)gScreenWidth.height;
    toScreen = props.matrix;
    pixelX = 1.0f / pixelX;
    pixelY = 1.0f / pixelY;
    ScaleAfter(toScreen, pixelX, pixelY, 1.0f);
    SelectTextures(font->textures);
    int depth = MenuItem::GetAccumulatedLayer();
    if (effectEnabled && effect) effect->Apply(-pivotX, maxX, -pivotY, totalHeight, quadCount, quads);
    for (i = 0; i < glyphCount; i++) {
        for (j = 0; j < 4; j++) {
            float x = quads[i].corners[j].x * scaleX;
            float y = quads[i].corners[j].y * scaleY;
            pos[j] = Vec3f(x * toScreen.m[0][0] + y * toScreen.m[1][0] + toScreen.m[3][0],
                           x * toScreen.m[0][1] + y * toScreen.m[1][1] + toScreen.m[3][1],
                           x * toScreen.m[0][2] + y * toScreen.m[1][2] + toScreen.m[3][2]);
            SetU(texCoord[j], quads[i].corners[j].u);
            SetV(texCoord[j], quads[i].corners[j].v);
            colors[j].r = FloatBits(quads[i].corners[j].r);
            colors[j].g = FloatBits(quads[i].corners[j].g);
            colors[j].b = FloatBits(quads[i].corners[j].b);
            colors[j].a = FloatBits(quads[i].corners[j].a);
        }
        if (!quads[i].quad) {
            quads[i].quad = CreateQuad(font->image, 0, (U16)depth, 0, pos, texCoord, colors, -1);
        } else {
            UpdateQuad(quads[i].quad, 0, (U16)depth, 0, pos, texCoord, colors);
            ShowQuad(quads[i].quad);
        }
    }
    for (i = quadCount; i < glyphCount; i++)
        if (quads[i].quad) HideQuad(quads[i].quad);

    if (!props.shadow) {
        DeleteShadowSprites();
        return;
    }
    colors[0].r = colors[0].g = colors[0].b = 0;
    colors[1].r = colors[1].g = colors[1].b = 0;
    colors[2].r = colors[2].g = colors[2].b = 0;
    colors[3].r = colors[3].g = colors[3].b = 0;
    ReserveGlyphShadows(glyphCount);
    EffectHandle** shadows = glyphShadows;
    for (i = 0; i < glyphCount; i++) {
        EffectHandle* quad = quads[i].quad;
        if (!quad) {
            if (shadows[i]) {
                ReleaseQuad(shadows[i]);
                shadows[i] = 0;
            }
            continue;
        }
        U32 flags;
        Vec3f* quadPos;
        Vec2f* quadTexCoord;
        Color* quadColors;
        GetQuadInfo(quad, &flags, &quadPos, &quadTexCoord, &quadColors);
        if (flags & kQuadHidden) {
            if (shadows[i]) {
                ReleaseQuad(shadows[i]);
                shadows[i] = 0;
            }
            continue;
        }
        for (j = 0; j < 4; j++) {
            pos[j].Set((float)props.shadowX * pixelX + quadPos[j].x, (float)props.shadowY * pixelY + quadPos[j].y,
                       quadPos[j].z);
            SetU(texCoord[j], quadTexCoord[j].x);
            SetV(texCoord[j], quadTexCoord[j].y);
            colors[j].a = quadColors[j].a * props.shadowAlpha / 255;
        }
        if (!shadows[i]) {
            shadows[i] = CreateQuad(font->image, 0, (U16)(depth - 1), 0, pos, texCoord, colors, -1);
        } else {
            UpdateQuad(shadows[i], 0, (U16)(depth - 1), 0, pos, texCoord, colors);
            ShowQuad(shadows[i]);
        }
    }
}

// Copies the properties, the font, the text and its size. SetSpacing adds 1 to what it gets, so the copy has wider
// spacing than the original.
void TextItem::CopyText(const TextItem* from)
{
    TextItem* source = (TextItem*)from;
    MenuItem::CopyProperties(source);
    SetFont(source->font, 0.0f, 0.0f);
    SetText(source->text.EzString_v08());
    SetLineHeight(source->GetLineHeight());
    SetSpacing(source->spacing);
}

void TextItem::SetEffect(TextEffect* newEffect)
{
    if (subdivision == 1) SetSubdivision(1);
    EnableEffect();
    if (effect) delete effect;
    effect = newEffect;
}

TextEffect* TextItem::GetEffect()
{
    return effect;
}

void TextItem::EnableEffect()
{
    effectEnabled = 1;
}

void TextItem::DisableEffect()
{
    effectEnabled = 0;
}

Font* TextItem::GetFont()
{
    return font;
}

const char* TextItem::GetText()
{
    return text.EzString_v08();
}

float TextItem::GetTextWidth()
{
    TextBounds bounds;
    Layout(1, &bounds);
    return bounds.width;
}

float TextItem::GetTextHeight()
{
    TextBounds bounds;
    Layout(1, &bounds);
    return bounds.height;
}

void TextItem::GetTextBounds(TextBounds* out)
{
    if (out) Layout(1, out);
}

// Makes the glyph array n long and keeps the quads that still fit. An array of up to n + 7 glyphs stays as it is.
void TextItem::ReserveGlyphs(int n)
{
    if (!n) return;
    if (glyphs && glyphCount >= n && glyphCount < n + 8) return;
    TextGlyph* resized = (TextGlyph*)new char[n * sizeof(TextGlyph)];
    if (!resized) return;
    if (n >= glyphCount) {
        if (glyphs) memcpy(resized, glyphs, glyphCount * sizeof(TextGlyph));
        for (int i = glyphCount; i < n; i++) resized[i].quad = 0;
    } else {
        memcpy(resized, glyphs, n * sizeof(TextGlyph));
        for (int i = n; i < glyphCount; i++)
            if (glyphs[i].quad) ReleaseQuad(glyphs[i].quad);
    }
    if (glyphs) delete[] (char*)glyphs;
    glyphs = resized;
    glyphCount = n;
    MarkParentsUnreleased();
}

void TextItem::DeleteGlyphs()
{
    if (glyphs) {
        for (int i = 0; i < glyphCount; i++) {
            if (glyphs[i].quad) ReleaseQuad(glyphs[i].quad);
        }
        if (glyphs) delete[] glyphs;
        glyphs = 0;
        glyphCount = 0;
    }
}

// The same as ReserveGlyphs for the quads of the shadows, which are always exactly n.
void TextItem::ReserveGlyphShadows(int n)
{
    if (!n) return;
    if (glyphShadowCount == n && glyphShadows) return;
    EffectHandle** resized = (EffectHandle**)new char[n * sizeof(EffectHandle*)];
    if (!resized) return;
    int count = glyphShadowCount;
    if (n >= count) {
        if (glyphShadows) memcpy(resized, glyphShadows, count * sizeof(EffectHandle*));
        for (int i = glyphShadowCount; i < n; i++) resized[i] = 0;
    } else {
        memcpy(resized, glyphShadows, n * sizeof(EffectHandle*));
        for (int i = n; i < glyphShadowCount; i++) {
            if (glyphShadows[i]) ReleaseQuad(glyphShadows[i]);
        }
    }
    if (glyphShadows) delete[] glyphShadows;
    glyphShadows = resized;
    glyphShadowCount = n;
    MarkParentsUnreleased();
}

void TextItem::DeleteShadowSprites()
{
    if (!glyphShadows) return;
    for (int i = 0; i < glyphShadowCount; i++) {
        if (glyphShadows[i]) ReleaseQuad(glyphShadows[i]);
        glyphShadows[0] = 0;   // the original clears the first entry every time, not entry i
    }
    if (glyphShadows) delete[] glyphShadows;
    glyphShadows = 0;
    glyphShadowCount = 0;
}

int TextItem::HasNoSprites()
{
    int none = 0;
    if (MenuItem::HasNoSprites() && !glyphCount) none = !glyphShadowCount;
    return none;
}

void TextItem::ReleaseSprites()
{
    MenuItem::ReleaseSprites();
    DeleteGlyphs();
    DeleteShadowSprites();
}

void TextItem::SetTextStyle(float height, float letterSpacing, float justification, float width)
{
    SetLineHeight(height);
    SetSpacing(letterSpacing);
    SetJustify(justification);
    SetWrapWidth(width);
}

void TextItem::SetIndent(float x)
{
    indent = x;
}
