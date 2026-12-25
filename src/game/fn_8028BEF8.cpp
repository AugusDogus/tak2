extern "C" { extern char lbl_803D6F38[]; extern char lbl_803D6F2C[]; void SList__Remove(void*, void*); void SList__PushFront(void*, void*); }
extern "C" void fn_8028BEF8(void* a) { SList__Remove(lbl_803D6F38, a); SList__PushFront(lbl_803D6F2C, a); }
