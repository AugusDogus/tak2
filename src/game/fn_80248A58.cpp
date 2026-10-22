#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern U32 lbl_80405BD0;
void fn_8023E5B8(char*, int, char*);
void fn_8023E690(char*, char*);
char* fn_80259998(char*);
void fn_80248804(int, char*, GP(char)*, int, char*);
void fn_80248A58(int, char*, char*, char*, GP(char)*, int, char*);
}
extern "C" void fn_80248A58(int a, char* stop, char* node, char* r25, GP(char)* cur, int mark, char* list)
{
    char* p = F(char*, node, 0x184);
    if (node != stop)
        fn_80248A58(a, stop, F(char*, p, 0x1c), node, cur, mark, list);
    if (F(int, p, 0x40) != mark) {
        fn_8023E5B8(p, mark, *cur);
        F(int, p, 0x40) = mark;
    } else if (F(char*, p, 0x10) != *cur)
        fn_8023E690(p, *cur);
    *cur = p;
    char* c = F(char*, p, 0x28);
    if (c) {
        do {
            char* n = F(char*, c, 0x184);
            if (c != r25) {
                int fl = 1;
                if (!(F(unsigned, c, 0x10) & lbl_80405BD0))
                    fl = 0;
                if (fl) {
                    if (n) {
                        char* r = fn_80259998(list);
                        if (r != 0) {
                            F(char*, list, 4) = n;
                            F(char*, list, 0) = n;
                            F(int, n, 0x44) = 0;
                            F(int, n, 0x48) = 0;
                        } else {
                            F(char*, n, 0x44) = r;
                            F(char*, n, 0x48) = F(char*, list, 4);
                            F(char*, F(char*, list, 4), 0x44) = n;
                            F(char*, list, 4) = n;
                        }
                    }
                } else {
                    if (F(int, n, 0x40) != mark) {
                        fn_8023E5B8(n, mark, *cur);
                        F(int, n, 0x40) = mark;
                    } else if (F(char*, n, 0x10) != *cur)
                        fn_8023E690(n, *cur);
                    *cur = n;
                    if (F(char*, n, 0x28))
                        fn_80248804(a, F(char*, n, 0x28), cur, mark, list);
                }
            }
            c = F(char*, n, 0x24);
        } while (c);
    }
}
