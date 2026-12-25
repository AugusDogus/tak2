#include "port/types.h"
struct Rec { GP(char) name; S32 id; char pad[0x14 - 8]; };
extern "C" {
extern Rec lbl_80374730[];
extern GP(Rec) lbl_803BF238[];
extern S32 lbl_80404FA8;
extern S32 lbl_80404FAC;
int strcasecmp(const char*, const char*);
}
// Find a table entry by name: on first use build the name-sorted index (insertion sort) and the
// search step (largest power of two below the count, minus one), then binary-search it.
extern "C" Rec* FindActorTypeInfo(const char* name)
{
    if (!lbl_80404FA8) {
        lbl_80404FA8 = 0x10d;
        lbl_80404FAC = 1;
        do lbl_80404FAC = lbl_80404FAC + lbl_80404FAC;
        while (lbl_80404FAC - 1 < lbl_80404FA8);
        lbl_80404FAC = lbl_80404FAC / 2 - 1;
        for (int i = 0; i < lbl_80404FA8; i++) {
            int j = 0;
            while (j < i && strcasecmp(lbl_80374730[i].name, lbl_803BF238[j]->name) > 0) j++;
            for (int k = i - 1; k >= j; k--) lbl_803BF238[k + 1] = lbl_803BF238[k];
            lbl_803BF238[j] = &lbl_80374730[i];
        }
    }
    int pos = lbl_80404FAC;
    int step = pos + 1;
    if (step) do {
        step /= 2;
        if (pos < lbl_80404FA8) {
            int c = strcasecmp(name, lbl_803BF238[pos]->name);
            if (c == 0) return lbl_803BF238[pos];
            if (!(c < 0)) {
                pos += step;
                continue;
            }
        }
        pos -= step;
    } while (step);
    return 0;
}
