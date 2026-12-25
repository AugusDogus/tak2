// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct SoftBodyParams { S32 refs; GP(SoftBodyParams) next; char pad[4]; char name[0x40]; };
extern GP(SoftBodyParams) lbl_80405808;
int fn_8028146C(SoftBodyParams* e, void* ref);
int strncmp(const char* left, const char* right, unsigned int n);
void* Heap_New(unsigned int size);
SoftBodyParams* fn_80280F04(void* mem);
void fn_8028110C(SoftBodyParams* e, char* name, int extra);
void fn_802814A0(SoftBodyParams* e, void* ref);
}
extern "C" SoftBodyParams* SoftBodyParams__Acquire(void* ref, char* name, int extra)
{
    SoftBodyParams* e;
    for (e = lbl_80405808; e != 0; e = e->next) {
        if (fn_8028146C(e, ref) != 0)
            return e;
    }
    for (e = lbl_80405808; e != 0; e = e->next) {
        if (strncmp(e->name, name, 9) == 0) {
            fn_802814A0(e, ref);
            return e;
        }
    }
    e = fn_80280F04(Heap_New(0x4c));
    e->refs = 0;
    e->next = lbl_80405808;
    lbl_80405808 = e;
    fn_8028110C(e, name, extra);
    fn_802814A0(e, ref);
    return e;
}
