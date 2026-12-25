#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
struct Stream;
struct Buffer {
    char file[0x2c];
    GP(Buffer) self;
    char pad30[4];
    U32 length;
    char pad38[4];
    GP(void) data;
    char pad40[0x68 - 0x40];
    S32 aram, ready, open, busy, f78, f7c, f80, f84, f88;
    GP(Stream) stream;
};
struct VoiceAddr { U16 loop, format, loopHi, loopLo, endHi, endLo, curHi, curLo; };
extern "C" {
extern char lbl_803826B8[];
extern char lbl_80381FF0[];
extern S32 lbl_804070D0;
char* fn_80191044(char*, const char*, int);   // strncpy
void* memset(void*, int, unsigned);
void fn_80263E40(const char*, char*);
int DVDConvertPathToEntrynum(char*);
int fn_8019E38C(int, Buffer*);                // DVDFastOpen
void* fn_801BA0CC(int, int);
void* fn_80310480(int, void (*)(void), void*);
void fn_80263D68(void);
void fn_8026390C(Buffer*, int);
float fn_80262494(void);
int fn_8026B3FC(float f);
void fn_80313C00(void*, int, int, int, int, int, int, int);
void fn_80312BF8(void*, int);
void fn_80312C44(void*, void*);
int fn_80312AD8(void*, int);
void fn_80312B9C(void*, int);
}
struct StreamBase {
    char name[0x20];
    S32 status, entry;
    GP(char) vt;
    S32 f2c;
    StreamBase(const char* n)
    {
        vt = lbl_803826B8;
        fn_80191044(name, n, 0x1f);
        name[0x1f] = 0;
        status = 0;
    }
};
struct Stream : StreamBase {
    Buffer buf[2];
    char header[0x60];
    S32 f1b0, f1b4;
    U32 pos, end;
    GP(void) voice;
    S32 started, f1c8, f1cc, playing, f1d4, f1d8;
    int Open(int i)
    {
        int e = entry;
        Buffer* b = &buf[i];
        int addr = 0xf00000 + i * 0x4000;
        buf[i].open = 0;
        buf[i].busy = 0;
        buf[i].f88 = 0;
        buf[i].ready = 0;
        buf[i].f78 = 0;
        buf[i].f7c = 0;
        buf[i].f80 = 0;
        buf[i].f84 = 0;
        buf[i].data = 0;
        if (!fn_8019E38C(e, b)) return 0;
        buf[i].open = 1;
        b->self = b;
        buf[i].aram = addr;
        buf[i].stream = this;
        buf[i].data = fn_801BA0CC(0x4000, 0x20);
        if (!buf[i].data) return 0;
        return 1;
    }
    Stream(const char* n, const char* path) : StreamBase(n)
    {
        started = 0; f1c8 = 0; f1cc = 0; playing = 0; voice = 0; f1d4 = 0; f1d8 = 0;
        vt = lbl_80381FF0;
        memset(&buf[0], 0, sizeof(Buffer));
        memset(&buf[1], 0, sizeof(Buffer));
        char full[0x100];
        fn_80263E40(path, full);
        entry = DVDConvertPathToEntrynum(full);
        if (entry == -1) return;
        if (!Open(0)) return;
        if (!Open(1)) return;
        voice = fn_80310480(0x1f, fn_80263D68, this);
        if (!voice) return;
        pos = 0;
        end = buf[0].length;
        fn_8026390C(&buf[0], 0x60);
        fn_80313C00(voice, 0, lbl_804070D0 * fn_8026B3FC(fn_80262494()) / -10000, -0x388, -0x388, 0x40, 0x7f, 0);
        VoiceAddr a;
        a.loop = 1;
        a.format = 0;
        a.loopHi = 0x1e0;
        a.loopLo = 2;
        a.endHi = 0x1e0;
        a.endLo = 0xffff;
        a.curHi = 0x1e0;
        a.curLo = 2;
        fn_80312BF8(voice, 1);
        fn_80312C44(voice, &a);
        fn_80312AD8(voice, 1);
        fn_80312B9C(voice, 0);
        f1b0 = 0;
        f1b4 = -1;
        status = 1;
    }
};
inline void* operator new(unsigned, Stream* p) { return p; }
// Constructor of a streamed sound: opens the file for both buffers and sets up the voice; status is 1 on success.
extern "C" Stream* fn_80263604(Stream* o, const char* name, const char* path)
{
    new (o) Stream(name, path);
    return o;
}
