#include "port/types.h"
struct Blk { S32 d[8]; };
struct Heap { char pad[0xc]; virtual int v0(); virtual int Probe(int); virtual void Unmount(int); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual int Read(char*, int, int); virtual void v12(); virtual int Write(char*, int); virtual void v14(); virtual void v15();
    virtual Blk Stamp(); virtual int Mount(int); virtual char* Alloc(int); virtual void Free(char*); virtual void v20();
    virtual int Create(char*); };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(Heap) lbl_804055C0;
void fn_80071290(char*, int);
int fn_80071F20(char*, char*, char*);
int fn_80071F68(char*, char*, char*);
char* fn_801CF2D0(char*, char*);
}
// Load the current track's save from the card, verify both checksums and decompress; 7 = corrupt.
extern "C" int fn_8007220C(char* o)
{
    fn_80071290(o, F(int, F(char*, o, 0x20), 8));
    int r = lbl_804055C0->Mount(F(int, o, 0x28));
    if (r) return r;
    lbl_804055C0->Probe(0);
    lbl_804055C0->Unmount(0);
    r = lbl_804055C0->Read(F(char*, o, 0x40), 0x11810, 1);
    if (r) return r;
    if (fn_80071F20(o, F(char*, o, 0x40), F(char*, o, 0x30)) && fn_80071F68(o, F(char*, o, 0x40), F(char*, o, 0x34))) {
        F(char*, o, 0x18) = fn_801CF2D0(F(char*, o, 0x1c) + F(int, F(char*, o, 0x20), 0x5c), F(char*, o, 0x18));
        F(int, o, 0x14) = 4;
        return 0;
    }
    return 7;
}
