#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"

// Attach to a parent command: parent, bone and offset.
extern "C" void fn_8003A004(char* p, void* parent, unsigned char bone, Vec3f* off) {
    F(void*, p, 0x54) = parent;
    F(unsigned char, p, 0x58) = bone;
    F(Vec3f, p, 0x5c) = *off;
}
