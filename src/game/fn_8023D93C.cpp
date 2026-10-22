#include "port/types.h"
extern "C" {
extern char lbl_80381680[];
extern S32 lbl_80405788;
int fn_8025D2BC(int g, void* p, int);
void fn_802640E4(int h, void* a, void* b);
void fn_80264104(int h, void* a);
}
// Constructor: table pointer, owner and a handle created from the owner's record; configures it from the owner's vectors.
extern "C" char* fn_8023D93C(char* o, char* p, int pa5)
{
    PORT_F(char*, o, 0xc) = lbl_80381680;
    PORT_F(S32, o, 8) = 0;
    PORT_F(char*, o, 0) = p;
    int g = lbl_80405788;
    int h = fn_8025D2BC(g, PORT_F(char*, p, 0x80) + 0xd0, pa5);
    PORT_F(S32, o, 4) = h;
    char* q = PORT_F(char*, o, 0);
    fn_802640E4(h, q + 0x40, q + 0x34);
    fn_80264104(PORT_F(S32, o, 4), PORT_F(char*, o, 0) + 0x64);
    return o;
}
