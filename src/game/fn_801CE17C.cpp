#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=1 PPC_RETSEQ=fn_801CEDE4=5/5/0/5/5/0 PPC_RET=fn_801BB95C=0x92800000,fn_801CE3A8=-1,fn_801CE2C0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=1 PPC_RETSEQ=fn_801CEDE4=5/5/0/5/5/0 PPC_RET=fn_801BB95C=0x92800000,fn_801CE3A8=0,fn_801CE2C0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=1 PPC_RETSEQ=fn_801CEDE4=5/5/0/5/5/5/0 PPC_RET=fn_801BB95C=0x92800000,fn_801CE3A8=-1,fn_801CE2C0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=1 PPC_RETSEQ=fn_801CEDE4=5/5/0/5/5/0 PPC_RET=fn_801BB95C=0x92800000,fn_801CE3A8=-1,fn_801CE2C0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=1 PPC_RETSEQ=fn_801CEDE4=5/0 PPC_RET=fn_801BB95C=0,fn_801CE3A8=-1,fn_801CE2C0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=0 PPC_RETSEQ=fn_801CEDE4=0 PPC_RET=fn_801BB95C=0x92800000,fn_801CE3A8=-1,fn_801CE2C0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0,0x92000000=0 PPC_AFTER=fn_801CEC8C:a1+0=1 PPC_RETSEQ=fn_801CEDE4=0 PPC_RET=fn_801BB95C=0x92800000,fn_801CE3A8=-1,fn_801CE2C0=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92800000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801CEDE4=0 PPC_FEWVALS=2
extern "C" {
void fn_801CEC8C(void* it, int);
int fn_801CEDE4(void* it, char* buf, int n);
void fn_801CEDB0(void* it);
void fn_801CECC4(void* it, int flags);
int fn_801CE3A8(void* t, const char* name, int len);
int fn_801CE2C0(void* t, const char* s, int len);
void fn_801CE0F0(void* t);
}
struct StrTab { S32 count; char vp[4]; GP(char) items; };
struct Iter { S32 h; S32 pad; };
// Build the string table from the lines of the file iterator: count them, allocate, then add each distinct line (clearing the table on failure).
extern "C" void fn_801CE17C(StrTab* t, int pa4)
{
    if (t->items == 0) {
        char buf[0x100];
        Iter it;
        int n = 0;
        fn_801CEC8C(&it, pa4);
        bool ok = it.h != 0;
        if (ok) {
            while (fn_801CEDE4(&it, buf, 0x100) > 0) n++;
        }
        if (n > 0) {
            t->items = new char[n * 8];
            if (t->items) {
                t->count = 0;
                bool ok2 = it.h != 0;
                if (ok2) {
                    fn_801CEDB0(&it);
                    int len;
                    while ((len = fn_801CEDE4(&it, buf, 0x100)) > 0) {
                        if (fn_801CE3A8(t, buf, -1) < 0) {
                            if (t->count >= n || !fn_801CE2C0(t, buf, len)) {
                                fn_801CE0F0(t);
                                goto fail;
                            }
                        }
                    }
                }
                fn_801CECC4(&it, 2);
                return;
            }
        }
    fail:
        fn_801CECC4(&it, 2);
    }
}
