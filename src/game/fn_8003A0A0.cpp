#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(U16) lbl_80404C38[];  // curve libraries
extern S32 lbl_80404E70;                // number of libraries
int fn_8003A9EC(char*);                 // channel of the current token (0: none)
int fn_80038374(char*, int, int, int);  // read next token of the given kind
const char* fn_80275B34(void*, int);    // curve i of a library
int fn_80190C20(const char*, const char*);   // strcmp
void fn_801C6F7C(void*, const char*);   // set curve
void fn_80035030(char*, void*, int);
}
struct Track {
    S32 kind;
    char curve[0x38];
};

// Animate a channel with a named curve: retarget the channel's track, or add a new one
// (applied at once for camera commands of definitions with flag 0x100000).
extern "C" int fn_8003A0A0(char* p) {
    int kind = fn_8003A9EC(p);
    if (!kind) return 0;
    if (!fn_80038374(p, 0x17, -1, -1)) return 0;
    const char* curve = 0;
    int j;
    for (j = 0; j < lbl_80404E70; j++) {
        U16* lib = lbl_80404C38[j];
        int i;
        for (i = 0; i < *lib; i++) {
            curve = fn_80275B34(lib, i);
            if (!fn_80190C20(p + 0x1a8, curve)) break;
            curve = 0;
        }
        if (i < *lib) break;
    }
    if (!curve) return 0;
    int idx = 0x7fffffff;
    for (j = 0; j < F(int, p, 0x21c); j++) {
        if (kind == F(Track*, p, 0x214)[j].kind) {
            idx = j;
            break;
        }
    }
    int n = F(int, p, 0x21c);
    if (idx < n) {
        fn_801C6F7C(F(Track*, p, 0x214)[idx].curve, curve);
        return 1;
    }
    if (n >= F(int, p, 0x218)) return 0;
    fn_801C6F7C(F(Track*, p, 0x214)[n].curve, curve);
    F(Track*, p, 0x214)[F(int, p, 0x21c)].kind = kind;
    int c = ++F(int, p, 0x21c);
    if (F(int, p, 0x18) == 4 && (F(unsigned, F(char*, p, 0x8), 0x4c) & 0x100000))
        fn_80035030(p, &F(Track*, p, 0x214)[c - 1], 1);
    return 1;
}
