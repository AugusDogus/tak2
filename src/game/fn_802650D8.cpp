#include "port/types.h"
#include "game/vtab.h"
struct M { char pad[0x3c]; VS1(a) virtual int S1(char*); };
struct O { GP(M) m; S32 h4; S32 h8; };
extern "C" {
extern char lbl_80381D44[];
extern char lbl_80381D48[];
extern const F32 lbl_80381D4C[];
extern const F32 lbl_80381D50[];
int fn_8026556C(void*);
int fn_80265690(void*);
char* fn_8026568C(void*);
float fn_80265698(void*);
void fn_80264AB4(M*, void*);
void fn_802648D4(M*, int, float);
void fn_802649BC(M*, int);
void fn_80263FDC(M*, int, float);
void fn_80190DEC(char*, char*);
void fn_80190CB4(char*, char*);
}
extern "C" void fn_802650D8(O* o, float f31)
{
    if (o->m) {
        char* m = (char*)o + 0x38;
        if (!fn_8026556C(m)) {
            fn_80264AB4(o->m, &o->h4);
            fn_80264AB4(o->m, &o->h8);
            if (!fn_80265690(m)) {
                M* mg = o->m;
                int r = mg->S1(fn_8026568C(m));
                M* m2 = o->m;
                o->h4 = r;
                fn_802648D4(m2, r, fn_80265698(m) * f31);
                fn_802649BC(o->m, o->h4);
            } else {
                char b1[0x20];
                char b2[0x20];
                fn_80190DEC(b1, fn_8026568C(m));
                fn_80190CB4(b1, lbl_80381D44);
                fn_80190DEC(b2, fn_8026568C(m));
                fn_80190CB4(b2, lbl_80381D48);
                int r = o->m->S1(b1);
                M* m2 = o->m;
                o->h4 = r;
                fn_802648D4(m2, r, fn_80265698(m) * f31);
                fn_80263FDC(o->m, o->h8, lbl_80381D4C[0]);
                fn_802649BC(o->m, o->h4);
                int r2 = o->m->S1(b2);
                M* m3 = o->m;
                o->h8 = r2;
                fn_802648D4(m3, r2, fn_80265698(m) * f31);
                fn_80263FDC(o->m, o->h8, lbl_80381D50[0]);
                fn_802649BC(o->m, o->h8);
            }
        }
    }
}
