#include "port/types.h"
extern "C" {
extern S32 lbl_804056A0;
extern F32 lbl_8037B228[];
extern F32 lbl_8037B22C[];
extern const char lbl_8037B1DC[], lbl_8037B1E8[], lbl_8037B1F4[], lbl_8037B200[], lbl_8037B210[], lbl_8037B21C[];
void fn_801C211C(int g, int id, int id2);
void fn_801C2AE0(float f, int g, int id, const char* name, F32* out, int a, int b, int c, int d);
void fn_801C239C(int g, int id);
}
// Load the six channel values (names lbl_8037B1DC..) of id into +8..+0x1c, then scale them by the master value and square them into +0x24...
extern "C" void fn_801CD538(char* o, int id)
{
    PORT_F(F32, o, 0x20) = lbl_8037B228[0];
    fn_801C211C(lbl_804056A0, id, id);
    fn_801C2AE0(lbl_8037B22C[0], lbl_804056A0, id, lbl_8037B1DC, (F32*)(o + 8), 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037B22C[0], lbl_804056A0, id, lbl_8037B1E8, (F32*)(o + 0xc), 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037B22C[0], lbl_804056A0, id, lbl_8037B1F4, (F32*)(o + 0x10), 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037B22C[0], lbl_804056A0, id, lbl_8037B200, (F32*)(o + 0x14), 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037B22C[0], lbl_804056A0, id, lbl_8037B210, (F32*)(o + 0x18), 0, 0, -1, 0);
    fn_801C2AE0(lbl_8037B22C[0], lbl_804056A0, id, lbl_8037B21C, (F32*)(o + 0x1c), 0, 0, -1, 0);
    fn_801C239C(lbl_804056A0, id);
    F32* p = (F32*)(o + 0x24);
    for (int i = 0; i < 6; i++) {
        float v = p[-6] * PORT_F(F32, o, 8);
        p[-6] = v;
        p[0] = v * v;
        p++;
    }
}
