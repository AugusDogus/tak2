extern "C" { extern char lbl_803D3DA0[]; void File_BuildPath(int, char*, int); }
extern "C" char* fn_801B8BA0(int a) {
    File_BuildPath(a, lbl_803D3DA0, 0);
    return lbl_803D3DA0;
}
