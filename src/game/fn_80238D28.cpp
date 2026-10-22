#include "port/types.h"
extern "C" {
extern S32 lbl_803A93CC[];
void fn_8032013C(void);
void fn_8031E88C(int a, S32* b, S32* c);
void fn_8031E968(int a);
void fn_802B328C(int a);
void fn_802BA2C4(int a);
void fn_802BA254(void);
void fn_802B23A0(int a);
}
// Boot-time audio/pad setup sequence.
extern "C" void fn_80238D28(void)
{
    int a;
    int b;
    fn_8032013C();
    fn_8031E88C(lbl_803A93CC[0], &a, &b);
    fn_8031E968(b);
    fn_802B328C(0);
    fn_802BA2C4(0);
    fn_802BA254();
    fn_802BA2C4(1);
    fn_802BA254();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA254();
}
