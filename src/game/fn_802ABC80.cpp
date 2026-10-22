#include "port/types.h"
struct En { S32 key, val, obj; };
struct T { S32 count; En e[1]; };
extern "C" {
extern T lbl_803D7120;
int fn_80190E70(const char*);
int fn_801BFEA8(const char*, int, int);
}
extern "C" int fn_802ABC80(int self, const char* name, int val)
{
    int h = fn_801BFEA8(name, fn_80190E70(name), 0);
    for (int i = 0; i < lbl_803D7120.count; i++) {
        if (lbl_803D7120.e[i].key == h) {
            En* e = &lbl_803D7120.e[i];
            if (e->obj == self) {
                e->obj = self;
                e->val = val;
                return e->obj;
            }
            return 0;
        }
    }
    int n = lbl_803D7120.count;
    lbl_803D7120.e[n].key = h;
    lbl_803D7120.e[lbl_803D7120.count].val = val;
    int old = lbl_803D7120.e[lbl_803D7120.count].obj;
    lbl_803D7120.e[lbl_803D7120.count].obj = self;
    lbl_803D7120.count++;
    return old;
}
