#include "port/types.h"
extern "C" {
extern GP(char) lbl_804056A8;               // script blob cursor
int fn_801C67E0(const char*, GP(char)*);    // record name matches
int fn_801C681C(void);                   // record is a block
void fn_801C6834(void);                  // skip record
int fn_801C68EC(void);                   // read one value record
}
// Read the block record called name: its value records up to the 0 terminator.
extern "C" int fn_801C6878(const char* name)
{
    char* rec;
    if (!fn_801C67E0(name, &rec)) return 0;
    int block = fn_801C681C();
    fn_801C6834();
    if (!block) return 0;
    while (*(S32*)lbl_804056A8 && fn_801C68EC())
        ;
    fn_801C6834();
    return 1;
}
