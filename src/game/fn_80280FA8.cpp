// ppcdiff-run: PPC_POKE=0x80405808=0x81000000,0x81000004=0x81000100,0x81000104=0 PPC_RETSEQ=fn_8028146C=0/0,fn_8030C710=1/0
// ppcdiff-run: PPC_POKE=0x80405808=0x81000000,0x81000004=0x81000100,0x81000104=0 PPC_RETSEQ=fn_8028146C=0/0,fn_8030C710=1/1 PPC_RET=fn_80280F04=0x82000000
// ppcdiff-run: PPC_POKE=0x80405808=0x81000000,0x81000004=0 PPC_RET=fn_8028146C=1
// ppcdiff-run: PPC_POKE=0x80405808=0 PPC_RET=fn_80280F04=0x82000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct SoftBodyParams { S32 refs; GP(SoftBodyParams) next; char pad[4]; char name[0x40]; };
extern GP(SoftBodyParams) lbl_80405808;
int fn_8028146C(SoftBodyParams* e, void* ref);
int fn_8030C710(const char* left, const char* right, unsigned int n);
void* fn_801BB8D8(unsigned int size);
SoftBodyParams* fn_80280F04(void* mem);
void fn_8028110C(SoftBodyParams* e, char* name, int extra);
void fn_802814A0(SoftBodyParams* e, void* ref);
}
extern "C" SoftBodyParams* fn_80280FA8(void* ref, char* name, int extra)
{
    SoftBodyParams* e;
    for (e = lbl_80405808; e != 0; e = e->next) {
        if (fn_8028146C(e, ref) != 0)
            return e;
    }
    for (e = lbl_80405808; e != 0; e = e->next) {
        if (fn_8030C710(e->name, name, 9) == 0) {
            fn_802814A0(e, ref);
            return e;
        }
    }
    e = fn_80280F04(fn_801BB8D8(0x4c));
    e->refs = 0;
    e->next = lbl_80405808;
    lbl_80405808 = e;
    fn_8028110C(e, name, extra);
    fn_802814A0(e, ref);
    return e;
}
