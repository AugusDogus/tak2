#include "port/types.h"
extern "C" char* fn_80190DEC(char*, const char*);
static inline int IsSlash(char c) { return c == '/' || c == '\\'; }
extern "C" void fn_8011A2B4(char* out, const char* dir, const char* name)
{
    char* o = out;
    *o = 0;
    if (!name || !*name) return;
    if (dir && *dir) {
        const char* s = name;
        while (*s && *s != '/' && *s != '\\') s++;
        if (*s != '\\' && *s != '/') {
            for (s = dir; *s; s++) *o++ = *s;
            if (o > out && o[-1] != '/' && o[-1] != '\\') *o++ = '\\';
        }
    }
    fn_80190DEC(o, name);
}
