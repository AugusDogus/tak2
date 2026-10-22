#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_8027C8FC(char* o, int i)
{
    char* ent = F(char*, o, 0xc) + i * 0x24;
    char* e0 = F(char*, ent, 0);
    char* C = F(char*, F(char*, e0, 0), 0);
    int idx = F(int, e0, 4);
    char* base = F(char*, C, 0x2c);
    Vec3f* p4 = (Vec3f*)(base + idx * F(int, C, 0x24));
    Vec3f* p12 = (Vec3f*)(base + (idx * F(int, C, 0x24) + F(int, C, 0x40)));
    char* pr = e0 + 8;
    unsigned j = 1;
    for (; j < F(unsigned short, F(char*, F(char*, o, 4), 4) + i * 0x1c, 0xc); ) {
        char* a = F(char*, pr, 0);
        int b = F(int, pr, 4);
        j++;
        char* Cc = F(char*, a, 0);
        F(Vec3f, F(char*, Cc, 0x2c), b * F(int, Cc, 0x24)) = *p4;
        char* a2 = F(char*, pr, 0);
        int b2 = F(int, pr, 4);
        pr += 8;
        char* C2 = F(char*, a2, 0);
        F(Vec3f, F(char*, C2, 0x2c), b2 * F(int, C2, 0x24) + F(int, C2, 0x40)) = *p12;
    }
    char* rec = F(char*, F(char*, o, 4), 4) + i * 0x1c;
    if (F(unsigned short, rec, 0xe)) {
        Vec3f neg(-p12->x, -p12->y, -p12->z);
        Vec3f cp = *p4;
        if (F(unsigned char, F(char*, F(char*, o, 4), 4) + i * 0x1c, 0x19) & 1) {
            float s = F(float, F(char*, o, 0xc) + i * 0x24, 0x1c);
            Vec3f t(neg.x * s, neg.y * s, neg.z * s);
            Vec3f u(cp.x + t.x, cp.y + t.y, cp.z + t.z);
            Vec3f u2 = u;
            cp = u;
        }
        for (unsigned k = 0; k < F(unsigned short, F(char*, F(char*, o, 4), 4) + i * 0x1c, 0xe); k++) {
            char* a = F(char*, pr, 0);
            int b = F(int, pr, 4);
            char* Cc = F(char*, a, 0);
            F(Vec3f, F(char*, Cc, 0x2c), b * F(int, Cc, 0x24)) = cp;
            char* a2 = F(char*, pr, 0);
            int b2 = F(int, pr, 4);
            pr += 8;
            char* C2 = F(char*, a2, 0);
            F(Vec3f, F(char*, C2, 0x2c), b2 * F(int, C2, 0x24) + F(int, C2, 0x40)) = neg;
        }
    }
}
