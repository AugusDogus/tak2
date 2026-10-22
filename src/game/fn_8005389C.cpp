#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Sounds {
    char pad[0x100];
};
extern "C" {
void fn_801CB128(Sounds*, const char*);         // set the sound path
void fn_801CADA8(Sounds*);                      // reset
void fn_801CB92C(Sounds*, const char*, const char*, int);   // register a sound
extern GP(char) lbl_804058E4;
extern struct Sounds lbl_803D53E4;
extern char lbl_803BF0E0[];
extern char lbl_8034BB90[], lbl_8034CC00[], lbl_8034E3E8[];
extern char lbl_8034F21C[];
extern char lbl_8034F224[];
extern char lbl_8034F22C[];
extern char lbl_8034F244[];
extern char lbl_8034F248[];
extern char lbl_8034F258[];
extern char lbl_8034F26C[];
extern char lbl_8034F280[];
extern char lbl_8034F288[];
extern char lbl_8034F294[];
extern char lbl_8034F29C[];
extern char lbl_8034F2A4[];
extern char lbl_8034F2B0[];
extern char lbl_8034F2C0[];
extern char lbl_8034F2CC[];
extern char lbl_8034F2DC[];
extern char lbl_8034F2EC[];
extern char lbl_8034F2F4[];
extern char lbl_8034F2FC[];
extern char lbl_8034F308[];
extern char lbl_8034F310[];
extern char lbl_8034F31C[];
extern char lbl_8034F324[];
extern char lbl_8034F32C[];
extern char lbl_8034F334[];
extern char lbl_8034F344[];
extern char lbl_8034F34C[];
extern char lbl_8034F364[];
extern char lbl_8034F37C[];
extern char lbl_8034F398[];
void* fn_80055E38(void*, const char*);
void fn_802752C4(void*, int);
void fn_801C0580(const char*, int);
void fn_80053B90(void*, const char*);   // load a data file
void fn_80053CB8(void*, const char*);
void fn_80053ECC(void*);
void fn_802BEF44(void);
void fn_80272E6C(void);
void fn_800330A4(void*, const char*);
}

// Load the front-end resources: data files, sound banks and scripts.
extern "C" void fn_8005389C(char* h) {
    int one = 1;
    F(S32, lbl_804058E4, 0x34) = one;
    void* r = fn_80055E38(h + 0x549c, lbl_8034F21C);
    if (r) fn_802752C4(r, 1);
    fn_801CB128(&lbl_803D53E4, lbl_8034BB90);
    fn_801C0580(lbl_8034F224, 4);
    fn_80053B90(h, lbl_8034F22C);
    fn_801CADA8(&lbl_803D53E4);
    fn_801CB128(&lbl_803D53E4, lbl_8034F244);
    fn_80053B90(h, lbl_8034CC00);
    fn_80053B90(h, lbl_8034F248);
    fn_80053B90(h, lbl_8034F258);
    fn_80053B90(h, lbl_8034E3E8);
    fn_80053B90(h, lbl_8034F26C);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F280, lbl_8034F288, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F294, lbl_8034F288, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F29C, lbl_8034F288, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2A4, lbl_8034F288, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2B0, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2C0, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2CC, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2DC, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2EC, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2F4, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F2FC, 0, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F308, lbl_8034F310, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F31C, lbl_8034F310, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F324, lbl_8034F310, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F32C, lbl_8034F310, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F334, lbl_8034F310, 1);
    fn_801CB92C(&lbl_803D53E4, lbl_8034F344, lbl_8034F310, 1);
    fn_80053CB8(h, lbl_8034F34C);
    fn_80053CB8(h, lbl_8034F364);
    fn_80053ECC(h);
    fn_80053B90(h, lbl_8034F37C);
    fn_802BEF44();
    fn_80272E6C();
    F(S32, lbl_804058E4, 0x34) = 0;
    fn_800330A4(lbl_803BF0E0, lbl_8034F398);
    F(S32, h, 0x150) = one;
}
