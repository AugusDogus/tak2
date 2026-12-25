#include "port/types.h"
// An open stream.
struct Stream {
    S32 type;      // +0x0
    S32 size;      // +0x4
    S32 flags;     // +0x8
    GP(void) file; // +0xc
    GP(char) data; // +0x10
    S32 pos;       // +0x14
};
extern "C" {
extern S32 lbl_80405620;
int FileStream__Seek(void*, void*, int);
int DvdFile__Seek(void*, void*);
int fn_801B8E74();
int DvdFile__WaitForCompletion(void*, int, int, int, S32*);
int fn_801B94D4(void*, int, void*);
void* CopyBytes(void*, const void*, unsigned) asm("memcpy");
int fn_801B7CB8(void*, int, Stream*);
}
// Read up to n bytes of the stream entry e (type at +0, backing object +0xc, data +0x10,
// position +0x14) into dst; returns the byte count, 0 on failure.
extern "C" int fn_801B7CB8(void* dst, int want, Stream* e) {
    if (!e) return 0;
    S32 h;
    int n;
    if (e->pos + want > e->size) n = e->size - e->pos; else n = want;
    switch (e->type) {
    case 0x13:
        FileStream__Seek(e->file, e->data + e->pos, 2);
        if (fn_801B7CB8(dst, n, (Stream*)(void*)e->file) != n) return 0;
        break;
    case 0x11:
        h = 0;
        if (!DvdFile__Seek(e->file, e->data + e->pos)) h = fn_801B8E74();
        if (e->flags & 2) DvdFile__WaitForCompletion(e->file, -1, 0, 0, &h);
        if (h != 0) return 0;
        if (!fn_801B94D4(dst, n, e->file)) return 0;
        break;
    case 0x12:
        DvdFile__Seek(e->file, e->data + e->pos);
        DvdFile__WaitForCompletion(e->file, -1, 0, 0, &h);
        if (h != 0) return 0;
        fn_801B94D4(dst, n, e->file);
        if (!(e->flags & 2)) {
            DvdFile__WaitForCompletion(e->file, -1, 0, 0, &h);
            if (h != 0) return 0;
        }
        break;
    case 0x21: case 0x22: case 0x23:
        CopyBytes(dst, e->data + e->pos, n);
        break;
    }
    lbl_80405620 += n;
    e->pos += n;
    return n;
}
