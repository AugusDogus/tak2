#include "port/types.h"
extern "C" void memset(void*, int, int);
struct TexDesc {
    S32 format;                          // +0x00
    S32 pad04[2];
    GP(char) data;                          // +0x0c
    U16 width, height;        // +0x10
    U16 h14;
    S16 pad16[3];
    S32 w1c;                             // +0x1c
    U16 h20, h22, h24;
    char pad26[0x48 - 0x26];
};
extern "C" void fn_802BF5E4(unsigned short, int, TexDesc*, int);   // create texture
// Create texture id from raw pixels: 1 byte per pixel -> format 0x21, 2 -> 0x12, 3 -> 3, 4 -> 0x1c.
extern "C" void fn_802BF9BC(unsigned short id, unsigned short w, unsigned short h, int bpp, char* data)
{
    TexDesc d;
    memset(&d, 0, 0x48);
    switch (bpp) {
    case 1: d.format = 0x21; break;
    case 2: d.format = 0x12; break;
    case 3: d.format = bpp; break;
    case 4: d.format = 0x1c; break;
    }
    d.data = data;
    d.width = w;
    d.height = h;
    d.h14 = 0;
    d.w1c = 0;
    d.h20 = 0;
    d.h22 = 0;
    d.h24 = 0;
    fn_802BF5E4(id, 0, &d, 0);
}
