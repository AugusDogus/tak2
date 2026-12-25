// Extensions of file names, and names put together from their parts. Only a backslash separates directories here.
#define OWNS_801BD470
#include "game/functions.h"

extern "C" {
// Whether the last part of the path has an extension. A dot at the very start of the path does not count.
int Path__HasExtension(const char* path) {
    int i = strlen(path);
    while (--i > 0) {
        U8 c = path[i];
        if (c == '\\') break;
        if (c == '.') return 1;
    }
    return 0;
}

// Cuts the path off at the dot of its extension.
void Path__StripExtension(char* path) {
    int i = strlen(path);
    while (--i > 0) {
        S8 c = path[i];
        if (c == '\\') break;
        if (c == '.') {
            path[i] = 0;
            break;
        }
    }
}

// Writes dir\name to `out`. `ext`, with or without its dot, replaces the extension of the name; it may be null, and so
// may `dir`.
char* Path__BuildWithExtension(char* out, const char* dir, const char* name, const char* ext) {
    if (!dir) {
        out[0] = 0;
    } else {
        strcpy(out, dir);
        if (out[strlen(out) - 1] != '\\') strcat(out, "\\");
    }
    strcat(out, name);
    if (ext) {
        if (Path__HasExtension(out)) Path__StripExtension(out);
        if (ext[0] != '.') strcat(out, ".");
        strcat(out, ext);
    }
    return out;
}
}
