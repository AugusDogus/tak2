#include "port/types.h"
struct Hdr { U16 type, flags; S32 size; };
struct TexDesc { U32 format; GP(TexDesc) mips; char pad08[0x10]; U32 group; char pad1c[0x2c]; };   // 0x48
struct TexFile {
    S32 count;                           // +0x00
    S32 flags;                           // +0x04 (bit 31: offsets already relocated)
    S32 x8;
    U32 groups;                     // +0x0c
    S32 nPal;                            // +0x10
    S32 palOff;                          // +0x14
    char name[0x20];                     // +0x18
    TexDesc tex[1];                      // +0x38
};
struct List { char data[0xc]; };
struct TexSet {
    S32 x0;
    char name[0x20];                     // +0x04
    S32 count;                           // +0x24
    S32 nPal;                            // +0x28
    GP(U16) ids;                 // +0x2c
    GP(char) pal;                           // +0x30
    S32 x34;
    List list;                           // +0x38
    S32 size;                            // +0x44
    S32 x48;
};
extern "C" {
extern char lbl_803DAF28[];              // set pool
extern char lbl_803DAF34[];              // set list
TexSet* fn_801BBBB8(char*);              // pool alloc
void fn_801BBC00(char*, TexSet*);        // append
int fn_80190DEC(char*, const char*);    // strcpy
void fn_801BBAB8(List*, int);            // list ctor
char* fn_801BA0CC(int, int);             // aligned alloc
void* memcpy(void*, const void*, __SIZE_TYPE__);
void fn_802B7874(TexDesc*, char*);       // relocate
unsigned short fn_802B80DC(TexSet*, int, TexDesc*, TexFile*, int);   // create texture
}
// Chunk handler for texture sets (0x82/0x86): create every texture group by group.
extern "C" int fn_802B78D4(const char*, TexFile* f, Hdr* h, GP(TexSet)* out, S32* size)
{
    TexSet* s = fn_801BBBB8(lbl_803DAF28);
    int none = 0;
    fn_801BBC00(lbl_803DAF34, s);
    s->count = f->count;
    s->nPal = f->nPal;
    s->pal = 0;
    s->x48 = 0;
    s->x34 = none;
    fn_80190DEC(s->name, f->name);
    fn_801BBAB8(&s->list, 0);
    s->ids = (U16*)fn_801BA0CC(s->count * 2, 8);
    if (s->nPal) {
        char* src = (char*)f + f->palOff;
        s->pal = fn_801BA0CC(s->nPal * 16, 8);
        memcpy(s->pal, src, s->nPal * 16);
    }
    for (unsigned g = 0; g < f->groups; g++) {
        TexDesc* d = f->tex;
        for (int i = 0; i < f->count; i++, d++) {
            if (d->group != g) continue;
            if (f->flags >= 0) fn_802B7874(d, (char*)f);
            s->ids[i] = fn_802B80DC(s, i, d, f, 0);
            if (!s->ids[i]) return 0;
        }
    }
    f->flags |= 0x80000000;
    h->flags &= ~1;
    s->size = h->size;
    *out = s;
    *size = 0x4c;
    return 1;
}
