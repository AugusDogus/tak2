#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Platform object: vptr at +0xa8.
struct Platform {
    char pad[0xa8];
    virtual void s0();
    virtual void Configure(char*);       // +0x10
    virtual void s2(); virtual void s3();
    virtual int Start();                 // +0x28
};
extern "C" {
extern GP(Platform) lbl_80404ED8;
extern S32 lbl_804055B8;
void fn_801B76F4(void);
int fn_80190E70(const char*);            // strlen
void fn_80190DEC(char*, const char*);    // strcpy
char* fn_801AE1A8(void*, char*);         // variable-manager link ctor
void fn_801C1A40(char*, char*);
int fn_801AC51C(char*);
void fn_801C20F8(char*, char*);
void fn_801B88BC(int); void fn_801B8898(int); void fn_801B888C(int); void fn_801B88A4(int); void fn_801B88B0(int);
int fn_801B8628(void);
int fn_801AC490(char*);
void fn_80272494(int); void fn_802724A0(int); void fn_80272488(int); void fn_802724AC(int);
void fn_802724B8(int); void fn_802724C4(int); void fn_802724D0(int); void fn_8027247C(int);
void fn_80272470(int); void fn_802724F4(int); void fn_802724DC(int); void fn_802724E8(int);
void fn_80272524(int); void fn_80272500(int); void fn_8027250C(int); void fn_80272518(int);
int fn_80272128(void);
void fn_801B88C8(void);
}
// Game init: remember the start path, configure the platform, link the variable manager, apply the
// config (+0x3ac.. +0x3fc) to the subsystems, then start them; 0 on the first failure.
extern "C" int fn_801AC00C(char* g, const char* path)
{
    fn_801B76F4();
    if (path && *path) {
        F(char*, g, 0x388) = new char[fn_80190E70(path) + 1];
        fn_80190DEC(F(char*, g, 0x388), path);
    }
    lbl_80404ED8->Configure(g + 0x38c);
    if (F(char*, g, 0x6f8)) {
        F(char*, g, 0x6fc) = fn_801AE1A8(operator new(8), F(char*, g, 0x6f8));
        fn_801C1A40(F(char*, g, 0x6f8), F(char*, g, 0x6fc));
        fn_801AC51C(g);
        fn_801C20F8(F(char*, g, 0x6f8), g + 0x400);
    }
    fn_801B88BC(F(int, g, 0x3ac));
    fn_801B8898(F(int, g, 0x3b0));
    fn_801B888C(F(int, g, 0x3b4));
    fn_801B88A4(F(int, g, 0x3b8));
    fn_801B88B0(F(int, g, 0x3bc));
    if (!fn_801B8628()) return 0;
    if (!fn_801AC490(g)) return 0;
    fn_80272494(F(int, g, 0x3c0));
    fn_802724A0(F(int, g, 0x3c4));
    fn_80272488(F(int, g, 0x3c8));
    fn_802724AC(F(int, g, 0x3cc));
    fn_802724B8(F(int, g, 0x3d0));
    fn_802724C4(F(int, g, 0x3d4));
    fn_802724D0(F(int, g, 0x3d8));
    fn_8027247C(F(int, g, 0x3e0));
    fn_80272470(F(int, g, 0x3dc));
    fn_802724F4(F(int, g, 0x3e4));
    fn_802724DC(F(int, g, 0x3e8));
    fn_802724E8(F(int, g, 0x3ec));
    fn_80272524(F(int, g, 0x3f0));
    fn_80272500(F(int, g, 0x3f4));
    fn_8027250C(F(int, g, 0x3f8));
    fn_80272518(F(int, g, 0x3fc));
    if (!fn_80272128()) return 0;
    if (!lbl_80404ED8->Start()) return 0;
    lbl_804055B8 = 0;
    fn_801B88C8();
    return 1;
}
