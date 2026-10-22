#include "port/types.h"
#include "game/vtab.h"
struct Base { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS5(l) virtual void S93(); };
struct O : Base { };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void* __builtin_vec_new(unsigned);
extern "C" {
void fn_8029F1D4(int);
void fn_8029F760(int, int, S32*, S32*, GP(char)*);
int fn_8029F7D0(int);
int fn_8029F2E4(int, int, int, int, int, int, char*, int);
void fn_802D21F8(void*);
}
extern "C" int fn_802D5CAC(O* o)
{
    o->S93();
    if (F(int, o, 0x168) == 0)
        return 0;
    F(S32*, o, 0x170) = (S32*)__builtin_vec_new(F(int, o, 0x16c) * 4);
    if (F(S32*, o, 0x170) == 0)
        return 0;
    F(int, o, 0x174) = F(int, o, 0x16c);
    fn_8029F1D4(F(int, o, 0x14));
    int i = 0;
    int w;
    int h;
    char* data;
    if (i < F(int, o, 0x174)) {
        do {
            int off = i * 4;
            fn_8029F760(*(S32*)((char*)F(S32*, o, 0x168) + off), 0, &w, &h, &data);
            i++;
            int t = fn_8029F7D0(*(S32*)((char*)F(S32*, o, 0x168) + off));
            int r = fn_8029F2E4(t, 0, 0, 0x200, w, h, data, -1);
            *(S32*)((char*)F(S32*, o, 0x170) + off) = r;
            if (*(S32*)((char*)F(S32*, o, 0x170) + off)) {
                fn_8029F760(*(S32*)((char*)F(S32*, o, 0x170) + off), 0, 0, 0, &data);
                for (int k = 0; k < 4; k++) {
                    data[k * 4] = 0;
                    data[k * 4 + 1] = 0;
                    data[k * 4 + 2] = 0;
                    data[k * 4 + 3] = 0;
                }
            }
        } while (i < F(int, o, 0x174));
    }
    fn_802D21F8(o);
    return 1;
}
