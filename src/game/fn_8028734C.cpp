#include "port/types.h"
struct P { char pad[8]; char body[0xa0]; GP(void) pa8; };
struct S { S32 c0; char pad[0x34]; U16 h38; char pad3a[0x12]; GP(P) p4c; };
extern "C" {
extern char lbl_803D61F4[];
extern char lbl_803D61E8[];
void SceneMgr__DetachInstance(void* p, int a);
void fn_80277718(void* p, int a);
void fn_8028BEF8(void* p);
int ParticleEmitter_Kill(void* p);
void fn_8028A934(void* p);
void SList__Remove(void* l, void* n);
void SList__PushFront(void* l, void* n);
}
extern "C" void fn_8028734C(S* s) {
    switch (s->h38 & 0xf) {
    case 1:
        SceneMgr__DetachInstance(s->p4c->body, 0);
        if (s->p4c->pa8) fn_80277718(s->p4c->pa8, 3);
        fn_8028BEF8(s->p4c);
        s->p4c = 0;
        break;
    case 2:
        ParticleEmitter_Kill(s->p4c);
        s->p4c = 0;
        break;
    case 4:
        fn_8028A934(s->p4c);
        s->p4c = 0;
        break;
    }
    int z = 0;
    s->c0 = z;
    s->h38 = z;
    SList__Remove(lbl_803D61F4, s);
    SList__PushFront(lbl_803D61E8, s);
}
