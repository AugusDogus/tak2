#include "port/types.h"
extern "C" {
extern char lbl_80378E48[];              // vtable
char* StorageDevice__Construct(char*);                // base ctor
void fn_801BBAA8(int);                   // set allocation alignment
void memset(void*, int, int);
}
struct Con {
    S32 a, b, magic;
    GP(char) vt;                            // +0x0c
    char text[0x44];                     // +0x10
    GP(char) buf;                           // +0x54 0x14000 bytes
    GP(char) bufMid;                        // +0x58 buf + 0xa000
    S32 w5c;                             // +0x5c
    GP(char) cur;                           // +0x60
    GP(char) textp;                         // +0x64
    GP(char) big;                           // +0x68 0x10000 bytes
    char pad6c[0xf4 - 0x6c];
    char blanks[0x20];                   // +0xf4
    S32 w114;                            // +0x114
};
// Ctor: base, vtable, text pointers, a 0x14000-byte and a 0x10000-byte buffer (32-byte aligned),
// blank field.
extern "C" Con* CGfxMgr_ctor(Con* c)
{
    StorageDevice__Construct((char*)c);
    c->vt = lbl_80378E48;
    c->cur = (char*)c + 0x31;
    c->textp = c->text;
    fn_801BBAA8(0x20);
    c->buf = new char[0x14000];
    c->bufMid = c->buf + 0xa000;
    fn_801BBAA8(0x20);
    c->big = new char[0x10000];
    memset(c->blanks, 0x20, 0x20);
    c->w114 = 0;
    return c;
}
