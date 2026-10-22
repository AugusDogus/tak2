#include "port/types.h"
extern "C" {
extern const char lbl_8037B0A4[];
extern const char lbl_8037B0A8[];
char* fn_801CB820(char* buf, int a, int b, const char* ext);
char* fn_8030C7F0(const char* s, int c);   // strrchr
void* fn_80273AA0(char* path, int a, int b);
void fn_802B8288();
void fn_8029912C(void* h);
void fn_8027534C(void* h);
unsigned char* fn_80274F60(int id, const char* name, void* h, int z);
unsigned char* fn_80275B34(unsigned char* p, int z);
}
// Open the resource (a, b): builds its path, loads it, and reports whether the entry found for it is of the wanted kind.
extern "C" int fn_801CB3F0(char* o, int a, int b, int unused)
{
    char* name = o + 0x14;
    fn_801CB820(name, a, b, 0);
    char* p = fn_8030C7F0(name, 0x5c);
    if (!p) p = name;
    p[6] = 0;
    char path[0x100];
    PORT_F(void*, o, 0x10) = fn_80273AA0(fn_801CB820(path, a, b, lbl_8037B0A4), 0, 0);
    if (!PORT_F(void*, o, 0x10)) return 0;
    fn_802B8288();
    fn_8029912C(PORT_F(void*, o, 0x10));
    fn_8027534C(PORT_F(void*, o, 0x10));
    unsigned char* r = fn_80274F60(0x22, lbl_8037B0A8, PORT_F(void*, o, 0x10), 0);
    if (!r) r = fn_80274F60(0x23, lbl_8037B0A8, PORT_F(void*, o, 0x10), 0);
    if (!r) r = fn_80274F60(0x28, lbl_8037B0A8, PORT_F(void*, o, 0x10), 0);
    if (r) {
        r = fn_80275B34(r, 0);
    } else {
        r = fn_80274F60(0x20, lbl_8037B0A8, PORT_F(void*, o, 0x10), 0);
        if (!r) r = fn_80274F60(0x21, lbl_8037B0A8, PORT_F(void*, o, 0x10), 0);
    }
    if (r[0] != 0x11) {
        int f = PORT_F(U16, r, 2);
        if (!(f & 0x20)) return 0;
    }
    return 1;
}
