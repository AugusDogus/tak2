#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_804056A0;            // settings registry
extern char lbl_80389BE8[], lbl_80389C90[], lbl_80389D80[], lbl_80389E04[], lbl_8038A8C8[], lbl_8038A8DC[], lbl_8038A8E8[], lbl_8038A8F4[], lbl_8038A900[], lbl_8038A910[], lbl_8038A920[], lbl_8038A934[], lbl_8038A948[], lbl_8038A95C[], lbl_8038A970[], lbl_8038A984[], lbl_8038A994[], lbl_8038A9AC[], lbl_8038A9B8[], lbl_8038A9C4[], lbl_8038A9CC[], lbl_8038A9D4[], lbl_8038A9DC[], lbl_8038A9E8[], lbl_8038A9F8[], lbl_8038AA04[], lbl_8038AA10[], lbl_8038AA20[], lbl_8038AA38[], lbl_8038AA58[], lbl_8038AA6C[], lbl_8038AA78[], lbl_8038AA84[], lbl_8038AA90[], lbl_8038AA9C[], lbl_8038AAAC[], lbl_8038AABC[], lbl_8038AAD4[], lbl_8038AAE4[], lbl_8038AAF8[], lbl_8038AB00[], lbl_8038AB08[], lbl_8038AB18[], lbl_8038AB24[], lbl_8038AB30[], lbl_8038AB38[], lbl_8038AB40[], lbl_8038AB48[], lbl_8038AB50[], lbl_8038AB64[], lbl_8038AB78[], lbl_8038AB80[], lbl_8038AB90[], lbl_8038AB98[], lbl_8038ABA8[], lbl_8038ABB0[], lbl_8038ABBC[], lbl_8038ABC4[], lbl_8038ABCC[], lbl_8038ABD8[], lbl_8038ABE4[], lbl_8038ABF0[], lbl_8038ABFC[], lbl_8038AC04[], lbl_8038AC10[], lbl_8038AC1C[], lbl_8038AC28[], lbl_8038AC3C[], lbl_8038AC48[], lbl_8038AC54[];
extern F32 lbl_8038AC64[1];              // default of the float settings
char* fn_802FEF50(const char*, int, int, const char*);   // "%s%d_%d%s"-style key into a static buffer
char* fn_802FEF04(const char*, int, const char*);        // "%s%d%s"-style key
int fn_801C28EC(char*, char*, const char*, void*, int, int, int, int, int);   // byte
int fn_801C2714(char*, char*, const char*, void*, int, int, int, int, int);
int fn_801C2800(char*, char*, const char*, void*, int, int, int, int, int);
int fn_801C2EC4(char*, char*, const char*, void*, int, int, int);
void fn_801C2AE0(char*, char*, const char*, float*, int, int, int, int, float);
int fn_801C307C(char*, char*, const char*, void*, int, int, int, int);
int fn_801C3164(char*, char*, const char*, Vec3f*, int, int, int, int);
}

