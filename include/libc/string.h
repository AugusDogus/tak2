#ifndef _STRING_H
#define _STRING_H
#include <stddef.h>
/* No prototypes: the game's zlib calls these as unprototyped functions
   (crclr cr1eq before each call). */
void* memcpy();
void* memset();
int memcmp();
size_t strlen();
char* strcpy();
char* strcat();
#endif
