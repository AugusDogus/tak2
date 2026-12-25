// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_804057A8;
void fn_801BBA44(void* p);   // operator delete[]
}
// Frees the global registry: its table of buffers and the table itself.
extern "C" void fn_8026A4F0(void)
{
    char* g = lbl_804057A8;
    if (g) {
        if (PORT_F(S32, g, 8)) {
            int n = PORT_F(S32, PORT_F(char*, g, 8), 4);
            if (n > 0) {
                int cnt = n;
                int off = 0;
                do {
                    char* b = PORT_F(char*, PORT_F(char*, PORT_F(char*, g, 8), 0), off);
                    if (b) delete[] b;
                    off += 4;
                } while (--cnt);
            }
            int t1 = 8; char* c = PORT_F(char*, g, t1);
            if (c) {
                char* a = PORT_F(char*, c, 0);
                if (a) delete a;
                delete c;
            }
            PORT_F(S32, g, 8) = 0;
        }
        delete g;
    }
    lbl_804057A8 = 0;
}
