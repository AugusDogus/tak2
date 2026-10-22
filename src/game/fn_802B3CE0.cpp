#include "port/types.h"
extern "C" {
extern char lbl_8038470C[];
extern char lbl_80384728[];
extern char lbl_80384748[];
extern char lbl_80384770[];
extern char lbl_80384798[];
extern char lbl_803847C8[];
void fn_80324784(S32*, S32*, S32*, S32*);
void fn_8031E83C(unsigned char*, unsigned char*, unsigned char*, unsigned char*, unsigned char*);
int OSReport(const char*, ...);
}
extern "C" void fn_802B3CE0(void)
{
    unsigned char x0;
    unsigned char x1;
    unsigned char x2;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    int h;
    fn_80324784(&a, &b, &c, &d);
    int r30 = 1;
    fn_80324784(&e, &f, &g, &h);
    int r29 = f == b;
    int r31 = e == a;
    if (h == d)
        r30 = 0;
    int r28 = 1;
    if (g == c)
        r28 = 0;
    fn_8031E83C(&x0, &x0, &x1, &x2, &x0);
    OSReport(lbl_8038470C, x1, x2, r29, r31, r30, r28);
    if (!r31 && r30)
        OSReport(lbl_80384728);
    else if (!r29 && r31 && r30)
        OSReport(lbl_80384748);
    else if (x2 == 0 && r29 && r31 && r30)
        OSReport(lbl_80384770);
    else if (x1 && x2 && r29 && r31 && r30 && r28)
        OSReport(lbl_80384798);
    else
        OSReport(lbl_803847C8);
}
