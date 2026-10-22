#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern S32 lbl_80404E94;
extern const F32 lbl_8034D020[], lbl_8034D024[], lbl_8034D028[], lbl_8034D02C[], lbl_8034D030[], lbl_8034D034[], lbl_8034D038[], lbl_8034D03C[], lbl_8034D040[], lbl_8034D044[], lbl_8034D048[], lbl_8034D04C[], lbl_8034D050[], lbl_8034D054[], lbl_8034D058[], lbl_8034D05C[], lbl_8034D060[], lbl_8034D064[], lbl_8034D068[], lbl_8034D06C[], lbl_8034D070[], lbl_8034D074[], lbl_8034D078[], lbl_8034D07C[], lbl_8034D080[], lbl_8034D084[], lbl_8034D088[];
extern char lbl_8034CC00[], lbl_8034CC14[], lbl_8034CC1C[], lbl_8034CFD4[], lbl_8034CFDC[], lbl_8034CFE4[];
extern char lbl_8034CFF0[], lbl_8034CFFC[], lbl_8034D004[], lbl_8034D00C[], lbl_8034D014[];
float fn_802D2388(void);                 // screen width
float fn_802D23D4(void);                 // screen height
void fn_802D32EC(char*, float, float, float, float);   // colour
void fn_802C8A1C(char*, int, char*, void*, int);
void fn_802D30C8(char*, float, float);
void fn_802C8BDC(char*, float, float, float);
void fn_802D3004(char*, float, float);   // position
void fn_802D3130(char*, float, float);   // size
void fn_802CE57C(char*);
void fn_802CEE34(char*, float, float, float, float);
void fn_802CED3C(char*, float, float, float);
void fn_802CED24(char*, int, int, int, int);
void fn_802CED14(char*, float, float);
void fn_802CEC3C(char*, float, float, float, float);
void fn_802CEC54(char*, float, float, float, float);
void fn_802CDFF0(char*, char*);
void fn_802CE048(char*, float, float, float);
void fn_802CE0A8(char*, int, int, int, int);
void fn_802CE024(char*, float, float, float, float);
void fn_802CE8B8(char*, char*, int);
void fn_802CF0E8(char*, int);
void fn_802CDA1C(char*, int, float);
void fn_802CED8C(char*, float, float, float, float);
void fn_802CEDB0(char*, float, float, float);
void fn_802CEE10(char*, int, int, int, int);
void fn_802D8B10(char*, float);
void fn_801C09A4(char*, int, float, float);   // play a sound
}

#define K(n) lbl_8034##n[0]
// Extras screen widget host: vptr at +0x198, vtable entry offsets 0x10 Init, 0x80 SetSize, 0x100 SetColor4, 0x190 SetFlags,
// 0x330/0x340/0x358/0x360/0x368 style setters, 0x378 LoadBank, 0x388 Bank, 0x440 V134.
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(char*, o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(char*, o, vo), (d) + 4)
#define SV(R, args, d) VFN(R, args, p, 0x198, d)(VTHIS(p, 0x198, d)

