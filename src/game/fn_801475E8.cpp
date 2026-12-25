#include "port/types.h"
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void fn_801475E8(char* p) {
    switch (PORT_F(S32, p, 0xf4)) {
    case 1: case 2: case 3: case 4: case 5: break;
    case 6: CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x501, 1, 1, 0, 1); PORT_F(U16, p, 0xe8) = 0x501; break;
    case 7: CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0x1001, 1, 1, 0, 1); PORT_F(U16, p, 0xe8) = 0x1001; break;
    case 8: case 9: case 11: case 12: break;
    }
}