// Reads the whole tuning record p (a creature/vehicle class) from the settings section `sec`: the flat table of
// named values first, then the 10x10 grid of byte flags (+0x420, key "<fmt><i>_<j><suffix>", 10 per cell), the
// level cap, and the five 0xb0-byte sub-records at +0x9c.. (key "<fmt><i><suffix>").
extern "C" void fn_802FDF9C(char* sec, char* p) {
    fn_801C2EC4(lbl_804056A0, sec, lbl_8038A8C8, p, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A8DC, (F32*)(p + 0x4), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A8E8, (F32*)(p + 0x8), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A8F4, p + 0xc, 0, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A900, p + 0xd, 0, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A910, p + 0xe, 0, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A920, p + 0xf, 0, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A934, p + 0x10, 0, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A948, p + 0x11, 0, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A95C, (F32*)(p + 0x14), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A970, (F32*)(p + 0x18), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A984, (F32*)(p + 0x1c), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A994, (F32*)(p + 0x20), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A9AC, (F32*)(p + 0x30), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A9B8, (F32*)(p + 0x34), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A9C4, p + 0x40c, 0, 0, 0, -1, 0);
    fn_801C28EC(lbl_804056A0, sec, lbl_8038A9CC, p + 0x40d, 0, 0, 0, -1, 0);
    fn_801C3164(lbl_804056A0, sec, lbl_80389BE8, (Vec3f*)(p + 0x410), 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A9D4, (F32*)(p + 0x41c), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2EC4(lbl_804056A0, sec, lbl_8038A9DC, p + 0x24, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, sec, lbl_80389D80, p + 0x28, 0, -1, 0);
    fn_801C2EC4(lbl_804056A0, sec, lbl_80389C90, p + 0x2c, 0, -1, 0);
    fn_801C2800(lbl_804056A0, sec, lbl_8038A9E8, p + 0x808, 0, 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038A9F8, (F32*)(p + 0x80c), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA04, (F32*)(p + 0x810), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA10, (F32*)(p + 0x814), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA20, (F32*)(p + 0x818), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA38, (F32*)(p + 0x81c), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA58, (F32*)(p + 0x824), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA6C, (F32*)(p + 0x828), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA78, (F32*)(p + 0x82c), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA84, (F32*)(p + 0x830), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA90, (F32*)(p + 0x834), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AA9C, (F32*)(p + 0x838), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AAAC, (F32*)(p + 0x83c), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AABC, (F32*)(p + 0x840), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AAD4, (F32*)(p + 0x844), 0, 0, -1, 0, lbl_8038AC64[0]);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AAE4, (F32*)(p + 0x848), 0, 0, -1, 0, lbl_8038AC64[0]);
    for (int i = 0; i <= 9; i++) {
        for (int j = 0; j <= 9; j++) {
            char* c = p + 0x420 + i * 100 + j * 10;
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB00), c + 0, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB08), c + 1, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB18), c + 2, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB24), c + 3, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB30), c + 4, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB38), c + 5, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB40), c + 6, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB48), c + 7, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB50), c + 8, 0, 0, 0, -1, 0);
            fn_801C28EC(lbl_804056A0, sec, fn_802FEF50(lbl_8038AAF8, i, j, lbl_8038AB64), c + 9, 0, 0, 0, -1, 0);
        }
    }
    fn_801C307C(lbl_804056A0, sec, lbl_80389E04, p + 0x38, 0x63, 0, -1, 0);
    for (int i = 0; i <= 4; i++) {
        char* r = p + i * 0xb0;
        fn_801C2714(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AB80), r + 0x9c, 0, 0, 0, -1, 0);
        fn_801C307C(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AB90), r + 0xa1, 0x1f, 0, -1, 0);
        fn_801C28EC(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AB98), r + 0xa0, 0, 0, 0, -1, 0);
        fn_801C307C(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABA8), r + 0xc1, 0x1f, 0, -1, 0);
        fn_801C307C(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABB0), r + 0xe1, 0x1f, 0, -1, 0);
        fn_801C2AE0(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABBC), (F32*)(r + 0x104), 0, 0, -1, 0, lbl_8038AC64[0]);
        fn_801C2AE0(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABC4), (F32*)(r + 0x108), 0, 0, -1, 0, lbl_8038AC64[0]);
        fn_801C2AE0(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABCC), (F32*)(r + 0x10c), 0, 0, -1, 0, lbl_8038AC64[0]);
        fn_801C2AE0(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABD8), (F32*)(r + 0x110), 0, 0, -1, 0, lbl_8038AC64[0]);
        fn_801C3164(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABE4), (Vec3f*)(r + 0x128), 0, 0, -1, 0);
        fn_801C3164(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABF0), (Vec3f*)(r + 0x134), 0, 0, -1, 0);
        fn_801C3164(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038ABFC), (Vec3f*)(r + 0x140), 0, 0, -1, 0);
        fn_801C2EC4(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AC04), r + 0x114, 0, -1, 0);
        fn_801C2EC4(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AC10), r + 0x118, 0, -1, 0);
        fn_801C2EC4(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AC1C), r + 0x11c, 0, -1, 0);
        fn_801C2AE0(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AC28), (F32*)(r + 0x120), 0, 0, -1, 0, lbl_8038AC64[0]);
        fn_801C2AE0(lbl_804056A0, sec, fn_802FEF04(lbl_8038AB78, i, lbl_8038AC3C), (F32*)(r + 0x124), 0, 0, -1, 0, lbl_8038AC64[0]);
    }
    fn_801C3164(lbl_804056A0, sec, lbl_8038AC48, (Vec3f*)(p + 0x850), 0, 0, -1, 0);
    fn_801C2AE0(lbl_804056A0, sec, lbl_8038AC54, (F32*)(p + 0x85c), 0, 0, -1, 0, lbl_8038AC64[0]);
}
