#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x7e6b6579,0x92000004=0x3a76616c,0x92000008=0x75650000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x7e3a7800
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x7e616263,0x92000004=0x00000000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x7e000000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x706c6169,0x92000004=0x6e3a7800
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x7e613a00
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x92100010 PPC_POKE=0x92000000=0x7e61623a,0x92000004=0x63643a65,0x92000008=0x66000000
// Split a "~key:value" line in place: *key = key text, *val = text after the ':' (0 when there is none). True when a value was found.
typedef GP(char) StrPtr;
extern "C" int fn_801CEBB8(void* self, char* line, StrPtr* key, StrPtr* val)
{
    if (line[0] != 0x7e) return 0;
    *key = line + 1;
    *val = 0;
    int i = 1;
    int c = line[i];
    if (c != 0) {
        char* v;
        if (c == 0x3a) {
            line[1] = 0;
            v = line + 2;
        } else {
            do {
                i++;
                c = line[i];
                if (c == 0) goto end;
            } while (c != 0x3a);
            v = line + (i + 1);
            line[i] = 0;
        }
        *val = v;
    }
end:
    return *val != 0;
}
