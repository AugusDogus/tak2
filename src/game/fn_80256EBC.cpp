#include "port/types.h"
// A text file read token by token.
struct TokenFile {
    S32 handle;
    TokenFile(const char* path) asm("fn_801CEC8C");
    void Destroy(int flags) asm("fn_801CECC4");   // the destructor: a real ~TokenFile() cannot carry the label
    void Rewind() asm("fn_801CEDB0");
    int Read(char* buf, int n) asm("fn_801CEDE4");
    bool IsOpen() { return handle != 0; }
};
struct Row { GP(char) name; S32 builtin; S32 on; S32 fixed; };
struct NameTable {
    S32 count;
    GP(void) vt;
    S32 active;
    GP(Row) rows;
    S32 maxlen;
};
extern "C" {
int sprintf(char*, const char*, ...);
int fn_80272CD0(void*);
char* fn_80272CF8(void*, int);
void* Heap_NewArray(unsigned int);
char* SurfaceType__SplitKeyValue(NameTable*, char*);
int strcasecmp(const char*, const char*);
int strlen(const char*);
int SurfaceType__AddEntry(NameTable*, const char*, int, int, int);
void SurfaceType__Clear(NameTable*);
int SurfaceType__ParseKinetic(NameTable*, char*);
int CSurfaceTable_FindType(NameTable*, char*, int);
}
// Builds the table from the names of the resource and the tokens "name:state" of the file.
extern "C" void fn_80256EBC(NameTable* o, void* src, const char* path)
{
    if (o->rows) return;
    char buf[0x80];
    if (!path || !path[0]) sprintf(buf, "Loading surface type table without file.\n");
    int n;
    if (src) n = fn_80272CD0(src);
    else n = 0;
    int total = n;
    char line[0x100];
    TokenFile file(path);
    if (file.IsOpen()) {
        while (file.Read(line, 0x100) > 0) {
            SurfaceType__SplitKeyValue(o, line);
            int i;
            for (i = 0; i < n; i++) {
                if (strcasecmp(line, fn_80272CF8(src, i)) == 0) break;
            }
            if (i >= n) total++;
        }
    }
    if (total <= 0) {
        file.Destroy(2);
        return;
    }
    o->rows = (Row*)Heap_NewArray(total * 16);
    if (!o->rows) {
        file.Destroy(2);
        return;
    }
    o->count = 0;
    o->active = 0;
    while (o->count < n) {
        char* name = fn_80272CF8(src, o->count);
        if (o->count >= total || !SurfaceType__AddEntry(o, name, strlen(name), 1, 2)) {
            SurfaceType__Clear(o);
            file.Destroy(2);
            return;
        }
    }
    if (file.IsOpen()) {
        file.Rewind();
        int len;
        while ((len = file.Read(line, 0x100)) > 0) {
            int state = SurfaceType__ParseKinetic(o, SurfaceType__SplitKeyValue(o, line));
            int idx = CSurfaceTable_FindType(o, line, -1);
            if (idx < 0) {
                if (o->count >= total || !SurfaceType__AddEntry(o, line, len, 0, state)) {
                    SurfaceType__Clear(o);
                    file.Destroy(2);
                    return;
                }
            } else if (state == 0) {
                if (o->rows[idx].on != 0) o->active--;
                o->rows[idx].on = state;
                o->rows[idx].fixed = 1;
            } else if (state == 1) {
                if (o->rows[idx].on == 0) o->active++;
                o->rows[idx].on = state;
                o->rows[idx].fixed = state;
            }
        }
    }
    file.Destroy(2);
}
