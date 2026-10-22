#include "port/types.h"
extern "C" char* fn_80190DEC(char*, const char*);
extern "C" void fn_8011A2B4(char* out, const char* dir, const char* name) { char* o = out; *o = 0; if (!name || !*name) return; if (dir && *dir) { const char* s = name; if (*s != '/') { if (*s == '\\') goto cp; while (*++s && *s != '/' && *s != '\\') ; } if (*s == '\\' || *s == '/') goto cp; for (const char* d = dir; *d; d++) *o++ = *d; if (o > out && o[-1] != '/' && o[-1] != '\\') *o++ = '\\'; } cp: fn_80190DEC(o, name); }
