#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037FB40[];
extern const F32 lbl_8037FB44[];
extern GP(char) lbl_803A81F4[];
extern S32 lbl_803A81E4[];
extern S32 lbl_803A81D4[];
void fn_801BDA74(void*, void*, int);
void fn_801BE0E0(float, Vec3f*, Vec3f*, int);
}
extern "C" void fn_802367E4(char* o)
{
    for (unsigned i = 0; i < F(unsigned, o, 0x1018); ) {
        char* tri = F(char*, o + 0x18, i * 8);
        unsigned fl = F(unsigned, o + 0x1c, i * 8);
        i++;
        unsigned char* b3 = (unsigned char*)tri + 0x1c;
        int a = F(int, tri, 0x14);
        int b = F(int, tri, 0x18);
        int c = b3[0] | (b3[1] << 8) | (b3[2] << 16);
        char* V = lbl_803A81F4[F(unsigned char, tri, 0x1f)];
        fn_801BDA74(V + a * 12, V + b * 12, *(S32*)((char*)lbl_803A81E4 + (fl & 0xc)));
        fn_801BDA74(V + b * 12, V + c * 12, *(S32*)((char*)lbl_803A81E4 + ((fl >> 2) & 0xc)));
        fn_801BDA74(V + c * 12, V + a * 12, *(S32*)((char*)lbl_803A81E4 + ((fl >> 4) & 0xc)));
        Vec3f s1 = F(Vec3f, V, a * 12) + F(Vec3f, V, b * 12);
        Vec3f s2 = s1 + F(Vec3f, V, c * 12);
        Vec3f mid = s2 * lbl_8037FB40[0];
        Vec3f n = F(Vec3f, tri, 8);
        fn_801BE0E0(lbl_8037FB44[0], &mid, &n, *(S32*)((char*)lbl_803A81D4 + ((fl & 3) << 2)));
    }
}
