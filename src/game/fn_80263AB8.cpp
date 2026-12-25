// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Coefs { U16 a[8][2]; };
struct AdpcmHeader {  // the 0x60 bytes at the start of a .dsp file
    U32 sampleCount, nibbleCount, sampleRate;
    U16 loop, format;
    U32 loopStart, loopEnd, current;
    Coefs coefs;
    U16 gain, predScale, yn1, yn2;
    U16 loopPredScale, loopYn1, loopYn2;
    U16 pad[11];
};
struct Adpcm { Coefs coefs; U16 gain, predScale, yn1, yn2; };
struct Src { U16 ratioHi, ratioLo, frac; U16 last[4]; };
struct Stream;
struct Buffer {
    char file[0x2c];
    GP(Buffer) self;
    char pad[0x3c - 0x30];
    GP(char) data;
    char pad2[0x60 - 0x40];
    U32 size, read;
    S32 f68, ready, f70, busy, f78, f7c, f80, f84, f88;
    GP(Stream) stream;
};
struct StreamBase {
    char pad[0x28];
    VS1(a)
    virtual void Done();
};
struct Stream : StreamBase {
    S32 f2c;
    Buffer buf[2];
    AdpcmHeader header;
    S32 f1b0, f1b4, f1b8, f1bc;
    GP(void) voice;
    S32 started, f1c8, f1cc, playing, status, wait;
};
extern "C" {
extern F32 lbl_80405790;
void* memset(void*, int, unsigned);
void DCFlushRange(void*, unsigned);
void DCInvalidateRange(void*, unsigned);
void fn_8026347C(Stream*);
void fn_80312D54(void*, Adpcm*);
void fn_80312DF8(void*, Src*);
void fn_8026390C(Buffer*, int);
void fn_80263A00(Buffer*);
}
static inline U32 ToFixed16(float r) { return (U32)(r * 65536.0f); }
// DVD read callback: st is the byte count or a negative error.
extern "C" void fn_80263AB8(int st, Buffer* file)
{
    Buffer* b = file->self;
    Stream* s = b->stream;
    b->busy = 0;
    if (st < 0) {
        if (st == -1) s->status = 0x11;
        if (s->playing) fn_8026347C(s);
        return;
    }
    if (b->read < b->size) {
        memset(b->data + b->read, 0, b->size - b->read);
        DCFlushRange(b->data, 0x4000);
        DCInvalidateRange(b->data, 0x4000);
    }
    b->ready = 1;
    if (!s->started) {
        Adpcm adpcm;
        Src src;
        memset(&src, 0, sizeof(src));
        s->started = 1;
        s->header = *(AdpcmHeader*)(char*)b->data;
        adpcm.coefs = s->header.coefs;
        adpcm.gain = s->header.gain;
        adpcm.predScale = s->header.predScale;
        adpcm.yn1 = s->header.yn1;
        adpcm.yn2 = s->header.yn2;
        U32 ratio = ToFixed16((float)s->header.sampleRate / lbl_80405790);
        src.ratioHi = ratio >> 16;
        src.ratioLo = ratio;
        fn_80312D54(s->voice, &adpcm);
        fn_80312DF8(s->voice, &src);
        fn_8026390C(&s->buf[0], 0x4000);
        fn_8026390C(&s->buf[1], 0x4000);
    } else {
        if (!b->f78) fn_80263A00(b);
        if (s->wait > 0) {
            s->wait--;
            if (s->wait == 0 && s->playing) s->Done();
        }
    }
}
