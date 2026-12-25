// MenuItem: setters of the size, position, colours and shadow, fades, visibility, animators, matrices and bounds.
#define OWNS_802D309C
#include "game/functions.h"
#include "math/geom.h"
#include "game/text.h"

const float kByteToUnit = 1.0f / 255.0f;    // colour component 0..255 to 0..1

// Compares the bits of a float with zero: -0.0f does not count as zero.
static inline int IsZeroBits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i == 0;
}

// m applied to the point (x, y, 0).
static inline Vec3f TransformXY(const Mtx44* m, float x, float y)
{
    return Vec3f(x * m->m[0][0] + y * m->m[1][0] + m->m[3][0], x * m->m[0][1] + y * m->m[1][1] + m->m[3][1],
                 x * m->m[0][2] + y * m->m[1][2] + m->m[3][2]);
}

// The pivot is a fraction of the size.
void MenuItem::SetPivot(float x, float y)
{
    props.pivot.x = x;
    props.pivot.y = y;
}

void MenuItem::SetOffset(float x, float y)
{
    props.offset.x = x;
    props.offset.y = y;
}

void MenuItem::GetOffset(F32* x, F32* y)
{
    *x = props.offset.x;
    *y = props.offset.y;
}

void MenuItem::SetScale(float x, float y)
{
    props.scale.x = x;
    props.scale.y = y;
}

void MenuItem::UseImageSize()
{
    props.width = (float)props.imageWidth;
    props.height = (float)props.imageHeight;
}

void MenuItem::SetSize(float w, float h)
{
    SetWidth(w);
    SetHeight(h);
}

void MenuItem::SetWidth(float w) { props.width = w; }

void MenuItem::SetHeight(float h) { props.height = h; }

void MenuItem::AddSize(float w, float h) { SetSize(props.width + w, props.height + h); }

void MenuItem::SetRotation(float degrees) { props.rotation = degrees; }

void MenuItem::SetLayer(int n) { props.layer = n; }

void MenuItem::Move(float dx, float dy) { SetPos(props.pos.x + dx, props.pos.y + dy); }

void MenuItem::MultiplyScale(float x, float y) { SetScale(props.scale.x * x, props.scale.y * y); }

void MenuItem::Rotate(float degrees) { SetRotation(props.rotation + degrees); }

void MenuItem::CopyColor(const MenuItem* from)
{
    if (!from) return;
    props.color.a = from->props.color.a;
    props.color.r = from->props.color.r;
    props.color.g = from->props.color.g;
    props.color.b = from->props.color.b;
}

void MenuItem::SetColor(float r, float g, float b, float a)
{
    props.color.a = a;
    props.color.r = r;
    props.color.g = g;
    props.color.b = b;
}

void MenuItem::SetColorRGBA8(int r, int g, int b, int a)
{
    SetColor((float)r * kByteToUnit, (float)g * kByteToUnit, (float)b * kByteToUnit, (float)a * kByteToUnit);
}

// Colour as 0xRRGGBBAA.
void MenuItem::SetColorPacked(U32 rgba)
{
    props.color.a = (float)(int)(rgba & 0xFF) * kByteToUnit;
    props.color.r = (float)(rgba >> 24) * kByteToUnit;
    props.color.g = (float)(int)((rgba >> 16) & 0xFF) * kByteToUnit;
    props.color.b = (float)(int)((rgba >> 8) & 0xFF) * kByteToUnit;
}

void MenuItem::SetAlpha(float a) { props.color.a = a; }

void MenuItem::SetTreeColor(float r, float g, float b, float a)
{
    props.treeColor.a = a;
    props.treeColor.r = r;
    props.treeColor.g = g;
    props.treeColor.b = b;
}

void MenuItem::SetTreeColorRGBA8(int r, int g, int b, int a)
{
    SetTreeColor((float)r * kByteToUnit, (float)g * kByteToUnit, (float)b * kByteToUnit, (float)a * kByteToUnit);
}

// Adds a colour to all four corners, clamped to 0..1.
void MenuItem::AddCornerColors(float r, float g, float b, float a)
{
    for (int i = 0; i < 4; i++) {
        float red = props.corners[i].r + r;
        float green = props.corners[i].g + g;
        float blue = props.corners[i].b + b;
        float alpha = props.corners[i].a + a;
        if (red < 0.0f) red = 0.0f;
        if (red > 1.0f) red = 1.0f;
        if (green < 0.0f) green = 0.0f;
        if (green > 1.0f) green = 1.0f;
        if (blue < 0.0f) blue = 0.0f;
        if (blue > 1.0f) blue = 1.0f;
        if (alpha < 0.0f) alpha = 0.0f;
        if (alpha > 1.0f) alpha = 1.0f;
        SetCornerColor(i, red, green, blue, alpha);
    }
}

