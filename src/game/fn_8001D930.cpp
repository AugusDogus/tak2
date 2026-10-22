#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char lbl_803D5340[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_802AB73C(void*, void*, int*);
void fn_801BB9E0(void*);
void fn_801BBA44(void*);

extern char* lbl_804056A0;     // animation manager
extern float lbl_80346998[];
int fn_80066874(void);
const char* fn_80068908(int);
int fn_8018E650(char*, const char*, ...);     // sprintf
void fn_80068070(void*, char*, char*);
void fn_801C1D78(void*, char*);
void fn_801C211C(void*, char*, char*);
void fn_801C2AE0(void*, char*, char*, float*, int, int, int, int, float);
void fn_801C239C(void*, char*);
}

// Script (anim, clip): play clip on anim for the current level/area and return its length.
extern "C" void fn_8001D930(char* a, void* b) {
    char area[0x40];
    char path[0x80];
    int own1, own2;
    float len;
    fn_8018E650(area, fn_80068908(fn_80066874()));
    char* anim = fn_802AB73C(a, b, &own1);
    char* clip = fn_802AB73C(a, b, &own2);
    fn_80068070(lbl_80404F64, path, area);
    fn_801C1D78(lbl_804056A0, anim);
    fn_801C211C(lbl_804056A0, anim, path);
    fn_801C2AE0(lbl_804056A0, anim, clip, &len, 0, 0, -1, 0, lbl_80346998[0]);
    fn_801C239C(lbl_804056A0, anim);
    fn_801C1D78(lbl_804056A0, anim);
    if (own1 && anim) delete[] anim;
    if (own2 && clip) delete[] clip;
    fn_802AB5A4(a, b, len);
}
