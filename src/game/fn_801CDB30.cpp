// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
char* Heap_NewArray(unsigned int);
char* strcat(char*, const char*);
int fn_801C1D78(void*, const char*);
int fn_801C211C(void*, const char*, const char*);
int CConsole_ExecVarFile(void*, const char*);
char* strcpy(char*, const char*);
int strlen(const char*);
extern GP(void) gConsole;
}
// Set the sound's name (copied to a new buffer at +0x1c) and register it under "sub/name"; clears it when name is empty.
extern "C" void TuningTable__Load(char* self, char* name, char* sub)
{
    char path[128];
    if (name != 0 && *name != 0) {
        char* copy = Heap_NewArray(strlen(name) + 1);
        PORT_F(GP(char), self, 0x1c) = copy;
        strcpy(copy, name);
        if (sub != 0 && *sub != 0) {
            strcpy(path, sub);
            strcat(path, "\\");
            strcat(path, PORT_F(GP(char), self, 0x1c));
        } else {
            strcpy(path, PORT_F(GP(char), self, 0x1c));
        }
        fn_801C1D78(gConsole, PORT_F(GP(char), self, 0x1c));
        fn_801C211C(gConsole, PORT_F(GP(char), self, 0x1c), path);
    } else {
        PORT_F(GP(char), self, 0x1c) = 0;
    }
    char* vt = PORT_F(GP(char), self, 0x18);
    PORT_FNAT(void, (void*), vt, 0x1c)(self + PORT_F(S16, vt, 0x18));
    if (PORT_F(GP(char), self, 0x1c) != 0) {
        CConsole_ExecVarFile(gConsole, PORT_F(GP(char), self, 0x1c));
        fn_801C1D78(gConsole, PORT_F(GP(char), self, 0x1c));
    }
}
