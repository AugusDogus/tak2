#include "port/types.h"
struct G { char pad[0x2c]; GP(void) f2c; };  // DVD command block, user data last
struct O {
    char pad[0x1f];
    char b1f;
    S32 i20, i24;
    GP(void) vp28;
    S32 i2c, i30, i34, i38, i3c; volatile S32 i40, i44;  // written by the DVD callback fn_8026326C, polled by fn_80262F28
    S32 i48, i4c, i50;
    unsigned char b54;
};
extern "C" {
extern char lbl_803826B8[];
extern char lbl_80382070[];
extern G lbl_80404C60;
extern G lbl_80404C9C;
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
    fn_80191044(o, path, 0x1f);
    o->b1f = 0;
    o->vp28 = lbl_80382070;
    fn_80263290(path, tmp);
    o->i40 = 0;
    o->i30 = x;
    o->i3c = 0;
    o->i38 = 0;
    o->i2c = 0;
    o->i50 = 0;
    o->i44 = 0;
    o->i48 = 0;
    o->i4c = 0;
    o->b54 = 0x80;
    o->i24 = DVDConvertPathToEntrynum(tmp);
    if (o->i24 == -1) {
        o->i20 = 0;
        return o;
    }
    int ok = fn_8019E38C(o->i24, &lbl_80404C60);
    if (ok) {
        o->i2c = 1;
        lbl_80404C9C.f2c = o;
        lbl_80404C60.f2c = o;
        o->i34 = 1;
        ok = fn_8019E800(&lbl_80404C60, 0, 0, (void*)fn_802631F4);
    }
    if (!ok) o->i20 = ok;
    else o->i20 = 1;
    return o;
}
