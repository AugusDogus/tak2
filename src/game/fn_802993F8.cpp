#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383D38[];
extern S32 lbl_803D6C30[];
void fn_802B1920(int a, int b);
int fn_802B1F64(float f);
void fn_802B1C0C(int a);
void fn_802B1D28(int a);
void fn_802B2458(void);
void fn_802B8D7C(int a);
void fn_802B8DF0(int a);
void fn_802B8E64(int a);
}
extern "C" void fn_802993F8(int v)
{
    fn_802B1920(3, v);
    fn_802B1920(0x19, fn_802B1F64(lbl_80383D38[0]));
    fn_802B1920(0x17, 0);
    fn_802B1C0C(0x16);
    fn_802B1920(0x16, -1);
    if (lbl_803D6C30[0]) fn_802B1920(0x16, 0xff8080ff);
    fn_802B1920(5, 1);
    fn_802B1920(6, 0);
    fn_802B1D28(3);
    fn_802B1D28(0x19);
    fn_802B1D28(0x17);
    fn_802B1D28(0x16);
    fn_802B1D28(5);
    fn_802B1D28(6);
    fn_802B1D28(4);
    fn_802B2458();
    fn_802B8D7C(0);
    fn_802B8DF0(2);
    fn_802B8DF0(1);
    fn_802B8E64(1);
    fn_802B8DF0(3);
    fn_802B8E64(0);
    fn_802B8D7C(3);
}
