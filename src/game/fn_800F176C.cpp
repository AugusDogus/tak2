// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_802D3ED8(void* p, int a, int b, int c, int d);           // text widget constructor
void fn_802D3300(char*, int, int, int, int);                     // colour
void fn_802D30C8(char*, float, float);                           // scale
void fn_802D309C(void*, float, float);                           // anchor
void fn_802D3004(void*, float, float);                           // position
void fn_802D89C8(char*, float, float, float, float, float);      // shadow
void fn_802D3E3C(void*);                                         // register
}
// Owns .rodata 0x8035E340-0x8035E360 (1.5, 0.5, 320, 200, 32, -2, 0, 240): the literals are used only here.
// Builds the two centred white text widgets of a message screen: the title (+0x678, scale 1.5, at 320/200) and the
// body (+0x864, at 320/240), both with a 32-unit shadow.
extern "C" void fn_800F176C(char* s)
{
    char* title = s + 0x678;
    fn_802D3ED8(title, 1, 0xff, 2, 2);
    fn_802D3300(title, 0xff, 0xff, 0xff, 0xff);
    char* body = s + 0x864;
    fn_802D30C8(title, 1.5f, 1.5f);
    fn_802D309C(title, 0.5f, 0.5f);
    fn_802D3004(title, 320.0f, 200.0f);
    fn_802D89C8(title, 32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    fn_802D3E3C(title);
    fn_802D3ED8(body, 1, 0xff, 2, 2);
    fn_802D3300(body, 0xff, 0xff, 0xff, 0xff);
    fn_802D309C(body, 0.5f, 0.5f);
    fn_802D3004(body, 320.0f, 240.0f);
    fn_802D89C8(body, 32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    fn_802D3E3C(body);
}
