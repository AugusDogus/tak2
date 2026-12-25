// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801C6878(char* data);
void CmdCon__BuildVarPath(void* self, const char* name, char* out);
void* File_Open(const char* path, int mode, int flags);
unsigned int fn_801BF94C(void* file);
void* Heap_NewArray(unsigned int size);
int File_Read(void* file, void* dst, int size);
void Heap_DeleteArray(void* ptr);
void File_Close(void* file, int how);
void CmdCon__PrintError(void* self, const char* fmt, ...);
void CmdCon__PrintNotify(void* self, const char* fmt, ...);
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
extern "C" int CConsole_ExecFile(CmdCon* self, char* name)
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
        CmdCon__BuildVarPath(self, name, path);
    } else {
        CmdCon__BuildVarPath(self, self->fallback, path);
    }
    void* file = File_Open(path, 0, 0);
    if (file == 0) {
        CmdCon__PrintError(self, "Cannot open '%s' for executing.\n", path);
        return 0;
    }
    unsigned int size = fn_801BF94C(file);
    char* data = (char*)Heap_NewArray(size + 1);
    if (data == 0) {
        CmdCon__PrintError(self, "Memory error executing '%s'.", name);
        File_Close(file, 3);
        return 0;
    }
    if ((unsigned int)File_Read(file, data, size) == size) {
        data[size] = 0;
        File_Close(file, 3);
        CmdCon__PrintNotify(self, "Executing '%s'.", path);
        lbl_804056A4 = 0;
        int saved = self->mode;
        self->mode = 1;
        int result = fn_801C1F48(self, data);
        self->mode = saved;
        Heap_DeleteArray(data);
        return result;
    } else {
        CmdCon__PrintError(self, "File read error executing '%s'.", name);
        Heap_DeleteArray(data);
        File_Close(file, 3);
        return 0;
    }
}