// Moves the colour towards the given one: t = 0 keeps it, t = 1 replaces it.
void MenuItem::BlendColor(float r, float g, float b, float a, float t)
{
    float keep = 1.0f - t;
    SetColor(props.color.r * keep + t * r, props.color.g * keep + t * g, props.color.b * keep + t * b,
             props.color.a * keep + t * a);
}

void MenuItem::SetCornerColor(int i, float r, float g, float b, float a)
{
    i &= 3;
    props.corners[i].r = r;
    props.corners[i].g = g;
    props.corners[i].b = b;
    props.corners[i].a = a;
}

void MenuItem::SetCornerColorRGBA8(int i, int r, int g, int b, int a)
{
    i &= 3;
    props.corners[i].r = (float)r * kByteToUnit;
    props.corners[i].g = (float)g * kByteToUnit;
    props.corners[i].b = (float)b * kByteToUnit;
    props.corners[i].a = (float)a * kByteToUnit;
}

void MenuItem::SetCornerOffset(int i, float x, float y)
{
    props.corners[i & 3].x = x;
    props.corners[i & 3].y = y;
}

void MenuItem::SetCornerUV(int i, float u, float v)
{
    props.corners[i & 3].u = u;
    props.corners[i & 3].v = v;
}

void MenuItem::SetUVRect(float u0, float v0, float u1, float v1)
{
    props.corners[0].u = u0;
    props.corners[0].v = v0;
    props.corners[1].u = u1;
    props.corners[2].v = v1;
    props.corners[3].u = u0;
    props.corners[1].v = v0;
    props.corners[2].u = u1;
    props.corners[3].v = v1;
}

void MenuItem::MenuItem_v44(float r, float g, float b, float a) { SetColor(r, g, b, a); }

void MenuItem::MenuItem_v45(int r, int g, int b, int a) { SetColorRGBA8(r, g, b, a); }

// Runs one animator from the current value to another within time seconds. A macro: an inline function
// would keep the address of the animator in a register.
#define FADE(anim, from, time, to) \
    anim.ClearKeys();              \
    anim.SetKey(0.0f, from);       \
    anim.SetKey(time, to);         \
    anim.SetSmooth(1);             \
    anim.Restart(0)

void MenuItem::FadeColorTo(float time, float r, float g, float b, float a)
{
    if (!anims) EnsureAnimSet(0);
    FADE(anims->color.r, props.color.r, time, r);
    FADE(anims->color.g, props.color.g, time, g);
    FADE(anims->color.b, props.color.b, time, b);
    FADE(anims->color.a, props.color.a, time, a);
}

void MenuItem::FadeTreeColorTo(float time, float r, float g, float b, float a)
{
    if (!anims) EnsureAnimSet(0);
    FADE(anims->treeColor.r, props.treeColor.r, time, r);
    FADE(anims->treeColor.g, props.treeColor.g, time, g);
    FADE(anims->treeColor.b, props.treeColor.b, time, b);
    FADE(anims->treeColor.a, props.treeColor.a, time, a);
}

void MenuItem::FadeAlphaTo(float time, float a)
{
    if (!anims) EnsureAnimSet(0);
    FADE(anims->color.a, props.color.a, time, a);
}

void MenuItem::Toggle()
{
    if (props.visible) HideSelf();
    else ShowSelf();
}

void MenuItem::ShowSelf() { props.visible = 1; }

void MenuItem::Show()
{
    ShowSelf();
    for (MenuItem* child = firstChild; child; child = child->next) child->Show();
}

void MenuItem::HideSelf() { props.visible = 0; }

void MenuItem::Hide()
{
    HideSelf();
    for (MenuItem* child = firstChild; child; child = child->next) child->Hide();
}

void MenuItem::EnableShadow() { props.shadow = 1; }

void MenuItem::DisableShadow() { props.shadow = 0; }

void MenuItem::SetShadowOffset(int x, int y)
{
    props.shadowX = x;
    props.shadowY = y;
}

void MenuItem::SetShadowAlpha(int a) { props.shadowAlpha = a; }

