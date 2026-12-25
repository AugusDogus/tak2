#include "port/types.h"
extern "C" int strncasecmp(const char*, const char*, int);
extern "C" void fn_8009FE5C(const char* str, char* out) { const char* s = str; for (;;) { if (*s == ' ' || *s == '_') { s++; continue; } if (!strncasecmp("env", s, 3) || !strncasecmp("abt", s, 3)) { s += 3; continue; } break; } int i; for (i = 0; i < 8; i++) { if (*s == 0 || *s == ' ' || *s == '(') break; out[i] = *s++; } out[i] = 0; }
