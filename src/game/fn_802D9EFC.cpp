#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802D2690(void* page);
void Sphere__SetTexture(void* w, int a, int b, int z, int one, int one2);
void fn_802D3130(void* w, float x, float y);
void fn_802D30C8(void* w, float x, float y);
void fn_802D31EC(void* w, float x);
void fn_802D30D4(void* w);
void fn_802D31F4(void* w, int v);
float fn_802D405C(void* w);
float fn_802D4064(void* w);
}
struct Widget {
    char pad[0x14];
    S32 set;                                                     // +0x14 texture set
    S32 image;                                                   // +0x18 0x12345678 = none
    char pad1c[0x17c];
    VS8(a) VS3(b)
    virtual void SetImage(int a, int b, int z, int one, int one2);   // 11
    VS2(c)
    virtual void UseImageSize();                                 // 14
    virtual void SetSize(float x, float y);                      // 15
    VS7(e)
    virtual void SetScale(float x, float y);                     // 23
    virtual void s24();
    virtual void SetRot(float x);                                // 25
    VS8(f) VS8(g) VS7(h)
    virtual void SetDepth(int v);                                // 49
    VS8(i) VS6(j)
    virtual float Width();                                       // 64
    virtual float Height();                                      // 65
};
struct Page : Widget {
    VS8(k) VS8(l) VS8(m) VS8(n) VS5(o)
    virtual void SetTitle(char* s, float x, float y);            // 102
    Widget label;                        // +0x19c
    Widget topLeft;                      // +0x338
    Widget top[5];                       // +0x4d4
    Widget topRight;                     // +0xce0
    Widget right[5];                     // +0xe7c
    Widget bottomRight;                  // +0x1688
    Widget bottom[5];                    // +0x1824
    Widget bottomLeft;                   // +0x2030
    Widget left[5];                      // +0x21cc
    Widget back;                         // +0x29d8
};
// Panel with a frame: corners, five pieces per edge, background and title.
extern "C" void fn_802D9EFC(Page* p)
{
    fn_802D2690(p);
    if (p->image == 0x12345678) {
        Sphere__SetTexture(&p->label, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->back, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->topLeft, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->topRight, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->bottomRight, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->bottomLeft, p->set, p->image, 0, 1, 1);
        fn_802D3130(&p->topLeft, 4.0f, 4.0f);
        fn_802D3130(&p->topRight, 4.0f, 0.0f);
        fn_802D3130(&p->bottomRight, 4.0f, 4.0f);
        fn_802D3130(&p->bottomLeft, 4.0f, 4.0f);
        for (int i = 0; i < 5; i++) {
            p->top[i].SetImage(p->set, p->image, 0, 1, 1);
            p->right[i].SetImage(p->set, p->image, 0, 1, 1);
            p->bottom[i].SetImage(p->set, p->image, 0, 1, 1);
            p->left[i].SetImage(p->set, p->image, 0, 1, 1);
            p->top[i].SetSize(4.0f, 4.0f);
            p->right[i].SetSize(4.0f, 0.0f);
            p->bottom[i].SetSize(4.0f, 4.0f);
            p->left[i].SetSize(4.0f, 4.0f);
        }
    } else {
        Sphere__SetTexture(&p->label, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->back, p->set, p->image, 0, 1, 1);
        Sphere__SetTexture(&p->topRight, p->set, p->image + 1, 0, 1, 1);
        Sphere__SetTexture(&p->bottomRight, p->set, p->image + 1, 0, 1, 1);
        fn_802D31EC(&p->bottomRight, 90.0f);
        Sphere__SetTexture(&p->topLeft, p->set, p->image + 1, 0, 1, 1);
        fn_802D30C8(&p->topLeft, -1.0f, 1.0f);
        Sphere__SetTexture(&p->bottomLeft, p->set, p->image + 1, 0, 1, 1);
        fn_802D30C8(&p->bottomLeft, -1.0f, 1.0f);
        fn_802D31EC(&p->bottomLeft, -90.0f);
        for (int i = 0; i < 5; i++) {
            p->top[i].SetImage(p->set, p->image + 2, 0, 1, 1);
            p->right[i].SetImage(p->set, p->image + 2, 0, 1, 1);
            p->right[i].SetRot(90.0f);
            p->right[i].SetScale(1.0f, -1.0f);
            p->left[i].SetImage(p->set, p->image + 2, 0, 1, 1);
            p->left[i].SetRot(-90.0f);
            p->left[i].SetScale(1.0f, -1.0f);
            p->bottom[i].SetImage(p->set, p->image + 2, 0, 1, 1);
        }
        fn_802D30D4(&p->topLeft);
        fn_802D30D4(&p->topRight);
        fn_802D30D4(&p->bottomRight);
        fn_802D30D4(&p->bottomLeft);
        for (int i = 0; i < 5; i++) {
            p->top[i].UseImageSize();
            p->right[i].UseImageSize();
            p->bottom[i].UseImageSize();
            p->left[i].UseImageSize();
        }
    }
    p->SetTitle("", 0.5f, 0.0f);
    fn_802D31F4(&p->label, -50);
    fn_802D31F4(&p->topLeft, -50);
    fn_802D31F4(&p->topRight, -50);
    fn_802D31F4(&p->bottomRight, -50);
    fn_802D31F4(&p->bottomLeft, -50);
    for (int i = 0; i < 5; i++) {
        p->top[i].SetDepth(-52);
        p->right[i].SetDepth(-52);
        p->bottom[i].SetDepth(-52);
        p->left[i].SetDepth(-52);
    }
    fn_802D31F4(&p->back, -51);
    float w = fn_802D405C(&p->topLeft);
    w += p->top[0].Width();
    w += fn_802D405C(&p->topRight);
    float h = fn_802D4064(&p->topLeft);
    h += p->left[0].Height();
    h += fn_802D4064(&p->bottomLeft);
    p->SetSize(w, h);
}
