#include "port/types.h"
extern "C" {
extern char gAttrReader[];
extern char lbl_8037D9E8[], lbl_8037D9F4[], lbl_8037DA08[];
void fn_801E1DF8(void* g, int a, int b);
void fn_801E1DFC(void* g);
void AttribReader_BeginSection(void* g, const char* s);
char* Attr_ReadString(void* g, const char* a, const char* b);
int AnimScript__LoadActorThread(void* o, char* name, int a);
}
// Reads the name from the cursor and, when non-empty, forwards it to AnimScript__LoadActorThread; returns 1 when empty.
extern "C" int fn_8020496C(char* o, int a)
{
    fn_801E1DF8(gAttrReader, PORT_F(S32, o, 0x1b4), PORT_F(S32, o, 0x1b0));
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, lbl_8037D9E8);
    char* r = Attr_ReadString(gAttrReader, lbl_8037D9F4, lbl_8037DA08);
    if (!r || !*(unsigned char*)r) return 1;
    return AnimScript__LoadActorThread(PORT_F(char*, o, 0x80), r, a);
}
