#include "port/types.h"
extern "C" {
struct A { char pad[0x44]; S32 count; S32 last; char pad2[0x10]; S32 flag; S32 results[3]; };
void fn_80181DD8(A* a, int x);
void fn_80181DB4(A* a, int i);
void fn_800743A4(A* a, int i);
int fn_80071CEC(A* a);
int SaveGame__ScanStorageSlots(A* self) {
    int found = 0;
    int i;
    self->count = 0;
    fn_80181DD8(self, 0);
    for (i = 0; i < 3; i++) fn_80181DB4(self, i);
    for (i = 0; i < 3; i++) {
        fn_800743A4(self, i);
        int r = fn_80071CEC(self);
        if (r == 0) {
            self->results[i] = r;
            if (!found) { self->last = i; self->flag = 1; }
            self->count++;
            found = 1;
        } else {
            self->last = i;
            if (r != 2) return r;
        }
    }
    return found ? 0 : 2;
}
}
