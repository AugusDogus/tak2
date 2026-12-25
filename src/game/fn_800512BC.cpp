#include "port/types.h"
struct Page { char d[0x198]; virtual ~Page(); };
struct Set {
    GP(Page) p[6];
    void Clear() {
        delete p[0];
        delete p[1];
        delete p[2];
        delete p[3];
        delete p[4];
        delete p[5];
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
    }
};
extern "C" {
extern Set lbl_803BF7B8[];
}

// Delete the six pages of set i and clear them.
extern "C" void fn_800512BC(int i) {
    lbl_803BF7B8[i].Clear();
}
