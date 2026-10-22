#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8038A860[];
float fn_802FC7E4(void*, int, int, F32*);  // out a4=1
}
extern "C" void fn_802FC868(char* o, float dt)
{
    int k = 0;
    for (int j = 0; j < F(int, o, 0x3d4); j++) {
        for (int i = 0; i < F(int, o, 0x3d4); ) {
            float tmp = lbl_8038A860[0];
            float s0 = fn_802FC7E4(o, i - 2, j, &tmp);
            float s1 = fn_802FC7E4(o, i, j - 2, &tmp);
            float s2 = fn_802FC7E4(o, i + 2, j, &tmp);
            float s3 = fn_802FC7E4(o, i, j + 2, &tmp);
            float s4 = fn_802FC7E4(o, i - 1, j, &tmp);
            float s5 = fn_802FC7E4(o, i, j - 1, &tmp);
            float s6 = fn_802FC7E4(o, i + 1, j, &tmp);
            float s7 = fn_802FC7E4(o, i, j + 1, &tmp);
            i++;
            float sum = s0 + s1 + s2 + s3 + s4 + s5 + s6 + s7;
            float a = ((F32*)F(char*, o, 0x3ec))[k];
            float b = ((F32*)F(char*, o, 0x3f0))[k];
            sum = sum - tmp * a;
            ((F32*)F(char*, o, 0x3f0))[k] = b + sum;
            ((F32*)F(char*, o, 0x3f0))[k] = ((F32*)F(char*, o, 0x3f0))[k] * F(float, o, 0x3fc);
            ((F32*)F(char*, o, 0x3f4))[k] = ((F32*)F(char*, o, 0x3f0))[k] * dt;
            k++;
        }
    }
    k = 0;
    for (int j = 0; j < F(int, o, 0x3d4); j++) {
        for (int i = 0; i < F(int, o, 0x3d4); i++) {
            float d = ((F32*)F(char*, o, 0x3f8))[k];
            float b = ((F32*)F(char*, o, 0x3f0))[k];
            float a = ((F32*)F(char*, o, 0x3ec))[k];
            ((F32*)F(char*, o, 0x3ec))[k] = d * b * dt + a;
            k++;
        }
    }
}
