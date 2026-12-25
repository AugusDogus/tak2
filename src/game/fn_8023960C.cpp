#include "port/types.h"
struct G { char pad[0x3c]; S32 p3c, p40; };
extern "C" {
extern F32 lbl_80380144[];
extern F32 lbl_80380148[];
extern F32 lbl_8038014C[];
extern GP(G) lbl_804058E4;
extern char lbl_803D570C[];
extern char lbl_803D573C[];
void fn_802BA2C4(int);
void fn_802BA170(void);
void fn_802B96B4(void);
void fn_802B9D70(float, float, float, float, float, float);
void fn_802B23A0(int);
void fn_802B1920(int, int);
int fn_802B2070(unsigned char*);
void fn_802B22BC(int, int, int, int, int, int, int);
void fn_80323820(int, int);
void fn_802B8E6C(int, int, int, char*);
void fn_802B8F4C(int, int, int, char*);
void fn_802B8D7C(int);
void fn_802B8DF0(int);
}
extern "C" void fn_8023960C(void) {
    unsigned char c[4];
    fn_802BA2C4(0);
    fn_802BA170();
    fn_802B96B4();
    float b = lbl_80380148[0];
    float a = lbl_80380144[0];
    fn_802B9D70(0.0f, 1.0f, 0.0f, 1.0f, lbl_8038014C[0], 1.0f);
    fn_802BA2C4(1);
    fn_802BA170();
    fn_802B96B4();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA170();
    fn_802B96B4();
    fn_802B1920(2, 2);
    fn_802B1920(5, 0);
    fn_802B1920(0x17, 0);
    fn_802B1920(0x11, 0);
    c[0] = 0xff;
    c[1] = 0xff;
    c[2] = 0xff;
    c[3] = 0xff;
    fn_802B1920(0x16, fn_802B2070(c));
    fn_802B22BC(1, 0, 0, 0, 0, 0, 0);
    fn_80323820(lbl_804058E4->p3c, lbl_804058E4->p40);
    fn_802B8E6C(3, 1, 0, lbl_803D570C);
    fn_802B8F4C(2, 1, 0, lbl_803D573C);
    fn_802B8D7C(0);
    fn_802B8D7C(3);
    fn_802B8DF0(1);
    fn_802B8DF0(2);
}
