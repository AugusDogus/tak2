#include "port/types.h"
#include "game/vtab.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct ItemBase {
    char d[0x198];
    VS8(a) VS7(b)
    virtual void SetSize(float, float);
    VS3(c)
    virtual void SetPos(float, float);
    VS3(d)
    virtual void SetScale(float, float);
    VS3(e)
    virtual void SetPivot(float, float);
    VS8(f) VS8(g) VS8(h) VS8(i) VS4(j)
    virtual float Width();
    virtual float Height();
};
struct Item : ItemBase { char p19c[0x348 - 0x19c]; char text[0x1ec]; F32 sx, sy; char p53c[4]; };
struct Size { F32 w, h; };
struct Row { char pad[0x2c]; F32 width, height; char p34[0x19c - 0x34]; Item items[12]; S32 overlap; };
extern "C" {
float fn_802D8B28(void*);
void fn_802D5154(void*);
}
// The bits of a float as an integer: a cheap test of its sign and an ordered compare of positive values.
static inline int Bits(float x)
{
    union { float f; int i; } u;
    u.f = x;
    return u.i;
}
extern "C" void fn_802C8EE8(Row* o)
{
    float maxH = 0.0f;
    float total = 0.0f;
    float sx = 1.0f;
    float sy = 1.0f;
    int n = 0;
    unsigned i;
    Size size[12];
    for (i = 0; i < 12; i++) {
        size[i].w = o->items[i].Width() + 6.0f;
        size[i].h = o->items[i].Height();
        if (Bits(size[i].w) > 0 && Bits(size[i].h) > 0) {
            n++;
            if (!(maxH >= size[i].h)) maxH = size[i].h;
            total += size[i].w;
        }
    }
    if (Bits(o->width) == 0) o->width = total;
    if (Bits(o->height) == 0) o->height = maxH;
    if (Bits(o->width) < Bits(total)) sx = o->width / total;
    if (Bits(o->height) < Bits(maxH)) sy = o->height / maxH;
    float rest = o->width - total;
    float gap = 0.0f;
    if (n > 2 && Bits(rest) > 0) gap = rest / (float)(n - 1);
    float y = o->height * 0.5f;
    float x = 0.0f;
    if (n == 2) {
        x = rest * 0.33f;
        gap = x;
    } else if (n == 1) {
        x = rest * 0.5f;
    }
    for (i = 0; i < 12; i++) {
        float kx = o->items[i].sx;
        float ky = o->items[i].sy;
        if (kx == 0.0f) kx = 1.0f;
        if (ky == 0.0f) ky = 1.0f;
        if (!o->overlap) {
            if (Bits(size[i].w) > 0 && Bits(size[i].h) > 0) {
                x += size[i].w * 0.5f;
                o->items[i].SetSize(size[i].w, maxH);
                o->items[i].SetPos(x * sx, y * sy);
                o->items[i].SetScale(sx * kx, sy * ky);
                o->items[i].SetPivot(0.5f, 0.5f);
                x = x + size[i].w * 0.5f + gap;
            }
        } else {
            o->items[i].SetSize(size[i].w, maxH);
            o->items[i].SetPos(-0.5f * o->items[i].Width() * fn_802D8B28(o->items[i].text), 0.0f);
            o->items[i].SetScale(kx, ky);
            o->items[i].SetPivot(0.0f, 0.0f);
        }
    }
    fn_802D5154(o);
}
