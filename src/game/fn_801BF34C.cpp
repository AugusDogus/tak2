#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=1,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=2,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=4,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=5,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=6,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=7,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=8,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=9,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=10,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=11,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=12,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=13,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=14,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=15,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=16,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=17,a2=0x92000000
// ppcdiff-run: PPC_ARGS=a1=-1,a2=0x92000000
// ppcdiff-run: PPC_CMPVALS=1
extern "C" void memset(void*, int, int);

// Debug colour index -> RGBA bytes: 0-7 red, green, blue, cyan, magenta, yellow, white, black;
// 8-15 the same at alpha 0x40; 16 fully transparent.
extern "C" void fn_801BF34C(int c, unsigned char* o)
{
    memset(o, 0, 4);
    o[3] = 0xff;
    switch (c) {
    case 0: o[0] = 0xff; break;
    case 1: o[1] = 0xff; break;
    case 2: o[2] = 0xff; break;
    case 3: o[1] = 0xff; o[2] = 0xff; break;
    case 4: o[0] = 0xff; o[2] = 0xff; break;
    case 5: o[0] = 0xff; o[1] = 0xff; break;
    case 6: o[2] = 0xff; o[0] = 0xff; o[1] = 0xff; break;
    case 7: o[2] = 0; o[0] = 0; o[1] = 0; break;
    case 8: o[0] = 0xff; o[3] = 0x40; break;
    case 9: o[3] = 0x40; o[1] = 0xff; break;
    case 10: o[2] = 0xff; o[3] = 0x40; break;
    case 11: o[1] = 0xff; o[3] = 0x40; o[2] = 0xff; break;
    case 12: o[0] = 0xff; o[3] = 0x40; o[2] = 0xff; break;
    case 13: o[0] = 0xff; o[3] = 0x40; o[1] = 0xff; break;
    case 14: o[2] = 0xff; o[3] = 0x40; o[0] = 0xff; o[1] = 0xff; break;
    case 15: o[3] = 0x40; o[2] = 0; o[0] = 0; o[1] = 0; break;
    case 16: o[3] = 0; o[0] = 0; o[1] = 0; o[2] = 0; break;
    }
}
