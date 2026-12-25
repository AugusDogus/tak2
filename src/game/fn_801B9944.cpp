extern "C" { extern int gUseGcnDataDir; extern char lbl_803A6960[]; char* strcpy(char*, const char*); void Path__Join(const char*, char*, const char*, const char*); }
extern "C" void File_BuildPath(const char* path, char* dst, int flag) {
    if (!gUseGcnDataDir) {
        strcpy(dst, path);
    } else {
        const char* name;
        if (flag) name = "DATA_GCN\\";
        else name = "DATA\\";
        Path__Join(path, dst, name, lbl_803A6960);
    }
}
