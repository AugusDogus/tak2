#include "port/types.h"
struct FileHdr { S32 w0, w4; char magic[8]; S32 version; S32 flags; S32 chunks; S32 x48; };
struct Loader {
    S32 flags;                           // +0x00
    char pad04[0x10];
    GP(char) data;                          // +0x14
    GP(char) cur;                           // +0x18
    char pad1c[0x10];
    FileHdr hdr;                         // +0x2c
    char pad4c[0x48];
    S32 failed;                          // +0x94
};
extern "C" {
extern Loader lbl_803D6DE0;
extern S32 lbl_803D6E74[];               // load error
extern S32 lbl_80406070;                 // file is byte-swapped
extern char lbl_8038321C[];              // "DB"
extern char lbl_80383220[];              // "GCN"
void* Memcpy(void*, const void*, unsigned int) asm("memcpy");   // not expanded inline
int atoi(FileHdr*);               // atoi: prefix size written at the start
void Database__DiscardBufferBytes(int);                   // consume
void fn_80275914(int);
int strcmp(const char*, const char*);   // strcmp
}
static inline int Swap32(int v)
{
    int r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
// Read the file header (magic "DB" or "GCN", version 0x100, either byte order); 0 when invalid.
extern "C" int fn_80275474(void)
{
    lbl_803D6DE0.hdr = *(FileHdr*)lbl_803D6DE0.cur;
    int skip = atoi(&lbl_803D6DE0.hdr);
    if (skip) Memcpy(&lbl_803D6DE0.hdr, lbl_803D6DE0.cur + skip, 0x20);
    if (!(lbl_803D6DE0.flags & 4)) {
        Database__DiscardBufferBytes(skip + 0x20);
    } else {
        int n = skip + 0x20;
        if (n & 0x1f) Database__DiscardBufferBytes(n);
        else fn_80275914(n);
    }
    if (strcmp(lbl_803D6DE0.hdr.magic, lbl_8038321C) && strcmp(lbl_803D6DE0.hdr.magic, lbl_80383220)) {
        lbl_803D6E74[0] = 3;
        return 0;
    }
    Loader* l = &lbl_803D6DE0;
    if (l->hdr.version != 0x100) {
        l->hdr.version = Swap32(l->hdr.version);
        l->hdr.flags = Swap32(l->hdr.flags);
        l->hdr.chunks = Swap32(l->hdr.chunks);
        l->hdr.x48 = Swap32(l->hdr.x48);
        if (l->hdr.version != 0x100) {
            l->failed = 3;
            return 0;
        }
        lbl_80406070 = 1;
    }
    return 1;
}
