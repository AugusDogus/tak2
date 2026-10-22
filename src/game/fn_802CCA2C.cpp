#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Nd { char pad[0x10]; VS8(a) virtual Nd* S8(); virtual Nd* S9(); VS1(b) virtual Nd* S11(); };
struct Ow { char pad[0x10]; VS8(a) VS3(b) virtual Nd* S11(); VS2(c) virtual int S14(); };
extern "C" {
extern const F32 lbl_8038510C[];
extern const F32 lbl_80385118[];
extern const F32 lbl_8038511C[];
extern const F32 lbl_80385120[];
extern const F32 lbl_80385124[];
float fn_802D405C(void*);
float fn_802D4064(void*);
void fn_802D3130(float, float, void*);
void fn_802D9E60(void*);
void fn_802DBEA0(void*);
void fn_802DBF10(void*);
float fn_802DBF80(void*);
float fn_802D8A90(void*);
void fn_802D8A88(float, void*);
void fn_802D309C(float, float, void*);
void fn_802D3004(float, float, void*);
void fn_802D2A60(void*);
}
extern "C" void fn_802CCA2C(Ow* o)
{
    char* t = (char*)o + 0x2f20;
    char* u = (char*)o + 0x1b0;
    float a = fn_802D405C(t);
    float b = fn_802D4064(t);
    fn_802D3130(a, b, u);
    fn_802D9E60(u);
    fn_802DBEA0(t);
    fn_802DBF10(t);
    float h = fn_802DBF80(t);
    fn_802D405C(t);
    float w = fn_802D4064(t);
    float f = w - h * lbl_8038510C[0] - h;
    int n = o->S14();
    float step = f / (float)n;
    float base = step * lbl_8038511C[0] + h;
    float c = step * lbl_80385118[0];
    if (!(c >= lbl_80385120[0]))
        c = lbl_80385120[0];
    float v = fn_802D8A90((char*)o + 0x5a94) * lbl_80385124[0];
    if (!(c <= v))
        c = fn_802D8A90((char*)o + 0x5a94) * lbl_80385124[0];
    Nd* node = o->S11();
    int i = 0;
    if (i < n) {
        do {
            char* p = (char*)node + 0x18;
            fn_802D8A88(c, p);
            fn_802D309C(lbl_8038511C[0], lbl_8038511C[0], p);
            float x = fn_802D405C(t) * lbl_8038511C[0];
            fn_802D3004(x, step * (float)i + base, p);
            i++;
            node = node->S9();
        } while (i < n);
    }
    fn_802D2A60((char*)o + 0x14);
}
