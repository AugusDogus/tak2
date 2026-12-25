// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801C6878(char* data);
void fn_801C461C(void* self, const char* name, char* out);
void* fn_801BF5C4(const char* path, int mode, int flags);
unsigned int fn_801BF94C(void* file);
void* fn_801BB95C(unsigned int size);
int fn_801BFBC8(void* file, void* dst, int size);
void fn_801BBA44(void* ptr);
void fn_801BF510(void* file, int how);
void fn_801C1AE4(void* self, const char* fmt, ...);
void fn_801C1B80(void* self, const char* fmt, ...);
int fn_801C1F48(void* self, char* text);
extern S32 lbl_804056A4;
extern S32 lbl_804056A8;
typedef struct {
    char pad0[4];
    S32 mode;
    char pad8[8];
    GP(char) fallback;
} CmdCon;
}
// Run a command file (name, or the selected element's file when name is empty).
extern "C" int fn_801C21FC(CmdCon* self, char* name)
{
    char path[512];
    int enabled = 1;
    if (lbl_804056A8 == 0) {
        enabled = 0;
    }
    if (enabled != 0) {
        return fn_801C6878(name);
    }
    if (*name != 0) {
        fn_801C461C(self, name, path);
    } else {
        fn_801C461C(self, self->fallback, path);
    }
    void* file = fn_801BF5C4(path, 0, 0);
    if (file == 0) {
        fn_801C1AE4(self, "Cannot open '%s' for executing.\n", path);
        return 0;
    }
    unsigned int size = fn_801BF94C(file);
    char* data = (char*)fn_801BB95C(size + 1);
    if (data == 0) {
        fn_801C1AE4(self, "Memory error executing '%s'.", name);
        fn_801BF510(file, 3);
        return 0;
    }
    if ((unsigned int)fn_801BFBC8(file, data, size) == size) {
        data[size] = 0;
        fn_801BF510(file, 3);
        fn_801C1B80(self, "Executing '%s'.", path);
        lbl_804056A4 = 0;
        int saved = self->mode;
        self->mode = 1;
        int result = fn_801C1F48(self, data);
        self->mode = saved;
        fn_801BBA44(data);
        return result;
    } else {
        fn_801C1AE4(self, "File read error executing '%s'.", name);
        fn_801BBA44(data);
        fn_801BF510(file, 3);
        return 0;
    }
}
