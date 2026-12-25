extern "C" { extern char lbl_803D6EF8[]; extern char lbl_803D6EEC[]; void SList__Remove(void*, void*); void SList__PushFront(void*, void*); }
extern "C" void fn_8028BA24(void* a) { SList__Remove(lbl_803D6EF8, a); SList__PushFront(lbl_803D6EEC, a); }
