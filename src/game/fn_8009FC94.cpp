// ppcdiff-run: PPC_POKE=0x80405070=0
// ppcdiff-run: PPC_POKE=0x80405070=0x92000000,0x92000004=0 PPC_RET=fn_800A0774=1
// ppcdiff-run: PPC_POKE=0x80405070=0x92000000,0x92000004=0 PPC_RET=fn_800A0774=0,fn_80190D44=0
// ppcdiff-run: PPC_POKE=0x80405070=0x92000000,0x92000004=0 PPC_RET=fn_800A0774=0,fn_80190D44=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
struct PlantEntry {
    S32 refs;
    GP(PlantEntry) next;
    char pad[4];
    char name[16];
};

extern GP(PlantEntry) lbl_80405070;
int fn_800A0774(PlantEntry* e, void* ref);
void fn_8009FE5C(char* name, char* out);
int fn_80190D44(const char* a, const char* b);
void* fn_801BB8D8(unsigned int size);
PlantEntry* fn_8009FBBC(void* mem);
void fn_8009FF30(PlantEntry* e, char* name, int extra);
void fn_800A07A8(PlantEntry* e, void* ref);

PlantEntry* fn_8009FC94(void* ref, char* name, int extra) {
    PlantEntry* e;
    char key[16];

    for (e = lbl_80405070; e != 0; e = e->next) {
        if (fn_800A0774(e, ref) != 0) {
            return e;
        }
    }
    fn_8009FE5C(name, key);
    for (e = lbl_80405070; e != 0; e = e->next) {
        if (fn_80190D44(e->name, key) == 0) {
            fn_800A07A8(e, ref);
            return e;
        }
    }
    e = fn_8009FBBC(fn_801BB8D8(236));
    e->refs = 0;
    e->next = lbl_80405070;
    lbl_80405070 = e;
    fn_8009FF30(e, key, extra);
    fn_800A07A8(e, ref);
    return e;
}
}
