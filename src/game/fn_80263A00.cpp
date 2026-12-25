#include "port/types.h"
#include "game/vtab.h"
extern "C" { void AXSetVoiceAdpcmLoop(int a, void* b); void ARQPostRequest(void* a, void* b, int c, int d, int e, int f, int g, void* h); void AxStream__OnUploadComplete(void); }
struct PB {
    char d[0x28];
    VS2(f0)
    virtual void s2(int a);
};
struct P : PB { char pad[0x1c0 - 0x2c]; S32 c1c0; };
struct S3 { S16 a, b, c; };
struct O { char pad[0x3c]; GP(U8) p3c; char pad2[0x2c]; S32 p68; S32 p6c; char pad3[0x18]; GP(P) p8c; };
extern "C" void AxStream__UploadBuffer(char* o) {
    P* p = PORT_F(GP(P), o, 0x8c);
    if (o == (char*)p + 0x30) {
        U8* q = PORT_F(GP(U8), o, 0x3c);
        PORT_TEMP0(S3, s);   // handed to guest code
        short z = 0;
s.a = *q;
s.b = z;
s.c = z;
        AXSetVoiceAdpcmLoop(p->c1c0, &s);
    }
    if (PORT_F(S32, o, 0x6c) == 0) p->s2(0);
    else {
        PORT_F(S32, o, 0x88) = 1;
        ARQPostRequest(o + 0x40, o, 0, 1, PORT_F(S32, o, 0x3c), PORT_F(S32, o, 0x68), 0x4000, (void*)AxStream__OnUploadComplete);
    }
}
