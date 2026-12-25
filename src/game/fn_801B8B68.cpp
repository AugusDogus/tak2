extern "C" { extern char lbl_803D3CA0[]; void File_BuildPath(int, char*, int); }
extern "C" char* fn_801B8B68(int a) {
    File_BuildPath(a, lbl_803D3CA0, 1);
    return lbl_803D3CA0;
}
