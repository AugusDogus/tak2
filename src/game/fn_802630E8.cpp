#include "port/types.h"
struct G { char pad[0x2c]; GP(void) f2c; };
struct O {
    char pad[0x1f];
    char b1f;
    S32 i20, i24;
    GP(void) vp28;
    S32 i2c, i30, i34, i38, i3c, i40, i44, i48, i4c, i50;
    unsigned char b54;
};
extern "C" {
extern char lbl_803826B8[];
extern char lbl_80382070[];
extern G lbl_80404C60;
extern GP(void) lbl_80404CC8;
void fn_80191044(O*, char*, int);
void fn_80263290(char*, char*);
int DVDConvertPathToEntrynum(char*);
int fn_8019E38C(int, G*);
int fn_8019E800(G*, int, int, void*);
void fn_802631F4(void);
}
extern "C" O* fn_802630E8(O* o, char* path, int x) {
    char tmp[0x100];
    o->vp28 = lbl_803826B8;
    int z = 0;
    fn_80191044(o, path, 0x1f);
    o->b1f = 0;
    o->vp28 = lbl_80382070;
    fn_80263290(path, tmp);
    o->i40 = z;
    o->i30 = x;
    o->i3c = z;
    o->i38 = z;
    o->i2c = z;
    o->i50 = z;
    o->i44 = z;
    o->i48 = z;
    o->i4c = z;
    o->b54 = 0x80;
    int n = DVDConvertPathToEntrynum(tmp);
    o->i24 = n;
    if (n == -1) {
        o->i20 = z;
    } else {
        int r = fn_8019E38C(n, &lbl_80404C60);
        if (r) {
            int one = 1;
            o->i2c = one;
            lbl_80404CC8 = o;
            lbl_80404C60.f2c = o;
            o->i34 = one;
            r = fn_8019E800(&lbl_80404C60, 0, 0, (void*)fn_802631F4);
            if (r) o->i20 = one;
            else o->i20 = r;
        } else {
            o->i20 = r;
        }
    }
    return o;
}
