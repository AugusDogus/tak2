#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Card { char pad[0xc]; virtual void v0(); virtual int State(int); };   // vptr +0xc, State +0x10
extern "C" {
extern GP(Card) lbl_804055C0;
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80404F64;
extern S32 lbl_803D5298[];
extern char lbl_8034D7D8[];
int fn_802CE0CC(void*);
void fn_802D24E4(void*, int, int, int, int, int);
float fn_802D2388();
float fn_802D23D4();
void fn_802D3130(void*, float, float);
void fn_802CE8B8(void*, char*, int);
void fn_802CF0E8(void*, int);
void fn_802D3024(void*, float, float);
void fn_802CED68(void*, const char*);
void fn_802CED8C(void*, float, float, float, float);
void fn_802CEDB0(void*, float, float, float);
void fn_802CEE10(void*, int, int, int, int);
float fn_802D405C(void*);
void fn_802D8B10(void*, float);
void fn_802CDFF0(void*, const char*);
void fn_802CE048(void*, float, float, float);
void fn_802CE0A8(void*, int, int, int, int);
void fn_802CE024(void*, float, float, float, float);
void fn_802D32EC(void*, float, float, float, float);
void fn_802CDA1C(void*, float, int);
void fn_802CD864(void*, int);
void fn_802D31F4(void*, int);
void fn_800682D0(char*, int, int, int);
void fn_802CF0D8(void*, void*, void*);
void fn_8005CBE4();
}

// Memory card pulled out of slot A: open the "Autosave Disabled" message box (owns its literals).
extern "C" void fn_8005B1D4(char* s)
{
    int st = lbl_804055C0->State(0);
    if (st != 1) return;
    char* e = lbl_80404EDC;
    F(int, s, 0x6cf28) = st;
    F(int, e, 0xe0) = 0;
    char* d = s + 0x61f28;
    if (fn_802CE0CC(d)) return;
    if (!lbl_803D5298[0]) return;
    fn_802D24E4(d, F(int, s, 0x19c), 9, 0, 1, 1);
    float w = fn_802D2388() * 0.7f;
    fn_802D3130(d, w, fn_802D23D4() * 0.575f);
    fn_802CE8B8(d, lbl_8034D7D8, 0x127);
    fn_802CF0E8(d, 0x127);
    fn_802D3024(d, 0.5f, 0.5f);
    fn_802CED68(d, "Memory Card has been removed from Slot A.  The autosave function has been "
                   "disabled.  To re-activate, save the game manually.");
    fn_802CED8C(d, 1.0f, 0.75f, 0.3f, 1.0f);
    fn_802CEDB0(d, 32.0f, -4.0f, 0.5f);
    fn_802CEE10(d, 1, 0xff, 2, 2);
    fn_802D8B10(s + 0x67ba8, fn_802D405C(d) * 0.9f);
    fn_802CDFF0(d, "Autosave Disabled");
    fn_802CE048(d, 48.0f, -4.0f, 0.5f);
    fn_802CE0A8(d, 1, 0xff, 2, 2);
    fn_802CE024(d, 0.82f, 0.48f, 0.14f, 1.0f);
    fn_802D32EC(d, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_802CDA1C(d, 0.75f, 0);
    fn_802CD864(d, 1);
    fn_802D31F4(d, 0x6000);
    char* g = lbl_80404F64;
    int v = -0x162d;
    F(int, d, 0x10000 - 0x54fc) = v;
    fn_800682D0(g, 1, 0, 1);
    fn_802CF0D8(d, (void*)fn_8005CBE4, s);
}
