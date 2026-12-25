#include "port/types.h"
extern "C" {
extern char gAttrReader[];
extern char lbl_8037D4A8[], lbl_8037D9BC[];
void fn_801E1DF8(void* g, int a, int b);
void fn_801E1DFC(void* g);
void AttribReader_BeginSection(void* g, const char* s);
float Attr_ReadFloat(void* g, const char* a, const char* b);
}
// Reads a float from the cursor and maps it through the threshold ladder to the mode at +0x3f0 (unchanged for the two sentinel values).
extern "C" void fn_80204874(char* o)
{
    if (PORT_F(S32, o, 0x264)) {
        fn_801E1DF8(gAttrReader, PORT_F(S32, o, 0x1b4), PORT_F(S32, o, 0x1b0));
        fn_801E1DFC(gAttrReader);
        AttribReader_BeginSection(gAttrReader, lbl_8037D4A8);
        float f = Attr_ReadFloat(gAttrReader, lbl_8037D9BC, lbl_8037D9BC);
        if (f == 3.39e38f) return;
        if (f == 0.0f) return;
        if (!(f > 5.0f)) PORT_F(S32, o, 0x3f0) = 0;
        else if (!(f > 10.0f)) PORT_F(S32, o, 0x3f0) = 1;
        else if (!(f > 25.0f)) PORT_F(S32, o, 0x3f0) = 2;
        else if (!(f > 51.0f)) PORT_F(S32, o, 0x3f0) = 3;
        else PORT_F(S32, o, 0x3f0) = 5;
    }
}