// Extras menu: build the screen widgets (backdrop, title sprite, two panels and the cursor) for the
// extras screen; `flag` adds the extra entry.
extern "C" void fn_800435B0(char* p, int flag) {
    SV(void, (char*, const char*), 0x378), lbl_8034CC00);
    SV(void, (char*, void*, int, int, int, int), 0x10), SV(char*, (char*), 0x388)), 9, 0, 1, 1);
    SV(void, (char*, float, float, float), 0x360), K(D020), K(D024), K(D028));
    SV(void, (char*, int, int, int, int), 0x368), 1, 0xff, 2, 2);
    SV(void, (char*, float, float), 0x80), fn_802D2388() * K(D02C), fn_802D23D4() * K(D030));
    SV(void, (char*, int, float), 0x340), 0, K(D034));
    SV(void, (char*, int), 0x330), 1);
    SV(void, (char*, float, float, float, float), 0x358), K(D038), K(D03C), K(D040), K(D044));
    SV(void, (char*, float, float, float, float), 0x100), K(D048), K(D048), K(D048), K(D048));
    fn_802D32EC(p + 0x2f10, K(D044), K(D044), K(D044), K(D044));
    SV(void, (char*, float, float, float, float), 0x440), K(D048), K(D048), K(D048), K(D04C));
    SV(void, (char*, int), 0x190), 0x6000);
    char* W = p + 0x5e6c;
    fn_802C8A1C(W, 0, lbl_8034CC14, SV(char*, (char*), 0x388)), 0x12);
    fn_802C8A1C(W, 1, lbl_8034CC1C, SV(char*, (char*), 0x388)), 0x17);
    if (lbl_80404E94 == 0) fn_802C8A1C(W, 2, lbl_8034CFD4, SV(char*, (char*), 0x388)), 0x18);
    fn_802C8A1C(W, 3, lbl_8034CFDC, SV(char*, (char*), 0x388)), 0x16);
    fn_802D30C8(W, K(D044), K(D050));
    fn_802C8BDC(W, K(D054), K(D024), K(D048));
    char* A = p + 0xacf8;
    fn_802CE57C(A);
    fn_802CEE34(A, K(D058), K(D058), K(D058), K(D058));
    fn_802D3004(A, F(F32, p, 0x2c) * K(D05C), F(F32, p, 0x30) * K(D060));
    fn_802D3130(A, F(F32, p, 0x2c) * K(D064), F(F32, p, 0x30) * K(D02C));
    fn_802CED3C(A, K(D068), K(D024), K(D048));
    fn_802CED24(A, 0, 0xff, 2, 2);
    fn_802CED14(A, K(D044), K(D044));
    fn_802CEC3C(A, K(D06C), K(D070), K(D074), K(D044));
    fn_802CEC54(A, K(D078), K(D07C), K(D080), K(D044));
    fn_802CDFF0(A, lbl_8034CFE4);
    fn_802CE048(A, K(D04C), K(D024), K(D028));
    fn_802CE0A8(A, 1, 0xff, 2, 2);
    fn_802CE024(A, K(D038), K(D03C), K(D040), K(D044));
    if (flag) fn_802CE8B8(A, lbl_8034CFF0, 0x213);
    fn_802CE8B8(A, lbl_8034CFFC, 0x210);
    fn_802CE8B8(A, lbl_8034D004, 0x211);
    fn_802CE8B8(A, lbl_8034D00C, 0x212);
    fn_802CF0E8(A, 0x210);
    fn_802CDA1C(A, 0, K(D048));
    char* B = p + 0x15804;
    fn_802CE57C(B);
    fn_802CEE34(B, K(D058), K(D058), K(D058), K(D058));
    fn_802D3004(B, F(F32, p, 0x2c) * K(D084), F(F32, p, 0x30) * K(D060));
    fn_802D3130(B, F(F32, p, 0x2c) * K(D088), F(F32, p, 0x30) * K(D02C));
    fn_802CE048(B, K(D04C), K(D024), K(D028));
    fn_802CE024(B, K(D038), K(D03C), K(D040), K(D044));
    fn_802CED8C(B, K(D044), K(D034), K(D064), K(D044));
    fn_802CEDB0(B, K(D068), K(D024), K(D028));
    fn_802CEE10(B, 1, 0xff, 2, 2);
    fn_802CDA1C(B, 0, K(D048));
    fn_802D8B10(p + 0x1b484, F(F32, p, 0x2c) * K(D088));
    fn_801C09A4(lbl_8034D014, 0, K(D044), K(D048));
}
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=0x80404E94=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x80404E94=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=0x80404E94=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80404E94=0,0x9200002c=0x44200000,0x92000030=0x43f00000,0x92000034=0x40e00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x80404E94=1,0x9200002c=0x43a00000,0x92000030=0x43700000,0x92000034=0x3f800000
