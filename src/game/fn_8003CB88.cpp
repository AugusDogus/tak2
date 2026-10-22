#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8034C344[];             // "fonts\\karavan"
void fn_802B3F84(S32*);                 // set clear colour
void fn_802B3F94(int);
void fn_802C78D8(const char*);          // load font
void fn_80048DC0(void*);
void fn_80044040(void*);
}

// Front-end init: black clear colour, load the font, start the menu.
extern "C" int fn_8003CB88(char* p) {
    F(unsigned char, p, 0x46a02) = F(unsigned char, p, 0x46a01) = F(unsigned char, p, 0x46a00) = 0;
    F(unsigned char, p, 0x46a03) = 0xff;
    int col = F(int, p, 0x46a00);
    fn_802B3F84(&col);
    fn_802B3F94(1);
    fn_802C78D8(lbl_8034C344);
    fn_80048DC0(p + 0xc);
    fn_80044040(p + 0xc);
    return 1;
}
