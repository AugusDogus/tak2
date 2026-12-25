#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* strcpy(char*, const char*);  // strcpy
int strcasecmp(const char*, const char*);   // strcmp
int fn_8003A6E0(char*, int);            // read next token
}

// Skip forward to the string token (kind 4) equal to name; 0 at the end of the script.
extern "C" int fn_8003A8B8(char* p, const char* name) {
    char buf[100];
    strcpy(buf, name);
    do {
        if (!fn_8003A6E0(p, 1)) return 0;
    } while (F(int, p, 0x198) != 4 || strcasecmp(buf, p + 0x1a8));
    return 1;
}
