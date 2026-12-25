#include "port/types.h"
extern "C" {
extern char lbl_8038B3F8[];
extern char lbl_80384500[];
void fn_802FC7C8(void*);
void fn_802FA97C(void*);
int MemFree(void*);
void Heap_DeleteArray(void*);
void fn_802BF038(int, int);
void fn_80306BF8(void*, int);
void SwooshStreak__DestroyResource(void*, int);
void ProcModel__Destroy(void*, int);
void fn_80306C44(void*, int);
}
// Array elements get the flag 0 where a member gets 2.
struct FormatElem { GP(void) p; ~FormatElem() { SwooshStreak__DestroyResource(this, 0); } };
struct Format { GP(void) p; ~Format() { SwooshStreak__DestroyResource(this, 2); } };
struct Buffer { S32 w[7]; ~Buffer() { ProcModel__Destroy(this, 2); } };
struct TableA { S32 w[12]; ~TableA() { fn_80306BF8(this, 2); } };
struct TableC { S32 w[6]; ~TableC() { fn_80306BF8(this, 2); } };
struct TableB { S32 w[6]; ~TableB() { fn_80306C44(this, 2); } };
struct Stream { S32 w[6]; virtual ~Stream(); };   // 0x1c bytes
struct Base { GP(char) vt; ~Base() { vt = lbl_80384500; } };
struct O : Base {
    char pad4[0x140];
    GP(void) p144;
    char pad148[0x14];
    GP(void) p15c;
    char pad160[0x78];
    GP(void) p1d8;
    char pad1dc[0x14];
    FormatElem fmtA[5];     // +0x1f0
    Stream bufA[5];         // +0x204
    S32 f290;
    Stream bufB[10];        // +0x294
    FormatElem fmtB[10];    // +0x3ac
    TableA t3d4;
    TableB t404;
    Buffer b41c;
    Format f438;
    U16 h43c;
    TableC t440;
    GP(void) p458;
    ~O() {
        vt = lbl_8038B3F8;
        fn_802FC7C8(this);
        fn_802FA97C(this);
        if (p144) MemFree(p144);
        if (p15c) MemFree(p15c);
        if (p1d8) Heap_DeleteArray(p1d8);
        if (h43c) fn_802BF038(h43c, 0);
        if (p458) delete (char*)p458;
    }
};
extern "C" void fn_802FA7AC(O* o, int flags)
{
    o->~O();
    if (flags & 1) delete (char*)o;
}
