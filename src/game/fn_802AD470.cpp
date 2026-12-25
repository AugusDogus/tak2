#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern const F32 lbl_803842F0[]; void Bone__MarkHierarchyDirty(void* p); }
extern "C" void fn_802AD470(char* o, float f) {
    unsigned v = (unsigned)(f * lbl_803842F0[0]);
    if (v > 0xff) v = 0xff;
    if (o) {
        if (F(unsigned char, o, 0xdc) != v) {
            F(unsigned char, o, 0xdc) = v;
            unsigned w = F(unsigned, o, 0xdc);
            if (!(w & 0x800000)) {
                void* c = F(void*, o, 0xc8);
                F(unsigned, o, 0xdc) = w | 0x800000;
                if (c) Bone__MarkHierarchyDirty(c);
            }
            F(int, F(char*, o, 0xd0), 0x18) = 1;
        }
    }
}
