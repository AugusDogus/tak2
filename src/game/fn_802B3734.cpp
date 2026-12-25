#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Color { unsigned char r, g, b, a; };
struct Gfx { S32 width; S32 height; char pad08[0x4c]; S32 fade; U32 blur; };
struct TexCoord { F32 u, v; };
struct Render { char pad[0x3c]; GP(char) efb; S32 efbArg; };
extern "C" {
extern Gfx lbl_803A9380;
extern F32 lbl_803DA594[];             // matrix
extern TexCoord lbl_803DA5C4[4];            // quad texture coordinates
extern GP(Render) lbl_804058E4;
int fn_802B7DF8(void);
void fn_802BA2C4(int);                   // select matrix
void fn_802BA170(void);                  // push
void fn_802BA254(void);                  // pop
void fn_802B96B4(void);                  // identity
void fn_802B9D70(float, float, float, float, float, float);   // ortho
void fn_802B23A0(int);
void fn_802B8E6C(int, int, int, F32*);
void fn_802B8F4C(int, int, int, struct TexCoord*);
void fn_802B8D7C(int);
void fn_802B8DF0(int);
void fn_802B1920(int, int);              // set render state
int fn_802B2070(Color*);                 // pack colour
void DCFlushRange(void*, int);
int fn_802B7B4C(void);
void fn_802B22BC(int, int, int, int, int, int, int);
void fn_80323820(char*, int);
void fn_802B8FE0(int, int, int);
}
static inline int Min(int a, int b) { if (a < b) return a; return b; }
// Draw the screen-blur overlay: the copied frame, shrunk by blur/8 pixels, with alpha 2 * fade.
extern "C" void fn_802B3734(void)
{
    Gfx* g = &lbl_803A9380;
    if (!g->fade) return;
    if (!fn_802B7DF8()) return;
    fn_802BA2C4(0);
    fn_802BA170();
    fn_802B96B4();
    fn_802B9D70(0.0f, 1.0f, 0.0f, 1.0f, -1.0f, 1.0f);
    fn_802BA2C4(1);
    fn_802BA170();
    fn_802B96B4();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA170();
    fn_802B96B4();
    fn_802B8E6C(3, 1, 0, lbl_803DA594);
    fn_802B8F4C(2, 1, 0, lbl_803DA5C4);
    fn_802B8D7C(0);
    fn_802B8D7C(3);
    fn_802B8DF0(1);
    fn_802B8DF0(2);
    fn_802B1920(2, 2);
    fn_802B1920(5, 0);
    fn_802B1920(0x17, 0);
    Color c;
    c.r = -1;
    c.g = -1;
    c.b = -1;
    c.a = Min(g->fade * 2, 0xff);
    fn_802B1920(0x16, fn_802B2070(&c));
    float d = (float)g->blur * 0.125f;
    float u = d / (float)g->width;
    float v = d / (float)g->height;
    lbl_803DA5C4[0].u = u;
    lbl_803DA5C4[1].v = v;
    lbl_803DA5C4[0].v = v;
    lbl_803DA5C4[3].u = u;
    lbl_803DA5C4[1].u = 1.0 - u;
    lbl_803DA5C4[2].u = 1.0 - u;
    lbl_803DA5C4[2].v = 1.0 - v;
    lbl_803DA5C4[3].v = 1.0 - v;
    DCFlushRange(lbl_803DA5C4, 0x20);
    fn_802B22BC(0, 1, fn_802B7B4C(), 3, 0, 0, 1);
    fn_802B22BC(1, 0, 0, 0, 0, 0, 0);
    fn_80323820(lbl_804058E4->efb, lbl_804058E4->efbArg);
    fn_802B8FE0(5, 0, 4);
    fn_802BA2C4(0);
    fn_802BA254();
    fn_802BA2C4(1);
    fn_802BA254();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA254();
}
