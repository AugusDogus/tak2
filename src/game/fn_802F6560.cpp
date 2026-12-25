#include "port/types.h"
extern "C" {
extern GP(char) gTracks;
extern char lbl_80404830[];
extern char lbl_803D5FB8[];
int fn_802BDA0C(char* s, char* t, int n);
int fn_802BE000(char* s, int h, char* t, int n);
void fn_802BE2F8(char* s, int a, int b, char* t, float f);
}
struct G { char pad[0x28]; S32 v; };
struct O { char pad[0x4c]; char s[0x1c]; S32 n; S32 h; };
extern "C" void fn_802F6560(O* o, int a, int b, float f) {
    if (((G*)gTracks)->v && o->n > 1) {
        if (o->h == -1) o->h = fn_802BDA0C(o->s, lbl_80404830, (o->n & 0x7fff) << 1);
        else o->h = fn_802BE000(o->s, o->h, lbl_80404830, (o->n & 0x7fff) << 1);
        fn_802BE2F8(o->s, a, b, lbl_803D5FB8, f);
    }
}
