#include "port/types.h"
struct F { char pad[0x1b8]; U32 pos; U32 end; };
struct O {
    char pad[0x3c];
    GP(void) buf;
    char pad2[0x60 - 0x40];
    U32 i60;
    U32 i64;
    char pad3[0x6c - 0x68];
    S32 i6c;
    char pad4[0x74 - 0x70];
    S32 i74;
    S32 i78, i7c, i80;
    char pad5[0x8c - 0x84];
    GP(F) file;
};
extern "C" {
void* memset(void*, int, unsigned);
void DCFlushRange(void*, unsigned);
void DCInvalidateRange(void*, unsigned);
void AxStream__UploadBuffer(O*);
void fn_80263AB8(void);
int DVDReadAsyncPrio(void*, void*, unsigned, unsigned, void*, int);
}
extern "C" void AxStream__ReadChunk(O* o, unsigned chunk) {
    F* f = o->file;
    unsigned remain = f->end - f->pos;
    if (remain == 0) {
        memset(o->buf, 0, 0x4000);
        DCFlushRange(o->buf, 0x4000);
        DCInvalidateRange(o->buf, 0x4000);
        o->i6c = 1;
        o->i7c = 1;
        if (o->i78 == 0) AxStream__UploadBuffer(o);
    } else {
        o->i60 = chunk;
        unsigned n = remain;
        if (n > chunk) n = chunk;
        o->i6c = 0;
        o->i64 = n;
        o->i74 = 1;
        DVDReadAsyncPrio(o, o->buf, (n + 0x1f) & ~0x1f, f->pos, (void*)fn_80263AB8, 2);
        f->pos = f->pos + o->i64;
        if (o->i64 == remain) o->i80 = 1;
    }
}
