#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_8003A998(char*);
int fn_80038374(char*, int, int, int);  // read next token of the given kind
void* fn_8003BD30(void*, const char*);  // find command by name
int CActor_GetBoneMatrixAlt(void*, const char*);    // bone index by name (0xff: none)
int fn_8003A534(char*, int);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void fn_800399C8(char*);
}

// Command type 14 (attach) per-frame update: run the due script commands; the attach command
// names the child and parent commands, the parent bone and the offset.
extern "C" int fn_8003815C(char* p, float t) {
    while (F(float, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(int, p, 0x20c)) {
        case 10:
            fn_8003A534(p, 0);
            break;
        case 11:
            fn_8003A534(p, 1);
            break;
        case 15: {
            if (!fn_80038374(p, 0xd, -1, -1)) return 0;
            char* name = p + 0x1a8;
            F(void*, p, 0x50) = fn_8003BD30(F(void*, p, 0x8), name);
            if (!F(void*, p, 0x50)) return 0;
            if (!fn_80038374(p, 0xd, -1, -1)) return 0;
            F(void*, p, 0x54) = fn_8003BD30(F(void*, p, 0x8), name);
            if (!F(void*, p, 0x54)) {
                F(void*, p, 0x50) = 0;
                return 0;
            }
            if (!fn_80038374(p, 0xd, -1, -1)) return 0;
            F(unsigned char, p, 0x58) = CActor_GetBoneMatrixAlt(F(void*, F(char*, p, 0x54), 0x28), name);
            if (F(unsigned char, p, 0x58) == 0xff) {
                F(void*, p, 0x50) = 0;
                return 0;
            }
            if (!fn_80038374(p, 0x18, -1, -1)) return 0;
            F(float, p, 0x5c) = F(float, p, 0x1a4);
            Vec3f* off = &F(Vec3f, p, 0x5c);
            if (!fn_80038374(p, 0x19, -1, -1)) return 0;
            off->y = F(float, p, 0x1a4);
            if (!fn_80038374(p, 0x1a, -1, -1)) return 0;
            off->z = F(float, p, 0x1a4);
            break;
        }
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    fn_800399C8(p);
    return 1;
}
