#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#include "game/vtab.h"
extern "C" float fn_8018C698(float a, float b);              // fmodf
struct BlendMode { S32 src, dst; };
// HUD widget (vptr at +0x198); the labels are the implementations, for members of known type.
struct Widget {
    char d00[0x14];
    S32 set;                                                    // +0x14
    S32 id;                                                     // +0x18
    S32 iw, ih;                                                 // +0x1c
    F32 x, y;                                                   // +0x24
    F32 w, h;                                                   // +0x2c
    char d34[0x50 - 0x34];
    F32 a, r, g, b;                                             // +0x50
    S32 visible;                                                // +0x60
    char d64[0x114 - 0x64];
    S32 active;                                                 // +0x114
    BlendMode blend;                                            // +0x118
    char d120[0x198 - 0x120];
    VS8(a) VS3(b)
    virtual void Init(int set, int id, int, int, int) asm("fn_802D2DE0");            // 11
    VS2(c)
    virtual void Reset() asm("fn_802D30D4");                                         // 14
    virtual void SetSize(float w, float h) asm("fn_802D3130");                       // 15
    VS3(e)
    virtual void SetPos(float x, float y) asm("fn_802D3004");                        // 19
    VS3(f)
    virtual void SetScale(float x, float y) asm("fn_802D30C8");                      // 23
    VS1(g)
    virtual void SetAngle(float deg) asm("fn_802D31EC");                             // 25
    VS1(h)
    virtual void SetAnchor(float x, float y) asm("fn_802D309C");                     // 27
    virtual void MoveTo(float x, float y);                                           // 28
    VS2(i)
    virtual void SetColor(float r, float g, float b, float a) asm("fn_802D32EC");    // 31
    VS6(j)
    virtual void SetCornerColor(int i, float r, float g, float b, float a) asm("fn_802D3728");  // 38
    VS4(k)
    virtual void SetTexRect(float x0, float y0, float x1, float y1) asm("fn_802D3848");   // 43
    VS7(l)
    virtual void Show();                                                             // 51
    VS1(m)
    virtual void Hide();                                                             // 53
    VS8(n) VS2(o)
    virtual float Width() asm("fn_802D405C");                                       // 64
    virtual float Height() asm("fn_802D4064");                                      // 65
    VS8(p) VS1(q)
    virtual float Alpha() asm("fn_802D403C");                                       // 75
    VS7(s)
    virtual void SetRect(float x0, float y0, float x1, float y1) asm("fn_802D4BDC"); // 83
};
struct Text : Widget {
    char d19c[0x1ec - 0x19c];
    void SetBox(float w, float h) asm("fn_802D8B30");
};
// Framed panel: background, title bar, four corners and four edges of five tiles, caption.
struct Panel : Widget {
    Widget back;                                                // +0x19c
    Widget topLeft;                                             // +0x338
    Widget top[5];                                              // +0x4d4
    Widget topRight;                                            // +0xce0
    Widget right[5];                                            // +0xe7c
    Widget bottomRight;                                         // +0x1688
    Widget bottom[5];                                           // +0x1824
    Widget bottomLeft;                                          // +0x2030
    Widget left[5];                                             // +0x21cc
    Widget title;                                               // +0x29d8
    Text text;                                                  // +0x2b74
    F32 textX, textY;                                           // +0x2d60
    F32 shiftX, shiftY;                                         // +0x2d68
    float TitleHeight() asm("fn_802DBF80");
};
// Lays out the frame around the panel (corners, tiled edges, texture parts) and colours it.
extern "C" void fn_802DAA14(Panel* p)
{
    float mx = 20.0f;
    float my = 30.0f;
    if (!p->active || !p->visible) return;
    if (p->set) {
        if (p->id == 0x12345678) {
            p->back.Init(p->set, p->id, 0, 1, 1);
            p->title.Init(p->set, p->id, 0, 1, 1);
            p->topLeft.Init(p->set, p->id, 0, 1, 1);
            p->topRight.Init(p->set, p->id, 0, 1, 1);
            p->bottomRight.Init(p->set, p->id, 0, 1, 1);
            p->bottomLeft.Init(p->set, p->id, 0, 1, 1);
            for (int i = 0; i < 5; i++) {
                p->top[i].Init(p->set, p->id, 0, 1, 1);
                p->right[i].Init(p->set, p->id, 0, 1, 1);
                p->bottom[i].Init(p->set, p->id, 0, 1, 1);
                p->left[i].Init(p->set, p->id, 0, 1, 1);
            }
            p->topLeft.SetSize(4.0f, 4.0f);
            p->topRight.SetSize(4.0f, 4.0f);
            p->bottomRight.SetSize(4.0f, 4.0f);
            p->bottomLeft.SetSize(4.0f, 4.0f);
        } else {
            p->back.Init(p->set, p->id, 0, 1, 1);
            p->title.Init(p->set, p->id, 0, 1, 1);
            p->topRight.Init(p->set, p->id + 1, 0, 1, 1);
            p->bottomRight.Init(p->set, p->id + 1, 0, 1, 1);
            p->bottomRight.SetAngle(90.0f);
            p->topLeft.Init(p->set, p->id + 1, 0, 1, 1);
            p->topLeft.SetScale(-1.0f, 1.0f);
            p->bottomLeft.Init(p->set, p->id + 1, 0, 1, 1);
            p->bottomLeft.SetScale(-1.0f, 1.0f);
            p->bottomLeft.SetAngle(-90.0f);
            for (int i = 0; i < 5; i++) {
                p->top[i].Init(p->set, p->id + 2, 0, 1, 1);
                p->top[i].Reset();
                p->top[i].MoveTo(0.0f, -p->shiftY);
                p->right[i].Init(p->set, p->id + 2, 0, 1, 1);
                p->right[i].SetAngle(-90.0f);
                p->right[i].SetScale(1.0f, -1.0f);
                p->right[i].MoveTo(p->top[i].Height() + p->shiftX, p->top[i].Width());
                p->left[i].Init(p->set, p->id + 2, 0, 1, 1);
                p->left[i].SetAngle(90.0f);
                p->left[i].SetScale(1.0f, -1.0f);
                p->left[i].MoveTo(-p->shiftX, 0.0f);
                p->bottom[i].Init(p->set, p->id + 2, 0, 1, 1);
                p->bottom[i].SetAngle(180.0f);
                p->bottom[i].MoveTo(p->top[i].Width(), p->top[i].Height() + p->shiftY);
            }
            p->topLeft.Reset();
            p->topRight.Reset();
            p->bottomRight.Reset();
            p->bottomLeft.Reset();
            for (int i = 0; i < 5; i++) {
                p->top[i].Reset();
                p->bottom[i].Reset();
                p->right[i].Reset();
                p->left[i].Reset();
            }
        }
        float x0 = -mx;
        float y0 = -my;
        float ix = x0 + p->topLeft.w + mx;
        float iy = y0 + p->topLeft.h + my;
        float x1 = x0 + p->w - p->bottomRight.w + mx * 2.0f;
        float y1 = y0 + p->h - p->bottomRight.h + my * 2.0f;
        float iw = x1 - ix;
        float ih = y1 - iy;
        int i;
        p->topLeft.SetPos(x0 + p->topLeft.Width(), y0);
        p->topRight.SetPos(x1, y0);
        p->bottomRight.SetPos(x1 + p->bottomRight.Width(), y1);
        p->bottomLeft.SetPos(x0, y1);
        for (i = 0; i < 5; i++) {
            p->top[i].SetPos(p->top[0].Width() * 0.5f + x0 - 16.0f + p->top[0].Width() * (float)i, p->top[0].Height() * 0.5f + y0 - 8.0f);
            p->bottom[i].SetPos(p->bottom[0].Width() * 0.5f + x0 - 16.0f + p->top[0].Width() * (float)i, p->bottom[0].Height() * 0.5f + y1 + 8.0f);
            p->left[i].SetPos(p->left[0].Height() * 0.5f + x0 - 8.0f, p->left[0].Width() * 0.5f + y0 - 16.0f + p->top[0].Width() * (float)i);
            p->right[i].SetPos(p->right[0].Height() * 0.5f + x1 + 8.0f, p->right[0].Width() * 0.5f + y0 - 16.0f + p->top[0].Width() * (float)i);
        }
        float lx = iw + mx * 2.0f;
        float ly = ih + my * 2.0f;
        int nx = (int)(lx / 128.0f);
        int ny = (int)(ly / 128.0f);
        if (fn_8018C698(lx, p->top[0].Width()) > p->topLeft.Width() * 0.5f) nx++;
        if (fn_8018C698(ly, p->top[0].Width()) > p->topLeft.Width() * 0.5f) ny++;
        float v = ih / p->topLeft.Height() * 0.5f + 1.0f;
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        float u = iw / p->topLeft.Width() * 0.5f + 1.0f;
        if (u < 0.0f) u = 0.0f;
        if (u > 1.0f) u = 1.0f;
        p->topLeft.SetRect(0.0f, 0.0f, u, v);
        p->topRight.SetRect(1.0f - u, 0.0f, 1.0f, v);
        p->bottomRight.SetRect(1.0f - u, 1.0f - v, 1.0f, 1.0f);
        p->bottomLeft.SetRect(0.0f, 1.0f - v, u, 1.0f);
        for (i = 0; i < 5; i++) {
            p->top[i].SetRect(0.0f, 0.0f, 1.0f, v);
            p->right[i].SetRect(1.0f - u, 0.0f, 1.0f, 1.0f);
            p->bottom[i].SetRect(0.0f, 1.0f - v, 1.0f, 1.0f);
            p->left[i].SetRect(0.0f, 0.0f, u, 1.0f);
        }
        if (iw < 0.0f) iw = 0.0f;
        if (ih < 0.0f) ih = 0.0f;
        for (i = 0; i < 5; i++) {
            p->top[i].Hide();
            p->bottom[i].Hide();
            p->left[i].Hide();
            p->right[i].Hide();
        }
        for (i = 0; i < nx; i++) {
            p->top[i].Show();
            p->bottom[i].Show();
        }
        for (i = 0; i < ny; i++) {
            p->left[i].Show();
            p->right[i].Show();
        }
        float tw = (float)p->top[0].iw;
        float th = (float)p->left[0].ih;
        if (tw < iw) tw = iw;
        if (th < ih) th = ih;
        p->topLeft.SetTexRect(0.0f, 0.0f, 1.0f, 1.0f);
        p->bottomLeft.SetTexRect(0.0f, 0.0f, 1.0f, 1.0f);
        p->topRight.SetTexRect(0.0f, 0.0f, 1.0f, 1.0f);
        p->bottomRight.SetTexRect(0.0f, 0.0f, 1.0f, 1.0f);
        for (i = 0; i < 5; i++) {
            p->left[i].SetTexRect(0.0f, 0.0f, 1.0f, ih / th);
            p->top[i].SetTexRect(0.0f, 0.0f, iw / tw, 1.0f);
            p->right[i].SetTexRect(0.0f, 0.0f, 1.0f, ih / th);
            p->bottom[i].SetTexRect(0.0f, 0.0f, iw / tw, 1.0f);
        }
        p->back.SetPos(ix - mx, iy - my);
        p->back.SetSize(iw + mx, ih + my);
        p->title.SetPos(ix - mx, iy - my);
        p->title.SetSize(iw + mx, p->TitleHeight());
        p->topLeft.SetColor(p->r, p->g, p->b, p->a);
        p->topRight.SetColor(p->r, p->g, p->b, p->a);
        p->bottomRight.SetColor(p->r, p->g, p->b, p->a);
        p->bottomLeft.SetColor(p->r, p->g, p->b, p->a);
        for (i = 0; i < 5; i++) {
            p->top[i].SetColor(p->r, p->g, p->b, p->a);
            p->right[i].SetColor(p->r, p->g, p->b, p->a);
            p->bottom[i].SetColor(p->r, p->g, p->b, p->a);
            p->left[i].SetColor(p->r, p->g, p->b, p->a);
        }
        p->back.SetCornerColor(0, 0.322f, 0.616f, 0.733f, p->back.Alpha());
        p->back.SetCornerColor(1, 0.322f, 0.616f, 0.733f, p->back.Alpha());
        p->back.SetCornerColor(2, 0.0f, 0.031f, 0.259f, p->back.Alpha());
        p->back.SetCornerColor(3, 0.0f, 0.031f, 0.259f, p->back.Alpha());
        p->title.SetCornerColor(0, 0.118f, 0.216f, 0.529f, p->title.Alpha());
        p->title.SetCornerColor(1, 0.118f, 0.216f, 0.529f, p->title.Alpha());
        p->title.SetCornerColor(2, 0.047f, 0.118f, 0.286f, p->title.Alpha());
        p->title.SetCornerColor(3, 0.047f, 0.118f, 0.286f, p->title.Alpha());
        p->back.blend = p->blend;
        p->title.blend = p->blend;
        p->topLeft.blend = p->blend;
        p->topRight.blend = p->blend;
        p->bottomRight.blend = p->blend;
        p->bottomLeft.blend = p->blend;
        for (i = 0; i < 5; i++) {
            p->top[i].blend = p->blend;
            p->right[i].blend = p->blend;
            p->bottom[i].blend = p->blend;
            p->left[i].blend = p->blend;
        }
    }
    p->text.SetAnchor(p->textX, p->textY);
    p->text.SetPos(p->w * p->textX, p->h * p->textY);
    p->text.SetBox(p->back.w, p->back.h);
    if (!p->set) p->text.SetBox(p->w, p->h);
}
