#include "port/types.h"
#include "game/vtab.h"
struct HW { char pad[0x8000]; union { unsigned char u8; unsigned short u16; unsigned u32; } fifo; };
#define GX_U8(x) (((volatile HW*)0xcc000000)->fifo.u8 = (x))
#define GX_U16(x) (((volatile HW*)0xcc000000)->fifo.u16 = (x))
extern "C" {
void fn_80320980(int a, int b, unsigned c);
void fn_8032013C(void);
}
extern "C" void fn_8029820C(int a, int n)
{
    fn_80320980(0x80, 0, n & 0xffff);
    int end = n + a;
    for (; a < end; a++) {
        unsigned short lo = a;
        unsigned short mid = a >> 2;
        unsigned char b = a & 3;
        GX_U16(lo);
        GX_U16(mid);
        GX_U8(b);
    }
    fn_8032013C();
}