void MenuItem::SetShadow(int on, int alpha, int x, int y)
{
    props.shadow = on;
    props.shadowAlpha = alpha;
    props.shadowX = x;
    props.shadowY = y;
}

// Makes the animators of this item in the given layer, or clears the keys of those it has.
void MenuItem::EnsureAnimSet(int layer)
{
    if (!anims) {
        anims = new MenuItemAnimSet;
        if (!anims) return;
        anims->Bind(this);
        anims->SetLayers(layer);
        if (!anims) return;
    }
    anims->ClearAllKeys();
}

void MenuItem::DestroyAnimSet()
{
    if (anims) delete anims;
    anims = 0;
}

// Visible, not fully transparent and with a texture database.
int MenuItem::IsDrawable()
{
    if (!props.visible) return 0;
    if (props.color.a != 0.0f) {
        int textured = 0;
        if (props.textures) textured = 1;
        return textured;
    }
    return 0;
}

int MenuItem::IsNotDrawable() { return IsDrawable() ^ 1; }

float MenuItem::GetAlpha() { return props.color.a; }

EffectHandle* MenuItem::GetSprite()
{
    EffectHandle* quad = 0;
    if (sprites.quads) quad = sprites.quads[0];
    return quad;
}

float MenuItem::GetWidth() { return props.width; }

float MenuItem::GetHeight() { return props.height; }

// Scales about the pivot, rotates about z, then moves to the position plus the offset.
void MenuItem::BuildLocalMatrix(Mtx44* out)
{
    float w = props.width;
    float h = props.height;
    if (IsZeroBits(w)) w = (float)props.imageWidth;
    if (IsZeroBits(h)) h = (float)props.imageHeight;
    // Written out: Mtx44::SetScale with a separate row 3 stores in another order.
    out->m[0][0] = props.scale.x;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = props.scale.y;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = w * -props.pivot.x * props.scale.x;
    out->m[3][1] = h * -props.pivot.y * props.scale.y;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    if (IsZeroBits(props.rotation)) {
        out->m[3][0] += props.pos.x + props.offset.x;
        out->m[3][1] += props.pos.y + props.offset.y;
    } else {
        out->RotateZ(Rad(props.rotation));
        out->PostTranslate(props.pos.x + props.offset.x, props.pos.y + props.offset.y, 0.0f);
    }
}

// The corners of the drawn part, transformed by m.
void MenuItem::GetCorners(const Mtx44* m, Vec3f* out)
{
    float w = props.width;
    float h = props.height;
    if (IsZeroBits(w)) w = (float)props.imageWidth;
    if (IsZeroBits(h)) h = (float)props.imageHeight;
    for (int i = 0; i < 4; i++) {
        float x = props.clip[i].x * w + props.corners[i].x;
        float y = props.clip[i].y * h + props.corners[i].y;
        out[i] = TransformXY(m, x, y);
    }
}

Mtx44 MenuItem::GetLocalMatrix()
{
    Mtx44 m;
    BuildLocalMatrix(&m);
    return m;
}

Mtx44 MenuItem::GetWorldMatrix()
{
    if (!parent) return GetLocalMatrix();
    Mtx44 local = GetLocalMatrix();
    Mtx44 world = parent->GetWorldMatrix();
    return local * world;
}

// Bounding rectangle of the transformed corners of this item.
void MenuItem::GetBounds(F32* left, F32* top, F32* right, F32* bottom)
{
    Mtx44 world = GetWorldMatrix();
    Vec3f corners[4];
    GetCorners(&world, corners);
    *left = *right = corners[0].x;
    *top = *bottom = corners[0].y;
    for (int i = 1; i < 4; i++) {
        if (*left > corners[i].X()) *left = corners[i].X();
        if (*top > corners[i].Y()) *top = corners[i].Y();
        if (*right < corners[i].X()) *right = corners[i].X();
        if (*bottom < corners[i].Y()) *bottom = corners[i].Y();
    }
}

// Bounding rectangle of this item and everything below it.
void MenuItem::GetTreeBounds(F32* left, F32* top, F32* right, F32* bottom)
{
    GetBounds(left, top, right, bottom);
    for (MenuItem* child = firstChild; child; child = child->next) {
        float l;
        float t;
        float r;
        float b;
        child->GetTreeBounds(&l, &t, &r, &b);
        if (*left > l) *left = l;
        if (*top > t) *top = t;
        if (*right < r) *right = r;
        if (*bottom < b) *bottom = b;
    }
}
