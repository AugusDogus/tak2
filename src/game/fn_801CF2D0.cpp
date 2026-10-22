#include "port/types.h"
struct Cmp1 { char magic[4]; S32 size; S32 packed; S32 sum; S32 packedSum; char data[1]; };
extern "C" {
extern char lbl_8037B2D0[];              // "CMP1"
extern S32 lbl_80405F84;
int fn_8019096C(const void*, const void*, int);   // memcmp
int fn_801BFEA8(const void*, int, int);  // checksum
int fn_801CF1E8(const char*, char*, int, int);    // inflate
void fn_801CF170(char*);                 // bad block
}
// Unpack CMP1 block p into dst (checksums checked); dst, or 0 on error.
extern "C" char* fn_801CF2D0(Cmp1* p, char* dst)
{
    char* data = p->data;
    if (fn_8019096C(p, lbl_8037B2D0, 4)) return 0;
    if (fn_801BFEA8(data, p->packed, 0) != p->packedSum) return 0;
    int n = fn_801CF1E8(data, dst, p->packed, p->size);
    if (n != p->size) {
        fn_801CF170(dst);
        return 0;
    }
    if (++lbl_80405F84) ++lbl_80405F84;
    if (fn_801BFEA8(dst, n, 0) != p->sum) {
        fn_801CF170(dst);
        return 0;
    }
    return dst;
}
