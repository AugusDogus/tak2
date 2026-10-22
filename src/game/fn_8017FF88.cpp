// Decoder record: instruction word value/mask, operand field mask, field shift.
struct Op { unsigned value, mask, field; int shift; };
extern "C" {
extern char lbl_803BF7B8[];              // 2 x 0x18 bytes, zeroed
extern char lbl_803BF7E8[];              // 2 x 8 bytes, zeroed
extern char lbl_803BF7F8[];
extern char lbl_803C4CB4[];              // 4 x 0x224-byte objects
extern char lbl_803C57EC[];              // 2 x 0x224-byte objects
extern Op lbl_803C5C4C[38];              // decoder table
extern float lbl_803C5EAC[12];
extern char lbl_803C605C[], lbl_803C6080[], lbl_803C6098[];   // three rings
extern float lbl_803C63D0[12];           // four vectors
extern unsigned lbl_80405BBC, lbl_80405BC0, lbl_80405BC4, lbl_80405BC8, lbl_80405BCC, lbl_80405BD0,
    lbl_80405BD4, lbl_80405BD8, lbl_80405BDC, lbl_80405BE0, lbl_80405BE4, lbl_80405BE8,
    lbl_80405BEC, lbl_80405BF0, lbl_80405BF4, lbl_80405BF8, lbl_80405BFC, lbl_80405C00,
    lbl_80405C04, lbl_80405C08, lbl_80405C0C, lbl_80405C10, lbl_80405C14, lbl_80405C18,
    lbl_80405C1C, lbl_80405C20, lbl_80405C24, lbl_80405C28, lbl_80405C2C;
void fn_80052B88(char*);                 // ctor
void fn_80052D04(char*, int);            // dtor
void fn_80053F78(char*);                 // 0x224-byte object ctor
void fn_8011A688(char*);                 // 0x224-byte object ctor (second kind)
void fn_8011A6FC(char*, int);            // its dtor
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
static const Op kOps[38] = {
    { 0x00000000, 0x00000000, 0xe0000000, 29 },
    { 0x20000000, 0xe0000000, 0x00000000, 29 },
    { 0x40000000, 0xe0000000, 0x00000000, 29 },
    { 0x60000000, 0xe0000000, 0x1c000000, 26 },
    { 0x80000000, 0xe0000000, 0x10000000, 28 },
    { 0x64000000, 0xfc000000, 0x00000000, 26 },
    { 0x68000000, 0xfc000000, 0x00000000, 26 },
    { 0x6c000000, 0xfc000000, 0x00000000, 26 },
    { 0x70000000, 0xfc000000, 0x00000000, 26 },
    { 0x74000000, 0xfc000000, 0x00000000, 26 },
    { 0x78000000, 0xfc000000, 0x00000000, 26 },
    { 0x90000000, 0xf0000000, 0x0c000000, 26 },
    { 0x94000000, 0xfc000000, 0x03000000, 24 },
    { 0x98000000, 0xfc000000, 0x03c00000, 22 },
    { 0x98400000, 0xffc00000, 0x00380000, 19 },
    { 0x98800000, 0xffc00000, 0x00000000, 22 },
    { 0x98480000, 0xfff80000, 0x00070000, 16 },
    { 0x9c000000, 0xfc000000, 0x00000000, 26 },
    { 0x95000000, 0xff000000, 0x00000000, 24 },
    { 0x96000000, 0xff000000, 0x00800000, 23 },
    { 0x97000000, 0xff000000, 0x00000000, 24 },
    { 0x96800000, 0xff800000, 0x00000000, 23 },
    { 0x98c00000, 0xffc00000, 0x00000000, 22 },
    { 0x99000000, 0xffc00000, 0x00000000, 22 },
    { 0x99400000, 0xffc00000, 0x00000000, 22 },
    { 0x99800000, 0xffc00000, 0x00000000, 22 },
    { 0x9a000000, 0xffc00000, 0x00000000, 22 },
    { 0x98500000, 0xfff80000, 0x00000000, 19 },
    { 0x98580000, 0xfff80000, 0x00000000, 19 },
    { 0x98600000, 0xfff80000, 0x00000000, 19 },
    { 0x98680000, 0xfff80000, 0x00000000, 19 },
    { 0x98490000, 0xffff0000, 0x0000c000, 14 },
    { 0x984a0000, 0xffff0000, 0x00000000, 16 },
    { 0x984b0000, 0xffff0000, 0x00000000, 16 },
    { 0x984c0000, 0xffff0000, 0x00000000, 16 },
    { 0x984d0000, 0xffff0000, 0x00000000, 16 },
    { 0x98494000, 0xffffc000, 0x00000000, 14 },
    { 0x98498000, 0xffffc000, 0x00000000, 14 },
};
// 2, 3, 2, 1.7, 2.2, 1.7, 1, 1, 1, 1, 1, 1
static const unsigned kFloats[12] = { 0x40000000, 0x40400000, 0x40000000, 0x3fd9999a, 0x400ccccd, 0x3fd9999a, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000 };
// (0, 0.75, 0) (-0.35, 0.7, 0) (-0.35, 0.7, 0.25) (0.2, 0.2, 0.2)
static const unsigned kVecs[12] = { 0x00000000, 0x3f400000, 0x00000000, 0xbeb33333, 0x3f333333, 0x00000000, 0xbeb33333, 0x3f333333, 0x3e800000, 0x3e4ccccd, 0x3e4ccccd, 0x3e4ccccd };
static inline void InitRing(char* r, int cap, int grow)
{
    F(void**, r, 0) = new void*[cap];
    F(int, r, 4) = 0; F(int, r, 8) = cap; F(int, r, 0xc) = grow; F(int, r, 0x10) = 0; F(int, r, 0x14) = 0;
}
// Static initialisation (init != 0) / destruction of this TU's globals, priority 0xffff: flag
// constants and masks, the instruction decoder table, tuning floats, three rings, four vectors.
extern "C" void fn_8017FF88(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        int i;
        for (i = 0; i < 12; i++) F(int, lbl_803BF7B8, i * 4) = 0;
        for (i = 0; i < 4; i++) F(int, lbl_803BF7E8, i * 4) = 0;
        fn_80052B88(lbl_803BF7F8);
        for (i = 0; i < 4; i++) fn_80053F78(lbl_803C4CB4 + i * 0x224);
        for (i = 0; i < 2; i++) fn_8011A688(lbl_803C57EC + i * 0x224);
        lbl_80405BC4 = 0x40000000; lbl_80405BC0 = 0x80000000; lbl_80405BC8 = 0x20000000;
        lbl_80405BE4 = 0x400000; lbl_80405BBC = 0; lbl_80405BD0 = 0x8000000;
        lbl_80405BD8 = 0x2000000; lbl_80405BEC = ~0u; lbl_80405BCC = 0x10000000;
        lbl_80405BD4 = 0x4000000; lbl_80405BDC = 0x1000000; lbl_80405BE0 = 0x800000;
        lbl_80405BE8 = 0x200000;
        lbl_80405BF4 = lbl_80405BC0 | lbl_80405BC4;
        lbl_80405BF0 = ~(lbl_80405BC0 | lbl_80405BC4 | lbl_80405BC8 | lbl_80405BE4);
        lbl_80405BF8 = 1; lbl_80405BFC = 2; lbl_80405C00 = 4; lbl_80405C04 = 8;
        lbl_80405C08 = 0x10; lbl_80405C0C = 0x20; lbl_80405C10 = 0x40;
        lbl_80405C28 = lbl_80405BD0 | lbl_80405BD8;
        lbl_80405C14 = 0x80; lbl_80405C18 = 0x200; lbl_80405C1C = 0x400; lbl_80405C20 = 0x800;
        lbl_80405C24 = 0x1000;
        for (i = 0; i < 38; i++) lbl_803C5C4C[i] = kOps[i];
        for (i = 0; i < 12; i++) ((unsigned*)lbl_803C5EAC)[i] = kFloats[i];
        InitRing(lbl_803C605C, 8, 8);
        InitRing(lbl_803C6080, 0x20, 8);
        InitRing(lbl_803C6098, 8, 8);
        for (i = 0; i < 12; i++) ((unsigned*)lbl_803C63D0)[i] = kVecs[i];
        lbl_80405C2C = 0x3f;
    } else {
        if (F(void**, lbl_803C6098, 0)) delete F(void**, lbl_803C6098, 0);
        if (F(void**, lbl_803C6080, 0)) delete F(void**, lbl_803C6080, 0);
        if (F(void**, lbl_803C605C, 0)) delete F(void**, lbl_803C605C, 0);
        for (int i = 1; i >= 0; i--) fn_8011A6FC(lbl_803C57EC + i * 0x224, 0);
        fn_80052D04(lbl_803BF7F8, 2);
    }
}
