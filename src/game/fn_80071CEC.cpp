#include "port/types.h"
struct Blk { S32 d[8]; };
struct Heap { char pad[0xc]; virtual int v0(); virtual int Probe(int); virtual void Unmount(int); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual int Read(char*, int, int); virtual void v12(); virtual int Write(char*, int); virtual void v14(); virtual void v15();
    virtual Blk Stamp(); virtual int Mount(int); virtual char* Alloc(int); virtual void Free(char*); virtual void v20();
    virtual int Create(char*); };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { S32 d[0x28]; };
extern "C" {
extern GP(Heap) gGfx;
int fn_80071190(char*, int);
int SaveGame__VerifySmallBlockHash(char*, char*, char*);
}
// Verify the save on the card: mount, read the 0x1f0-byte header and check its checksum
// (the level-99 track is restored afterwards); 7 = bad checksum.
extern "C" int fn_80071CEC(char* o)
{
    Track saved;
    Track* sp = &saved;
    int t = fn_80071190(o, 99);
    int ok = 1;
    *sp = *(Track*)(t * 0xa0 + F(char*, o, 0x30));
    int r = gGfx->Mount(F(int, o, 0x28));
    if (r) return r;
    r = gGfx->Probe(0);
    gGfx->Unmount(0);
    if (r) return r;
    char* b = gGfx->Alloc(0x1f0);
    r = gGfx->Read(b, 0x1f0, 0);
    *(Track*)(t * 0xa0 + F(char*, o, 0x30)) = saved;
    if (r == 0) ok = SaveGame__VerifySmallBlockHash(o, b, b + 0x10);
    gGfx->Free(b);
    if (!ok) r = 7;
    return r;
}
