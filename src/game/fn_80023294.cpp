#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void* fn_801BB8D8(int);                 // new
void fn_8002E950(void*, int, float, float);
int fn_803092F0(Vec3f* pos, Vec3f* vel, int, int, int, void* ctl, Vec4f* c0, Vec4f* c1,
                float, float, float, float, float, float, float, float,
                Vec4f* c2, float, float, int, float, float);

extern char lbl_80346F30[];
char* fn_8020C470(void*, void*);
void* fn_80293088(const char* name, Vec3f* pos, void*, int, int, int, int, int, int);  // spawn
}

// Script (object): spray particles along the object's segment (+0x13c -> +0x148) and spawn
// lbl_80346F30 at the object; push the particle system.
extern "C" void fn_80023294(char* a, void* b) {
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f vel(0.0f, 0.0f, 1.0f);
    char* o = fn_8020C470(a, b);
    Vec3f& s0 = F(Vec3f, o, 0x13c);
    Vec3f& s1 = F(Vec3f, o, 0x148);
    float dx = s1.x - s0.x;
    float slope = (s1.y - s0.y) / dx;
    float dz = s1.z - s0.z;
    Vec4f c0(0.0f, 0.0f, 0.0f, 1.0f);
    Vec4f c1(0.95f, 0.95f, 0.95f, 1.0f);
    Vec4f c2(1.0f, 1.0f, 1.0f, 0.0f);
    float h = dx * 0.5f;
    char* ctl = (char*)fn_801BB8D8(0x14);
    F(int, ctl, 0xc) = 0;
    float g = -10.0f;
    float k = 0.1f;
    fn_8002E950(ctl, 1, g, k);
    int ps = fn_803092F0(&pos, &vel, 0x14, 0x1e, 0, ctl, &c0, &c1,
                         slope, h * 0.99f, h, 0.0f, 0.0f, 0.0f, 5.0f, k,
                         &c2, 1.0f, 0.0f, 1, 0.75f, dz);
    fn_80293088(lbl_80346F30, &F(Vec3f, o, 0x34), 0, 0, 0, 0, 0, 0, -1);
    fn_802AB564(a, b, ps);
}
