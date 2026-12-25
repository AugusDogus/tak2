#include "port/types.h"
extern "C" {
int strlen(const S8*);              // strlen
const S8* String__SkipWhitespace(const S8*);        // skip blanks; returns a1..a1
void String__TrimTrailingWhitespace(S8*);                   // trim the end
}
struct Mgr {
    char p0[0x14];
    GP(S8) line;                         // +0x14: command buffer
    S32 size;                            // +0x18
};
extern "C" int CmdCon__ExecuteLine(Mgr*, S8*);  // run one command
// Run a command text: commands end at a newline or ';', blanks are skipped, tabs become spaces
// and '/' becomes '\\'; a '\\' continues the command on the next line. Uses o's line buffer.
extern "C" int fn_801C1F48(Mgr* o, const S8* text)
{
    int len = strlen(text) + 1;
    if (len > o->size) {
        if (o->line) delete[] o->line;
        o->line = 0;
    }
    if (!o->line) {
        o->size = len;
        o->line = new S8[len];
        if (!o->line) return 0;
    }
    while (*text) {
        S8* d = o->line;
        text = String__SkipWhitespace(text);
        while (*text != 0 && *text != '\n' && *text != ';') {
            if (*text != '\r' && *text != '\\') {
                if (*text == '\t') *d++ = ' ';
                else if (*text == '/') *d++ = '\\';
                else *d++ = *text;
            }
            if (*text != '\\') text++;
            else {
                text = String__SkipWhitespace(text + 1);
                while (*text == '\r' || *text == '\n') text++;
            }
        }
        *d = 0;
        String__TrimTrailingWhitespace(d);
        if (*o->line) CmdCon__ExecuteLine(o, o->line);
        if (*text == '\n' || *text == ';') text++;
    }
    return 1;
}
